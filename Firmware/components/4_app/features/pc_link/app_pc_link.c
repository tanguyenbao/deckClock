#include <stdio.h>
#include <string.h>
#include "app_alarm.h"
#include "app_launch.h"
#include "app_music.h"
#include "app_network.h"
#include "app_ota.h"
#include "app_pc_link.h"
#include "app_pc_stats.h"
#include "app_power.h"
#include "app_ui.h"
#include "esp_app_desc.h"
#include "esp_attr.h"
#include "esp_log.h"
#include "esp_random.h"
#include "svc_display.h"
#include "svc_link.h"
#include "svc_settings.h"
#include "svc_time.h"

static const char *TAG = "app_pc_link";
static EXT_RAM_BSS_ATTR proto_msg_t s_message; /* shared by the console and link tasks; guarded by the LVGL lock */
static volatile bool s_authorized;

bool app_pc_link_authorized(void)
{
    return s_authorized;
}

void app_pc_link_token(char out[PROTO_ID_MAX])
{
    if (svc_settings_get("token", out, PROTO_ID_MAX)) {
        return;
    }
    uint8_t random[16];
    esp_fill_random(random, sizeof(random));
    for (size_t i = 0; i < sizeof(random); i++) {
        snprintf(out + i * 2, 3, "%02x", random[i]);
    }
    svc_settings_set("token", out, PROTO_ID_MAX);
}

/* Alarm lines reach the PC only on an authorised Wi-Fi connection. */
static void app_pc_link_send_alarms(void)
{
    if (!s_authorized) {
        return;
    }
    app_network_send("alarm_begin", NULL);
    for (int slot = 0; slot < PROTO_ALARM_SLOTS; slot++) {
        const app_alarm_t *alarm = app_alarm_get(slot);
        if (alarm != NULL) {
            char text[PROTO_LABEL_BYTES + 48];
            snprintf(text, sizeof(text), "%d\t%02u:%02u\t%u\t%u\t%s", slot, alarm->hour, alarm->minute, alarm->days,
                     alarm->enabled, alarm->label);
            app_network_send("alarm", text);
        }
    }
    app_network_send("alarm_end", NULL);
}

static void app_pc_link_send_slot(const char *verb, int slot)
{
    if (s_authorized) {
        char text[12];
        snprintf(text, sizeof(text), "%d", slot);
        app_network_send(verb, text);
    }
}

static void app_pc_link_on_alarm(app_alarm_event_t event, int slot)
{
    if (event == APP_ALARM_CHANGED) {
        app_pc_link_send_alarms();
    } else {
        app_pc_link_send_slot(event == APP_ALARM_RING ? "alarm_ring" : "alarm_stop", slot);
    }
}

void app_pc_link_send_keep_on(void)
{
    if (s_authorized) {
        app_network_send("keep_on", app_power_keep_on() ? "1" : "0");
    }
}

void app_pc_link_init(void)
{
    app_alarm_listen(app_pc_link_on_alarm);
}

static void app_pc_link_alarm_set(const proto_msg_t *message)
{
    if (!message->alarm.label_fits) {
        char text[40];
        snprintf(text, sizeof(text), "%d\tlabel too long", message->alarm.slot);
        app_network_send("alarm_error", text);
        app_pc_link_send_alarms(); /* what the clock still holds */
        return;
    }
    app_alarm_t alarm = {
        .hour = (uint8_t)message->alarm.hour,
        .minute = (uint8_t)message->alarm.minute,
        .days = (uint8_t)message->alarm.days,
        .enabled = message->alarm.enabled,
    };
    strcpy(alarm.label, message->alarm.label); /* both PROTO_LABEL_BYTES */
    app_alarm_set(message->alarm.slot, &alarm);
}

/* LVGL lock held. */
static void app_pc_link_dispatch(const proto_msg_t *message, bool from_tcp)
{
    switch (message->type) {
    case PROTO_MSG_TIME:
        svc_time_set(message->time.epoch_utc, message->time.offset_minutes);
        break;
    case PROTO_MSG_MUSIC:
    case PROTO_MSG_VOLUME:
    case PROTO_MSG_COVER_BEGIN:
    case PROTO_MSG_COVER_DATA:
    case PROTO_MSG_COVER_END:
        app_music_message(message);
        break;
    case PROTO_MSG_PC:
    case PROTO_MSG_GPU:
        app_pc_stats_message(message);
        break;
    case PROTO_MSG_TILE:
    case PROTO_MSG_ICON_BEGIN:
    case PROTO_MSG_ICON_DATA:
    case PROTO_MSG_ICON_END:
        app_launch_message(message);
        break;
    case PROTO_MSG_ALARM_SET:
        app_pc_link_alarm_set(message);
        break;
    case PROTO_MSG_ALARM_DEL:
        app_alarm_delete(message->alarm.slot);
        break;
    case PROTO_MSG_ALARM_STOP:
        app_alarm_stop();
        break;
    case PROTO_MSG_KEEP_ON:
        app_power_set_keep_on(message->keep_on);
        app_pc_link_send_keep_on();
        break;
    case PROTO_MSG_OTA_BEGIN:
    case PROTO_MSG_OTA_DATA:
    case PROTO_MSG_OTA_END:
    case PROTO_MSG_OTA_ABORT:
        if (from_tcp) {
            app_ota_message(message);
        }
        break;
    default:
        break;
    }
}

static void app_pc_link_login(const char *token)
{
    char expected[PROTO_ID_MAX];
    app_pc_link_token(expected);
    if (strcmp(token, expected) != 0) {
        ESP_LOGW(TAG, "wrong token");
        svc_link_send("auth_fail\n", sizeof("auth_fail\n") - 1);
        svc_link_drop();
        return;
    }
    s_authorized = true;
    app_network_send("auth_ok", NULL);
    app_pc_link_send_alarms();
    app_pc_link_send_keep_on();
    app_ui_report_screen();
}

void app_pc_link_connected(void)
{
    s_authorized = false;
    char line[64];
    int length = snprintf(line, sizeof(line), "hello\tDeckClock\t%d\t%.31s\n", PROTO_VERSION,
                          esp_app_get_description()->version);
    svc_link_send(line, length);
}

void app_pc_link_receive(char *line)
{
    svc_display_lock();
    if (proto_link_parse(line, &s_message)) {
        if (s_authorized) {
            app_pc_link_dispatch(&s_message, true);
        } else if (s_message.type == PROTO_MSG_AUTH) {
            app_pc_link_login(s_message.token);
        }
    }
    svc_display_unlock();
}

void app_pc_link_closed(void)
{
    svc_display_lock();
    s_authorized = false;
    app_ota_link_closed();
    svc_display_unlock();
}

bool app_pc_link_feed(char *line)
{
    svc_display_lock();
    bool frame = proto_link_parse(line, &s_message);
    if (frame) {
        app_pc_link_dispatch(&s_message, false);
    }
    svc_display_unlock();
    return frame;
}
