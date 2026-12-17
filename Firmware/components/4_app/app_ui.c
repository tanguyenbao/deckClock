#include <stdio.h>
#include <string.h>
#include "UI.h"
#include "app_alarm.h"
#include "app_clock.h"
#include "app_launch.h"
#include "app_music.h"
#include "app_network.h"
#include "app_ota.h"
#include "app_pc_stats.h"
#include "app_power.h"
#include "app_ui.h"
#include "svc_display.h"

#define APP_UI_PERIOD_MS 33
#define APP_UI_FLAG_BOUND LV_OBJ_FLAG_USER_1

static const struct {
    const char *prefix;
    app_screen_t screen;
} s_screen_names[] = {
    {"dc_desk_clock", APP_SCREEN_CLOCK},     {"dc_pc_performance", APP_SCREEN_PC},
    {"dc_quick_launch", APP_SCREEN_LAUNCH},  {"dc_music", APP_SCREEN_MUSIC},
    {"dc_gpu_detail", APP_SCREEN_GPU},       {"dc_alarm", APP_SCREEN_ALARM},
    {"dc_ble_pairing", APP_SCREEN_BLE},      {"dc_wifi_qr", APP_SCREEN_WIFI_QR},
};

static app_screen_t s_screen = APP_SCREEN_OTHER;
static lv_obj_t *s_current;
static lv_obj_t *s_stale;
static int s_reported = -1; /* app_ui_report_key() last sent */

lv_obj_t *app_ui_find_label(lv_obj_t *root, const char *text)
{
    for (uint32_t i = 0; i < lv_obj_get_child_count(root); i++) {
        lv_obj_t *child = lv_obj_get_child(root, i);
        if (lv_obj_check_type(child, &lv_label_class) && strcmp(lv_label_get_text(child), text) == 0) {
            return child;
        }
        lv_obj_t *found = app_ui_find_label(child, text);
        if (found != NULL) {
            return found;
        }
    }
    return NULL;
}

lv_obj_t *app_ui_find_name(lv_obj_t *root, const char *prefix)
{
    for (uint32_t i = 0; i < lv_obj_get_child_count(root); i++) {
        lv_obj_t *child = lv_obj_get_child(root, i);
        const char *name = lv_obj_get_name(child);
        if (name != NULL && strncmp(name, prefix, strlen(prefix)) == 0) {
            return child;
        }
        lv_obj_t *found = app_ui_find_name(child, prefix);
        if (found != NULL) {
            return found;
        }
    }
    return NULL;
}

lv_obj_t *app_ui_sibling(lv_obj_t *obj, int offset)
{
    return obj == NULL ? NULL : lv_obj_get_child(lv_obj_get_parent(obj), lv_obj_get_index(obj) + offset);
}

void app_ui_set_text(lv_obj_t *label, const char *text)
{
    if (label != NULL && strcmp(lv_label_get_text(label), text) != 0) {
        lv_label_set_text(label, text);
    }
}

app_screen_t app_ui_screen(void)
{
    return s_screen;
}

bool app_ui_screen_report(char *out, size_t size)
{
    static const char *const names[] = {
        [APP_SCREEN_CLOCK] = "clock", [APP_SCREEN_PC] = "pc",        [APP_SCREEN_LAUNCH] = "launch",
        [APP_SCREEN_MUSIC] = "music", [APP_SCREEN_GPU] = "gpu",      [APP_SCREEN_ALARM] = "alarm",
        [APP_SCREEN_BLE] = "ble",     [APP_SCREEN_WIFI_QR] = "wifi",
    };
    if (svc_display_sleeping()) {
        snprintf(out, size, "off");
    } else if (s_screen == APP_SCREEN_OTHER) {
        return false;
    } else if (s_screen == APP_SCREEN_MUSIC) {
        snprintf(out, size, "music\t%s", app_music_cover_id());
    } else {
        snprintf(out, size, "%s", names[s_screen]);
    }
    return true;
}

/* Changes when a new report is due. A new cover alone is not a reason. */
static int app_ui_report_key(void)
{
    if (svc_display_sleeping()) {
        return 1000;
    }
    return s_screen;
}

void app_ui_report_screen(void)
{
    char report[PROTO_ID_MAX + 16];
    svc_display_lock();
    if (app_ui_screen_report(report, sizeof(report))) {
        s_reported = app_ui_report_key();
        app_network_send_screen(report);
    }
    svc_display_unlock();
}

