#include <stdio.h>
#include <stdlib.h>
#include "UI.h"
#include "app_music.h"
#include "app_music_volume.h"
#include "app_network.h"
#include "app_ui.h"
#include "esp_timer.h"

#define APP_MUSIC_VOLUME_TRAVEL_PX 240 /* 0..100 */
#define APP_MUSIC_VOLUME_START_PX  10
#define APP_MUSIC_VOLUME_SEND_US   (100 * 1000)
#define APP_MUSIC_VOLUME_KEY_STEPS 50 /* a volume key is 2 % on Windows */
#define APP_MUSIC_VOLUME_TAPS_PER_TICK 4

enum { APP_MUSIC_VOLUME_HIDDEN, APP_MUSIC_VOLUME_TEXT, APP_MUSIC_VOLUME_BAR };

static int s_level = -1; /* -1 until the app sends one */
static bool s_muted;
static lv_point_t s_press;
static bool s_dragging; /* the travel passed the threshold */
static int s_level_from;
static int s_level_sent;
static int64_t s_sent_at_us;
static int s_taps_target; /* Bluetooth: signed key taps asked for by this drag */
static int s_taps_done;
static lv_obj_t *s_box; /* readout; NULL away from the Music screen */
static lv_obj_t *s_label;
static lv_obj_t *s_bar;

static void app_music_volume_view(int view)
{
    if (s_box != NULL) {
        lv_obj_set_flag(s_box, LV_OBJ_FLAG_HIDDEN, view == APP_MUSIC_VOLUME_HIDDEN);
        lv_obj_set_flag(s_bar, LV_OBJ_FLAG_HIDDEN, view != APP_MUSIC_VOLUME_BAR);
    }
}

static void app_music_volume_text(const char *text, int view)
{
    if (s_box != NULL) {
        lv_label_set_text(s_label, text);
        app_music_volume_view(view);
    }
}

/* Same place and look as the "volume_mockup" box of UI/screens/dc_music.xml. */
static void app_music_volume_create(lv_obj_t *screen)
{
    s_box = lv_obj_create(screen);
    lv_obj_remove_style_all(s_box);
    lv_obj_set_pos(s_box, 12, 166);
    lv_obj_set_size(s_box, 142, 40);
    lv_obj_remove_flag(s_box, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(s_box, LV_OBJ_FLAG_SCROLLABLE);

    s_label = lv_label_create(s_box);
    lv_obj_set_width(s_label, 142);
    lv_obj_set_style_text_font(s_label, dc_18, 0);
    lv_obj_set_style_text_color(s_label, lv_color_hex(0xF2F4F7), 0);
    lv_obj_set_style_text_align(s_label, LV_TEXT_ALIGN_CENTER, 0);

    s_bar = lv_bar_create(s_box);
    lv_obj_remove_style_all(s_bar);
    lv_obj_set_pos(s_bar, 21, 30);
    lv_obj_set_size(s_bar, 100, 4);
    lv_obj_remove_flag(s_bar, LV_OBJ_FLAG_CLICKABLE);
    lv_bar_set_range(s_bar, 0, 100);
    lv_obj_set_style_bg_color(s_bar, lv_color_hex(0x15171B), 0);
    lv_obj_set_style_bg_opa(s_bar, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(s_bar, 2, 0);
    lv_obj_set_style_bg_color(s_bar, lv_color_hex(0xE9EBEF), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(s_bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(s_bar, 2, LV_PART_INDICATOR);

    app_music_volume_view(APP_MUSIC_VOLUME_HIDDEN);
}

void app_music_volume_bind(lv_obj_t *screen)
{
    s_box = NULL; /* the old screen may be gone already */
    app_music_volume_release();
    if (screen == NULL) {
        return;
    }
    lv_obj_t *mockup = app_ui_find_name(screen, "volume_mockup");
    if (mockup != NULL) {
        lv_obj_delete(mockup); /* present once the UI is exported again */
    }
    app_music_volume_create(screen);
}

static void app_music_volume_show(void)
{
    if (app_network_bluetooth_mode()) {
        if (s_taps_target != 0) {
            app_music_volume_text(s_taps_target > 0 ? "Volume +" : "Volume -", APP_MUSIC_VOLUME_TEXT);
        }
        return;
    }
    if (s_level < 0) {
        app_music_volume_text("Volume --", APP_MUSIC_VOLUME_TEXT);
        return;
    }
    char text[24];
    snprintf(text, sizeof(text), "%s %d%%", s_muted ? "Muted" : "Volume", s_level);
    if (s_box != NULL) {
        lv_bar_set_value(s_bar, s_level, LV_ANIM_OFF);
    }
    app_music_volume_text(text, APP_MUSIC_VOLUME_BAR);
}

void app_music_volume_press(lv_point_t point)
{
    s_press = point;
    s_dragging = false;
}

void app_music_volume_move(lv_point_t point)
{
    int travel = s_press.y - point.y; /* up is louder */
    if (!s_dragging) {
        if (abs(travel) < APP_MUSIC_VOLUME_START_PX || abs(travel) <= abs(point.x - s_press.x)) {
            return;
        }
        s_dragging = true;
        s_level_from = s_level;
        s_level_sent = -1;
        s_sent_at_us = 0;
        s_taps_target = 0;
        s_taps_done = 0;
    }
    if (app_network_bluetooth_mode()) {
        s_taps_target = travel * APP_MUSIC_VOLUME_KEY_STEPS / APP_MUSIC_VOLUME_TRAVEL_PX;
    } else if (s_level_from >= 0) {
        int level = s_level_from + travel * 100 / APP_MUSIC_VOLUME_TRAVEL_PX;
        s_level = level < 0 ? 0 : level > 100 ? 100 : level;
        int64_t now = esp_timer_get_time();
        if (s_level != s_level_sent && now - s_sent_at_us >= APP_MUSIC_VOLUME_SEND_US) {
            app_network_volume(s_level);
            s_level_sent = s_level;
            s_sent_at_us = now;
        }
    }
    app_music_volume_show();
}

void app_music_volume_release(void)
{
    if (!s_dragging) {
        return;
    }
    s_dragging = false;
    if (!app_network_bluetooth_mode() && s_level >= 0) {
        app_network_volume(s_level);
    }
    app_music_volume_view(APP_MUSIC_VOLUME_HIDDEN);
}

/* A few taps per tick, so a fast drag does not run out of BLE buffers. */
void app_music_volume_tick(void)
{
    for (int i = 0; i < APP_MUSIC_VOLUME_TAPS_PER_TICK && s_taps_done != s_taps_target; i++) {
        bool up = s_taps_target > s_taps_done;
        app_network_volume_tap(up);
        s_taps_done += up ? 1 : -1;
    }
}

void app_music_volume_remote(int level, bool muted)
{
    if (!s_dragging) {
        s_level = level;
        s_muted = muted;
    }
}

int app_music_volume_level(void)
{
    return s_level;
}
