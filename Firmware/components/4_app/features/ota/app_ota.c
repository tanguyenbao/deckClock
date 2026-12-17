#include <stdio.h>
#include <string.h>
#include "UI.h"
#include "app_network.h"
#include "app_ota.h"
#include "esp_attr.h"
#include "esp_system.h"
#include "lvgl.h"
#include "svc_display.h"
#include "svc_ota.h"

#define APP_OTA_CONFIRM_MS 55000 /* the PC waits 60 s */
#define APP_OTA_SILENCE_MS 10000
#define APP_OTA_RESTART_MS 1000
#define APP_OTA_FAILED_MS  3000
#define APP_OTA_ACK_LINES  8

typedef enum {
    APP_OTA_IDLE,
    APP_OTA_CONFIRM,
    APP_OTA_RECEIVING,
    APP_OTA_RESTARTING,
    APP_OTA_FAILED, /* the message stays for a moment */
} app_ota_state_t;

static app_ota_state_t s_state;
static uint32_t s_size;
static char s_sha256[PROTO_SHA256_CHARS + 1];
static uint32_t s_since;
static int s_lines;
static int s_shown_percent;
static EXT_RAM_BSS_ATTR uint8_t s_chunk[PROTO_OTA_CHUNK + 4];

static lv_obj_t *s_box; /* over every screen; NULL while idle */
static lv_obj_t *s_text;
static lv_obj_t *s_accept;
static lv_obj_t *s_decline;

static void app_ota_close(void)
{
    if (s_box != NULL) {
        lv_obj_delete(s_box);
        s_box = NULL;
    }
    s_state = APP_OTA_IDLE;
}

