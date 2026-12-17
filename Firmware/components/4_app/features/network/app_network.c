#include <stdio.h>
#include <string.h>
#include "UI.h"
#include "app_network.h"
#include "app_pc_link.h"
#include "app_ui.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_random.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "proto_link.h"
#include "svc_ble.h"
#include "svc_console.h"
#include "svc_link.h"
#include "svc_settings.h"
#include "svc_time.h"
#include "svc_wifi.h"

#define APP_NETWORK_PROV_TIMEOUT_US (5LL * 60 * 1000 * 1000)
#define APP_NETWORK_PROV_DONE_US    (3LL * 1000 * 1000)

static const char *TAG = "app_network";
static char s_name[20];
static char s_prov_name[20];
static char s_pop[9];
static bool s_provisioning;
static int s_applied_bt = -1;
static esp_timer_handle_t s_restart;
static lv_obj_t *s_status;
static int s_shown_connected = -1;

static void app_network_on_restart(void *argument)
{
    esp_restart();
}

static void app_network_restart_in(int64_t delay_us)
{
    esp_timer_stop(s_restart);
    esp_timer_start_once(s_restart, delay_us);
}

static void app_network_on_provisioned(void)
{
    const uint8_t bluetooth = 0; /* the new network is for Wi-Fi mode */
    svc_settings_set("bt_mode", &bluetooth, sizeof(bluetooth));
    app_network_restart_in(APP_NETWORK_PROV_DONE_US); /* let the phone read the result */
}

const char *app_network_name(void)
{
    return s_name;
}

bool app_network_provisioning(void)
{
    return s_provisioning;
}

/* The proof of possession is random, made once and shown only in the QR code. */
static void app_network_load_pop(void)
{
    if (!svc_settings_get("pop", s_pop, sizeof(s_pop))) {
        snprintf(s_pop, sizeof(s_pop), "%08lx", (unsigned long)esp_random());
        svc_settings_set("pop", s_pop, sizeof(s_pop));
    }
}

void app_network_start(void)
{
    uint8_t mac[6] = {0};
    esp_read_mac(mac, ESP_MAC_BT);
    snprintf(s_name, sizeof(s_name), "DeckClock-%02X%02X", mac[4], mac[5]);
    snprintf(s_prov_name, sizeof(s_prov_name), "PROV_%02X%02X%02X", mac[3], mac[4], mac[5]);

    const esp_timer_create_args_t restart = {.callback = app_network_on_restart, .name = "restart"};
    ESP_ERROR_CHECK(esp_timer_create(&restart, &s_restart));
    ESP_ERROR_CHECK(svc_wifi_init());
    ESP_ERROR_CHECK(svc_time_start_sync());

    uint8_t provision = 0;
    svc_settings_get("prov", &provision, sizeof(provision));
    if (provision) {
        /* One shot: whatever happens, the next boot is a normal one. */
        const uint8_t off = 0;
        svc_settings_set("prov", &off, sizeof(off));
        s_provisioning = true;
        app_network_load_pop();
        ESP_ERROR_CHECK(svc_wifi_provision(s_prov_name, s_pop, app_network_on_provisioned));
        app_network_restart_in(APP_NETWORK_PROV_TIMEOUT_US);
        return;
    }
    if (svc_ble_init(s_name, svc_console_feed_ble) != ESP_OK) {
        ESP_LOGE(TAG, "BLE failed to start");
    }
    uint8_t bluetooth = 0;
    svc_settings_get("bt_mode", &bluetooth, sizeof(bluetooth));
    if (!svc_wifi_has_credentials()) {
        bluetooth = 1;
    }
    lv_subject_set_int(&subject_bt_mode, bluetooth ? 1 : 0);
}

static void app_network_apply(int bluetooth)
{
    if (bluetooth) {
        svc_link_drop();
        svc_wifi_stop();
        svc_ble_set_enabled(true);
    } else {
        svc_ble_set_enabled(false);
        svc_wifi_start();
    }
    const uint8_t stored = bluetooth;
    svc_settings_set("bt_mode", &stored, sizeof(stored));
}

static void app_network_on_exit_ble(lv_event_t *event)
{
    lv_subject_set_int(&subject_bt_mode, 0);
}