/* Swipe loop: clock -> PC performance -> quick launch -> clock. Swipe up on the clock: Music. */
static void app_ui_on_gesture(lv_event_t *event)
{
    lv_indev_t *indev = lv_indev_active();
    lv_dir_t direction = lv_indev_get_gesture_dir(indev);
    bool to_music = direction == LV_DIR_TOP && s_screen == APP_SCREEN_CLOCK;
    if ((direction != LV_DIR_LEFT && direction != LV_DIR_RIGHT && !to_music) ||
        lv_display_get_screen_prev(NULL) != NULL) {
        return;
    }
    lv_indev_wait_release(indev); /* the swipe must not also click a tile or drag the volume */
    if (to_music) {
        lv_screen_load_anim(dc_music_create(), LV_SCREEN_LOAD_ANIM_MOVE_TOP, 200, 0, true);
        return;
    }
    bool forward = direction == LV_DIR_LEFT;
    lv_obj_t *next;
    if (s_screen == APP_SCREEN_CLOCK) {
        next = forward ? dc_pc_performance_create() : dc_quick_launch_create();
    } else if (s_screen == APP_SCREEN_PC) {
        next = forward ? dc_quick_launch_create() : dc_desk_clock_create();
    } else {
        next = forward ? dc_desk_clock_create() : dc_pc_performance_create();
    }
    lv_screen_load_anim(next, forward ? LV_SCREEN_LOAD_ANIM_MOVE_LEFT : LV_SCREEN_LOAD_ANIM_MOVE_RIGHT,
                        200, 0, true);
}

/* Everything that reacts to a tap sinks and changes shade while a finger is on it: media keys,
 * launch tiles, back arrows, PC cards. Run after the features have added their callbacks. */
static void app_ui_add_press_effect(lv_obj_t *root)
{
    static lv_style_t dark_key, light_key;
    static bool styles_ready;
    if (!styles_ready) {
        styles_ready = true;
        lv_style_init(&dark_key); /* dark key: lights up */
        lv_style_set_translate_y(&dark_key, 3);
        lv_style_set_recolor(&dark_key, lv_color_white());
        lv_style_set_recolor_opa(&dark_key, LV_OPA_30);
        lv_style_init(&light_key); /* silver key: darkens */
        lv_style_set_translate_y(&light_key, 3);
        lv_style_set_recolor(&light_key, lv_color_black());
        lv_style_set_recolor_opa(&light_key, LV_OPA_30);
    }
    for (uint32_t i = 0; i < lv_obj_get_child_count(root); i++) {
        lv_obj_t *child = lv_obj_get_child(root, i);
        const char *name = lv_obj_get_name(child);
        name = name == NULL ? "" : name;
        if (strcmp(name, "disc_seek") == 0) {
            continue; /* a drag surface, not a button */
        }
        /* The theme already styles switches and buttons. */
        if (lv_obj_has_flag(child, LV_OBJ_FLAG_CLICKABLE) && lv_obj_get_event_count(child) > 0 &&
            !lv_obj_check_type(child, &lv_switch_class) && !lv_obj_check_type(child, &lv_button_class)) {
            bool light = strncmp(name, "dc_key_light", 12) == 0 || strncmp(name, "dc_key_primary", 14) == 0 ||
                         (lv_obj_get_style_bg_opa(child, LV_PART_MAIN) > LV_OPA_50 &&
                          lv_color_luminance(lv_obj_get_style_bg_color(child, LV_PART_MAIN)) > 128);
            lv_obj_add_style(child, light ? &light_key : &dark_key, LV_STATE_PRESSED);
        }
        app_ui_add_press_effect(child);
    }
}

static void app_ui_bind(lv_obj_t *screen)
{
    const char *name = lv_obj_get_name(screen);
    s_screen = APP_SCREEN_OTHER;
    for (size_t i = 0; name != NULL && i < sizeof(s_screen_names) / sizeof(s_screen_names[0]); i++) {
        if (strncmp(name, s_screen_names[i].prefix, strlen(s_screen_names[i].prefix)) == 0) {
            s_screen = s_screen_names[i].screen;
        }
    }
    if (s_screen == APP_SCREEN_CLOCK || s_screen == APP_SCREEN_PC || s_screen == APP_SCREEN_LAUNCH) {
        lv_obj_add_event_cb(screen, app_ui_on_gesture, LV_EVENT_GESTURE, NULL);
    }
    /* Every feature drops its old widget pointers and finds the new ones. */
    app_clock_bind(screen);
    app_music_bind(screen);
    app_pc_stats_bind(screen);
    app_launch_bind(screen);
    app_alarm_bind(screen);
    app_network_bind(screen);
    app_ui_add_press_effect(screen);
    lv_obj_add_flag(screen, APP_UI_FLAG_BOUND);
}

static void app_ui_tick(lv_timer_t *timer)
{
    lv_obj_t *screen = lv_screen_active();
    if (!lv_obj_has_flag(screen, APP_UI_FLAG_BOUND)) {
        s_stale = s_current;
        s_current = screen;
        app_ui_bind(screen);
    }
    /* Delete a left screen that nobody else deleted, once no animation uses it. */
    if (s_stale != NULL && lv_display_get_screen_prev(NULL) == NULL) {
        if (s_stale != screen && lv_obj_is_valid(s_stale) && lv_obj_get_parent(s_stale) == NULL) {
            lv_obj_delete(s_stale);
        }
        s_stale = NULL;
    }
    app_network_tick();
    app_clock_tick();
    app_music_tick();
    app_pc_stats_tick();
    app_launch_tick();
    app_alarm_tick();
    app_ota_tick();
    app_power_tick();
    if (app_ui_report_key() != s_reported) {
        app_ui_report_screen();
    }
}

void app_ui_start(void)
{
    lv_screen_load(dc_desk_clock_create());
    lv_timer_create(app_ui_tick, APP_UI_PERIOD_MS, NULL);
}
