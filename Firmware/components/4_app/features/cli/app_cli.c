#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "UI.h"
#include "app_alarm.h"
#include "app_cli.h"
#include "app_launch.h"
#include "app_pc_link.h"
#include "app_power.h"
#include "app_music.h"
#include "app_network.h"
#include "app_ui.h"
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "proto_link.h"
#include "svc_audio.h"
#include "svc_ble.h"
#include "svc_console.h"
#include "svc_display.h"
#include "svc_link.h"
#include "svc_power.h"
#include "svc_time.h"
#include "svc_wifi.h"

#define APP_CLI_ARGS_MAX 4

/* Split on spaces; "double quotes" keep spaces. */
static int app_cli_split(char *line, char *arguments[])
{
    int count = 0;
    while (*line != '\0' && count < APP_CLI_ARGS_MAX) {
        while (*line == ' ') {
            line++;
        }
        if (*line == '\0') {
            break;
        }
        char end = *line == '"' ? '"' : ' ';
        if (end == '"') {
            line++;
        }
        arguments[count++] = line;
        while (*line != '\0' && *line != end) {
            line++;
        }
        if (*line != '\0') {
            *line++ = '\0';
        }
    }
    return count;
}

static void app_cli_check(const char *name, const char *verdict, const char *detail)
{
    svc_console_print("check %s: %s %s\n", name, verdict, detail);
}

/* Run a built-in sample frame through the same parser as the PC app's. */
static void app_cli_feed(const char *format, ...)
{
    char line[128]; /* the parser cuts it up, so it needs a writable copy */
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(line, sizeof(line), format, arguments);
    va_end(arguments);
    app_pc_link_feed(line);
}

static void app_cli_screen(int count, char *arguments[])
{
    char report[PROTO_ID_MAX + 16] = "nothing to report";
    svc_display_lock();
    bool good = app_ui_screen_report(report, sizeof(report));
    char health[96];
    svc_display_health(health, sizeof(health));
    svc_display_unlock();
    app_ui_report_screen();
    for (char *cursor = report; *cursor != '\0'; cursor++) {
        *cursor = *cursor == '\t' ? ' ' : *cursor;
    }
    app_cli_check("screen", good ? "INFO" : "FAIL", report);
    app_cli_check("draw", "INFO", health);
}

static void app_cli_music(int count, char *arguments[])
{
    if (count >= 2 && strcmp(arguments[1], "demo") == 0) {
        app_cli_feed("music\tDemo track\tDeckClock\tDemo album\t30\t200\t1");
    } else if (count >= 3 && strcmp(arguments[1], "seek") == 0) {
        svc_display_lock();
        app_network_seek(atoi(arguments[2]));
        svc_display_unlock();
    }
    char status[96], detail[128];
    svc_display_lock();
    app_music_status(status, sizeof(status));
    snprintf(detail, sizeof(detail), "%s, volume %d", status, app_music_volume_level());
    svc_display_unlock();
    app_cli_check("music", "INFO", detail);
}

static void app_cli_volume(int count, char *arguments[])
{
    if (count >= 2) {
        app_cli_feed("volume\t%d\t0", atoi(arguments[1]));
    }
    char detail[48];
    svc_display_lock();
    snprintf(detail, sizeof(detail), "level %d (-1: none from the app yet)", app_music_volume_level());
    svc_display_unlock();
    app_cli_check("volume", "INFO", detail);
}

static void app_cli_help(int count, char *arguments[])
{
    svc_console_print("lcd | touch | backlight [0..100] | rtc | sntp | battery | speaker\n");
    svc_console_print("wifi | wifi set <ssid> <password> | wifi prov | ble_prov\n");
    svc_console_print("alarm list | alarm set <1..8> <HH:MM> | alarm del <n> | alarm stop\n");
    svc_console_print("token | keep_on [0|1] | tiles | ota | mem | help\n");
    svc_console_print("screen | music [demo | seek <s>] | volume [0..100]\n");
}