static void app_ota_fail(const char *reason)
{
    svc_ota_abort();
    app_network_send("ota_error", reason);
    if (s_box == NULL) {
        s_state = APP_OTA_IDLE;
        return;
    }
    lv_label_set_text_fmt(s_text, "Update failed: %s", reason);
    lv_obj_add_flag(s_accept, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(s_decline, LV_OBJ_FLAG_HIDDEN);
    s_state = APP_OTA_FAILED;
    s_since = lv_tick_get();
}

static void app_ota_on_accept(lv_event_t *event)
{
    if (s_state != APP_OTA_CONFIRM) {
        return;
    }
    if (svc_ota_begin(s_size, s_sha256) != ESP_OK) {
        app_ota_fail("cannot open the update slot");
        return;
    }
    s_state = APP_OTA_RECEIVING;
    s_since = lv_tick_get();
    s_lines = 0;
    s_shown_percent = -1;
    lv_obj_add_flag(s_accept, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(s_decline, LV_OBJ_FLAG_HIDDEN);
    app_network_send("ota_ready", NULL);
}

static void app_ota_on_decline(lv_event_t *event)
{
    if (s_state == APP_OTA_CONFIRM) {
        app_network_send("ota_error", "declined on the clock");
        app_ota_close();
    }
}

static lv_obj_t *app_ota_button(const char *text, int x, lv_event_cb_t on_click)
{
    lv_obj_t *button = lv_button_create(s_box);
    lv_obj_set_pos(button, x, 200);
    lv_obj_set_size(button, 180, 56);
    lv_obj_set_style_bg_color(button, lv_color_hex(0x2E3138), 0);
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(button, 7, 0);
    lv_obj_add_event_cb(button, on_click, LV_EVENT_SHORT_CLICKED, NULL);
    lv_obj_t *label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    return button;
}

/* Same layout as UI/screens/dc_ota.xml. */
static void app_ota_ask(void)
{
    s_box = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(s_box);
    lv_obj_set_size(s_box, 480, 320);
    lv_obj_set_style_bg_color(s_box, lv_color_hex(0x050607), 0);
    lv_obj_set_style_bg_opa(s_box, LV_OPA_COVER, 0);
    lv_obj_set_style_text_font(s_box, dc_18, 0);
    lv_obj_set_style_text_color(s_box, lv_color_hex(0xF2F4F7), 0);
    lv_obj_add_flag(s_box, LV_OBJ_FLAG_CLICKABLE); /* nothing below gets the touch */

    s_text = lv_label_create(s_box);
    lv_obj_set_pos(s_text, 20, 100);
    lv_obj_set_width(s_text, 440);
    lv_obj_set_style_text_align(s_text, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_text_fmt(s_text, "Update firmware?\n%u KB from the PC", (unsigned)(s_size / 1024));
    s_accept = app_ota_button("Update", 260, app_ota_on_accept);
    s_decline = app_ota_button("Cancel", 40, app_ota_on_decline);
}

static void app_ota_receive(const char *base64)
{
    size_t length = 0;
    if (!proto_link_decode(base64, s_chunk, sizeof(s_chunk), &length) || svc_ota_write(s_chunk, length) != ESP_OK) {
        app_ota_fail("bad data");
        return;
    }
    s_since = lv_tick_get();
    s_lines++;
    if (s_lines % APP_OTA_ACK_LINES == 0 || svc_ota_written() == s_size) {
        char text[12];
        snprintf(text, sizeof(text), "%u", (unsigned)svc_ota_written());
        app_network_send("ota_ack", text);
    }
}

void app_ota_message(const proto_msg_t *message)
{
    switch (message->type) {
    case PROTO_MSG_OTA_BEGIN:
        if (s_state == APP_OTA_FAILED) {
            app_ota_close();
        }
        if (s_state != APP_OTA_IDLE) {
            app_network_send("ota_error", "busy");
        } else if (message->ota.size > svc_ota_capacity()) {
            app_network_send("ota_error", "image too large");
        } else {
            s_size = message->ota.size;
            memcpy(s_sha256, message->ota.sha256, sizeof(s_sha256));
            svc_display_set_sleep(false);
            app_ota_ask();
            s_state = APP_OTA_CONFIRM;
            s_since = lv_tick_get();
        }
        break;
    case PROTO_MSG_OTA_DATA:
        if (s_state == APP_OTA_RECEIVING) {
            app_ota_receive(message->base64);
        }
        break;
    case PROTO_MSG_OTA_END:
        if (s_state == APP_OTA_RECEIVING) {
            if (svc_ota_finish() != ESP_OK) {
                app_ota_fail("image check failed");
            } else {
                app_network_send("ota_done", NULL);
                lv_label_set_text(s_text, "Update done, restarting");
                s_state = APP_OTA_RESTARTING;
                s_since = lv_tick_get();
            }
        }
        break;
    case PROTO_MSG_OTA_ABORT:
        if (s_state == APP_OTA_CONFIRM || s_state == APP_OTA_RECEIVING) {
            svc_ota_abort();
            app_ota_close();
        }
        break;
    default:
        break;
    }
}

void app_ota_link_closed(void)
{
    if (s_state == APP_OTA_CONFIRM || s_state == APP_OTA_RECEIVING) {
        svc_ota_abort();
        app_ota_close();
    }
}

void app_ota_tick(void)
{
    if (s_state == APP_OTA_IDLE) {
        return;
    }
    lv_display_trigger_activity(NULL); /* stay awake */
    uint32_t elapsed = lv_tick_elaps(s_since);
    if (s_state == APP_OTA_CONFIRM && elapsed > APP_OTA_CONFIRM_MS) {
        app_network_send("ota_error", "not confirmed on the clock");
        app_ota_close();
    } else if (s_state == APP_OTA_RECEIVING) {
        if (elapsed > APP_OTA_SILENCE_MS) {
            app_ota_fail("no data");
            return;
        }
        int percent = (int)(svc_ota_written() * 100 / s_size);
        if (percent != s_shown_percent) {
            s_shown_percent = percent;
            lv_label_set_text_fmt(s_text, "Updating %d%%", percent);
        }
    } else if (s_state == APP_OTA_RESTARTING && elapsed > APP_OTA_RESTART_MS) {
        esp_restart();
    } else if (s_state == APP_OTA_FAILED && elapsed > APP_OTA_FAILED_MS) {
        app_ota_close();
    }
}