void app_network_bind(lv_obj_t *screen)
{
    s_status = NULL;
    s_shown_connected = -1;
    if (app_ui_screen() == APP_SCREEN_BLE) {
        lv_subject_set_int(&subject_bt_mode, 1);
        char text[64];
        snprintf(text, sizeof(text), "Wi-Fi off \xC2\xB7 Advertising as %s", s_name);
        app_ui_set_text(app_ui_find_label(screen, "Wi-Fi off \xC2\xB7 Advertising as DeckClock-A1B2"), text);
        s_status = app_ui_find_label(screen, "Waiting for connection...");
        lv_obj_t *leave = app_ui_find_label(screen, "Exit BLE");
        if (leave != NULL) {
            lv_obj_add_event_cb(lv_obj_get_parent(leave), app_network_on_exit_ble, LV_EVENT_SHORT_CLICKED, NULL);
        }
    } else if (app_ui_screen() == APP_SCREEN_WIFI_QR) {
        lv_obj_t *code = app_ui_find_name(screen, "wifi_qr");
        if (s_provisioning) {
            char payload[128];
            snprintf(payload, sizeof(payload), "{\"ver\":\"v1\",\"name\":\"%s\",\"pop\":\"%s\",\"transport\":\"ble\"}",
                     s_prov_name, s_pop);
            if (code != NULL) {
                lv_qrcode_update(code, payload, strlen(payload));
            }
        } else {
            /* Provisioning owns the BLE stack, so it gets its own boot. */
            app_network_load_pop();
            const uint8_t on = 1;
            svc_settings_set("prov", &on, sizeof(on));
            app_network_restart_in(500 * 1000);
        }
    }
}

void app_network_tick(void)
{
    if (s_provisioning) {
        if (app_ui_screen() != APP_SCREEN_WIFI_QR) {
            esp_restart(); /* back arrow: give up */
        }
        return;
    }
    int bluetooth = lv_subject_get_int(&subject_bt_mode);
    if (bluetooth != s_applied_bt) {
        s_applied_bt = bluetooth;
        app_network_apply(bluetooth);
    }
    int connected = svc_ble_connected();
    static int was_connected;
    if (connected && !was_connected && s_applied_bt == 1) {
        app_ui_report_screen(); /* the BLE terminal has no connect callback */
    }
    was_connected = connected;
    if (s_status != NULL && connected != s_shown_connected) {
        s_shown_connected = connected;
        app_ui_set_text(s_status, connected ? "Connected" : "Waiting for connection...");
    }
}

void app_network_send(const char *verb, const char *argument)
{
    char line[160];
    size_t length = proto_link_format(line, sizeof(line), verb, argument);
    if (length == 0) {
        return;
    }
    ESP_LOGI(TAG, "tx %.*s", (int)length - 1, line); /* visible without a PC app */
    if (s_applied_bt == 1) {
        svc_ble_send(line, length);
    } else if (app_pc_link_authorized()) {
        svc_link_send(line, length);
    }
}

void app_network_media_key(const char *link_name, uint16_t usage)
{
    if (s_applied_bt == 1) {
        svc_ble_key_tap(usage);
    } else {
        app_network_send("key", link_name);
    }
}

void app_network_media_hold(uint16_t usage)
{
    if (s_applied_bt == 1) {
        svc_ble_key_hold(usage);
    }
}

void app_network_seek(int seconds)
{
    if (s_applied_bt != 1) {
        char text[12];
        snprintf(text, sizeof(text), "%d", seconds);
        app_network_send("seek", text);
    }
}

void app_network_send_screen(const char *report)
{
    app_network_send("screen", report);
}

void app_network_volume(int level)
{
    if (s_applied_bt != 1) {
        char text[8];
        snprintf(text, sizeof(text), "%d", level);
        app_network_send("volume", text);
    }
}

void app_network_volume_tap(bool up)
{
    if (s_applied_bt == 1) {
        svc_ble_key_tap(up ? SVC_BLE_KEY_VOLUME_UP : SVC_BLE_KEY_VOLUME_DOWN);
    }
}

bool app_network_bluetooth_mode(void)
{
    return s_applied_bt == 1;
}

void app_network_launch(const char *name)
{
    app_network_send("launch", name);
}