static void app_cli_mem(int count, char *arguments[])
{
    svc_console_print("internal free %u (min %u)  psram free %u\n",
                      (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                      (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL),
                      (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
}

static void app_cli_lcd(int count, char *arguments[])
{
    svc_display_set_sleep(false);
    svc_display_test_fill(0xF800, 700);
    svc_display_test_fill(0x07E0, 700);
    svc_display_test_fill(0x001F, 700);
    app_cli_check("lcd", "INFO", "shown red, green, blue");
}

static void app_cli_touch(int count, char *arguments[])
{
    int x, y;
    char detail[48];
    if (svc_display_last_touch(&x, &y)) {
        snprintf(detail, sizeof(detail), "last touch x=%d y=%d", x, y);
    } else {
        snprintf(detail, sizeof(detail), "no touch seen yet");
    }
    app_cli_check("touch", "INFO", detail);
}

static void app_cli_backlight(int count, char *arguments[])
{
    svc_display_set_brightness(count > 1 ? atoi(arguments[1]) : 80);
    app_cli_check("backlight", "INFO", "brightness set");
}

static void app_cli_rtc(int count, char *arguments[])
{
    struct tm utc;
    char detail[40] = "no valid time";
    bool good = svc_time_read_rtc(&utc) == ESP_OK && utc.tm_year + 1900 >= 2026;
    if (good) {
        strftime(detail, sizeof(detail), "%Y-%m-%d %H:%M:%S UTC", &utc);
    }
    app_cli_check("rtc", good ? "PASS" : "FAIL", detail);
}

static void app_cli_sntp(int count, char *arguments[])
{
    bool synced = svc_time_synced();
    app_cli_check("sntp", synced ? "PASS" : "FAIL", synced ? "synchronised" : "not synchronised since boot");
}

static void app_cli_battery(int count, char *arguments[])
{
    app_cli_check("battery", "INFO", svc_power_on_battery() ? "on battery" : "USB power or unknown");
}

static void app_cli_speaker(int count, char *arguments[])
{
    svc_audio_beep(1000, 600);
    app_cli_check("speaker", "INFO", "1 kHz for 0.6 s queued");
}

static void app_cli_wifi(int count, char *arguments[])
{
    if (count >= 3 && strcmp(arguments[1], "set") == 0) {
        esp_err_t result = svc_wifi_set_credentials(arguments[2], count > 3 ? arguments[3] : "");
        app_cli_check("wifi", result == ESP_OK ? "INFO" : "FAIL",
                      result == ESP_OK ? "stored, switching to Wi-Fi mode" : "rejected");
        if (result == ESP_OK) {
            svc_display_lock();
            lv_subject_set_int(&subject_bt_mode, 0);
            svc_display_unlock();
        }
        return;
    }
    if (count >= 2 && strcmp(arguments[1], "prov") == 0) {
        app_cli_check("wifi", "INFO", "opening the QR screen");
        svc_display_lock();
        svc_display_set_sleep(false);
        lv_screen_load(dc_wifi_qr_create());
        svc_display_unlock();
        return;
    }
    char ip[16];
    char detail[64] = "no IP address";
    bool connected = svc_wifi_ip(ip, sizeof(ip));
    if (connected) {
        snprintf(detail, sizeof(detail), "ip %s port %d app %s", ip, SVC_LINK_PORT,
                 svc_link_connected() ? "connected" : "not connected");
    }
    app_cli_check("wifi", connected ? "PASS" : "FAIL", detail);
}

static void app_cli_ble(int count, char *arguments[])
{
    char detail[64];
    snprintf(detail, sizeof(detail), "%s %s", app_network_name(), svc_ble_connected() ? "connected" : "not connected");
    app_cli_check("ble_prov", "INFO", detail);
}

static void app_cli_alarm_list(void)
{
    svc_display_lock();
    for (int slot = 0; slot < PROTO_ALARM_SLOTS; slot++) {
        const app_alarm_t *alarm = app_alarm_get(slot);
        if (alarm != NULL) {
            svc_console_print("alarm %d %02u:%02u days 0x%02x %s %s\n", slot + 1, alarm->hour, alarm->minute,
                              alarm->days, alarm->enabled ? "on" : "off", alarm->label);
        }
    }
    svc_display_unlock();
}

static void app_cli_alarm(int count, char *arguments[])
{
    const char *action = count > 1 ? arguments[1] : "list";
    int slot = count > 2 ? atoi(arguments[2]) - 1 : -1;
    int hour = -1, minute = -1;
    bool good = false;
    if (strcmp(action, "list") == 0) {
        app_cli_alarm_list();
        good = true;
    } else if (strcmp(action, "stop") == 0) {
        svc_display_lock();
        app_alarm_stop();
        svc_display_unlock();
        good = true;
    } else if (strcmp(action, "del") == 0) {
        svc_display_lock();
        good = app_alarm_delete(slot);
        svc_display_unlock();
    } else if (strcmp(action, "set") == 0 && count == 4 && sscanf(arguments[3], "%d:%d", &hour, &minute) == 2 &&
               hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59) {
        svc_display_lock();
        const app_alarm_t *stored = app_alarm_get(slot);
        app_alarm_t alarm = stored != NULL ? *stored : (app_alarm_t) {.days = 0x7F};
        alarm.hour = (uint8_t)hour;
        alarm.minute = (uint8_t)minute;
        alarm.enabled = 1;
        good = app_alarm_set(slot, &alarm);
        svc_display_unlock();
    }
    app_cli_check("alarm", good ? "PASS" : "FAIL",
                  good ? "done" : "usage: alarm list | set <1..8> <HH:MM> | del <1..8> | stop");
}

static void app_cli_token(int count, char *arguments[])
{
    char token[PROTO_ID_MAX];
    app_pc_link_token(token);
    svc_console_print("token %s\n", token);
}

static void app_cli_keep_on(int count, char *arguments[])
{
    svc_display_lock();
    if (count > 1) {
        app_power_set_keep_on(arguments[1][0] == '1');
        app_pc_link_send_keep_on();
    }
    bool keep_on = app_power_keep_on();
    svc_display_unlock();
    app_cli_check("keep_on", "INFO", keep_on ? "1" : "0");
}

static void app_cli_tiles(int count, char *arguments[])
{
    int named, icons;
    char detail[64];
    svc_display_lock();
    app_launch_status(&named, &icons);
    svc_display_unlock();
    snprintf(detail, sizeof(detail), "%d names, %d icons from the PC", named, icons);
    app_cli_check("tiles", "INFO", detail);
}

static void app_cli_ota(int count, char *arguments[])
{
    app_cli_check("ota", "INFO", esp_app_get_description()->version);
}

static const struct {
    const char *name;
    void (*run)(int count, char *arguments[]);
} s_commands[] = {
    {"help", app_cli_help},       {"mem", app_cli_mem},         {"lcd", app_cli_lcd},
    {"touch", app_cli_touch},     {"backlight", app_cli_backlight},
    {"rtc", app_cli_rtc},         {"sntp", app_cli_sntp},       {"battery", app_cli_battery},
    {"speaker", app_cli_speaker}, {"wifi", app_cli_wifi},       {"ble_prov", app_cli_ble},
    {"alarm", app_cli_alarm},     {"screen", app_cli_screen},   {"music", app_cli_music},
    {"volume", app_cli_volume},   {"token", app_cli_token},     {"keep_on", app_cli_keep_on},
    {"tiles", app_cli_tiles},     {"ota", app_cli_ota},
};

void app_cli_line(char *line)
{
    if (app_pc_link_feed(line)) {
        return;
    }
    char *arguments[APP_CLI_ARGS_MAX];
    int count = app_cli_split(line, arguments);
    if (count == 0) {
        return;
    }
    for (size_t i = 0; i < sizeof(s_commands) / sizeof(s_commands[0]); i++) {
        if (strcmp(arguments[0], s_commands[i].name) == 0) {
            s_commands[i].run(count, arguments);
            return;
        }
    }
    svc_console_print("unknown command, try help\n");
}
