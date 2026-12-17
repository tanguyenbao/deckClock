#include <stdio.h>
#include <string.h>
#include "UI.h"
#include "app_alarm.h"
#include "app_ui.h"
#include "svc_audio.h"
#include "svc_display.h"
#include "svc_settings.h"
#include "svc_time.h"

#define APP_ALARM_OLD_COUNT 3
#define APP_ALARM_KEY "alarms8"

static app_alarm_t s_alarms[PROTO_ALARM_SLOTS];
static app_alarm_listener_t s_listener;
static int s_last_minute = -1;
static int s_ringing = -1;
static uint32_t s_ring_started;

/* The list, laid out as UI/screens/dc_alarm_list.xml; one row per used slot. */
static lv_obj_t *s_screen;
static lv_obj_t *s_count;
static lv_obj_t *s_list;
static lv_obj_t *s_row[PROTO_ALARM_SLOTS]; /* NULL while the slot has no row */
static lv_obj_t *s_time[PROTO_ALARM_SLOTS];
static lv_obj_t *s_note[PROTO_ALARM_SLOTS];
static lv_obj_t *s_switch[PROTO_ALARM_SLOTS];
static bool s_dirty;

/* The three fixed alarms of the first firmware, converted once. */
static void app_alarm_load_old(void)
{
    struct {
        uint8_t hour, minute, enabled, days;
    } old[APP_ALARM_OLD_COUNT] = {{6, 30, 0, 0x3E}, {8, 0, 0, 0x41}, {22, 0, 0, 0x7F}};
    svc_settings_get("alarms", old, sizeof(old)); /* keeps the defaults if there are none */
    memset(s_alarms, 0, sizeof(s_alarms));
    for (int i = 0; i < APP_ALARM_OLD_COUNT; i++) {
        s_alarms[i] = (app_alarm_t) {
            .used = 1, .hour = old[i].hour, .minute = old[i].minute, .enabled = old[i].enabled, .days = old[i].days};
    }
    svc_settings_set(APP_ALARM_KEY, s_alarms, sizeof(s_alarms));
}

void app_alarm_init(void)
{
    if (!svc_settings_get(APP_ALARM_KEY, s_alarms, sizeof(s_alarms))) {
        app_alarm_load_old();
    }
}

void app_alarm_listen(app_alarm_listener_t listener)
{
    s_listener = listener;
}

static void app_alarm_notify(app_alarm_event_t event, int slot)
{
    if (s_listener != NULL) {
        s_listener(event, slot);
    }
}

static void app_alarm_store(void)
{
    svc_settings_set(APP_ALARM_KEY, s_alarms, sizeof(s_alarms));
    s_dirty = true;
    app_alarm_notify(APP_ALARM_CHANGED, -1);
}

const app_alarm_t *app_alarm_get(int slot)
{
    return slot >= 0 && slot < PROTO_ALARM_SLOTS && s_alarms[slot].used ? &s_alarms[slot] : NULL;
}

bool app_alarm_set(int slot, const app_alarm_t *alarm)
{
    if (slot < 0 || slot >= PROTO_ALARM_SLOTS || alarm->hour > 23 || alarm->minute > 59 || alarm->days > 0x7F) {
        return false;
    }
    s_alarms[slot] = *alarm;
    s_alarms[slot].used = 1;
    s_alarms[slot].label[PROTO_LABEL_BYTES - 1] = '\0';
    app_alarm_store();
    return true;
}

bool app_alarm_delete(int slot)
{
    if (app_alarm_get(slot) == NULL) {
        return false;
    }
    if (s_ringing == slot) {
        app_alarm_stop();
    }
    memset(&s_alarms[slot], 0, sizeof(s_alarms[slot]));
    app_alarm_store();
    return true;
}

void app_alarm_stop(void)
{
    svc_audio_alarm(false); /* the tick reports it */
}

static void app_alarm_days_text(char *out, size_t size, uint8_t days)
{
    static const char *const names[] = {"Su", "Mo", "Tu", "We", "Th", "Fr", "Sa"};
    if (days == 0) {
        snprintf(out, size, "Once");
    } else if (days == 0x7F) {
        snprintf(out, size, "Every day");
    } else if (days == 0x3E) {
        snprintf(out, size, "Mon \xE2\x80\x93 Fri");
    } else if (days == 0x41) {
        snprintf(out, size, "Weekend");
    } else {
        size_t used = 0;
        for (int i = 0; i < 7 && used + 4 < size; i++) {
            if (days & (1 << i)) {
                used += snprintf(out + used, size - used, "%s%s", used ? " " : "", names[i]);
            }
        }
    }
}

static void app_alarm_on_switch(lv_event_t *event)
{
    int slot = (int)(intptr_t)lv_event_get_user_data(event);
    if (s_alarms[slot].used) {
        s_alarms[slot].enabled = lv_obj_has_state(lv_event_get_target_obj(event), LV_STATE_CHECKED);
        app_alarm_store();
    }
}

static lv_obj_t *app_alarm_label(lv_obj_t *parent, int x, int y, const lv_font_t *font, uint32_t color)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_obj_set_pos(label, x, y);
    lv_obj_set_style_text_font(label, font, 0);
    lv_obj_set_style_text_color(label, lv_color_hex(color), 0);
    return label;
}

/* The switch look of dc_alarm.xml. */
static lv_obj_t *app_alarm_switch(lv_obj_t *parent, int slot)
{
    lv_obj_t *toggle = lv_switch_create(parent);
    lv_obj_set_pos(toggle, 413, 14);
    lv_obj_set_size(toggle, 52, 30);
    lv_obj_set_style_radius(toggle, 100, 0);
    lv_obj_set_style_radius(toggle, 100, LV_PART_INDICATOR);
    lv_obj_set_style_radius(toggle, 100, LV_PART_KNOB);
    lv_obj_set_style_bg_color(toggle, lv_color_hex(0x26282E), 0);
    lv_obj_set_style_bg_opa(toggle, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(toggle, lv_color_hex(0xE0E2E6), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(toggle, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(toggle, lv_color_hex(0x3A3D44), LV_PART_KNOB);
    lv_obj_set_style_bg_color(toggle, lv_color_hex(0xF8F9FA), LV_PART_KNOB | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(toggle, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_pad_all(toggle, -3, LV_PART_KNOB);
    lv_obj_add_event_cb(toggle, app_alarm_on_switch, LV_EVENT_VALUE_CHANGED, (void *)(intptr_t)slot);
    return toggle;
}

static void app_alarm_add_row(int slot)
{
    lv_obj_t *row = lv_obj_create(s_list);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, 480, 58);
    lv_obj_set_style_border_width(row, 1, 0);
    lv_obj_set_style_border_color(row, lv_color_hex(0x2E3138), 0);
    lv_obj_set_style_border_side(row, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);
    s_row[slot] = row;
    s_time[slot] = app_alarm_label(row, 16, 6, dc_22, 0xF2F3F5);
    s_note[slot] = app_alarm_label(row, 17, 35, dc_12, 0x9CA1AA);
    lv_obj_set_size(s_note[slot], 370, 18);
    lv_label_set_long_mode(s_note[slot], LV_LABEL_LONG_MODE_DOTS);
    s_switch[slot] = app_alarm_switch(row, slot);
}

static void app_alarm_show_row(int slot)
{
    const app_alarm_t *alarm = &s_alarms[slot];
    char text[PROTO_LABEL_BYTES + 32];
    snprintf(text, sizeof(text), "%02u:%02u", alarm->hour, alarm->minute);
    app_ui_set_text(s_time[slot], text);
    char days[24];
    app_alarm_days_text(days, sizeof(days), alarm->days);
    snprintf(text, sizeof(text), "%s%s%s", alarm->label, alarm->label[0] ? " \xC2\xB7 " : "", days);
    lv_label_set_text(s_note[slot], text); /* dots mode rewrites the text, so no comparing */
    lv_obj_set_state(s_switch[slot], LV_STATE_CHECKED, alarm->enabled);
}

/* Rows that stay are updated in place, so the list keeps its scroll position. */
static void app_alarm_fill(void)
{
    int count = 0;
    for (int slot = 0; slot < PROTO_ALARM_SLOTS; slot++) {
        if (!s_alarms[slot].used) {
            if (s_row[slot] != NULL) {
                lv_obj_delete(s_row[slot]);
                s_row[slot] = NULL;
            }
            continue;
        }
        if (s_row[slot] == NULL) {
            app_alarm_add_row(slot);
        }
        lv_obj_move_to_index(s_row[slot], count++);
        app_alarm_show_row(slot);
    }
    lv_label_set_text_fmt(s_count, "%d / %d", count, PROTO_ALARM_SLOTS);
    s_dirty = false;
}

/* Keep the header of the XML screen (up to its title) and replace what follows. */
void app_alarm_bind(lv_obj_t *screen)
{
    s_screen = NULL;
    memset(s_row, 0, sizeof(s_row));
    if (app_ui_screen() != APP_SCREEN_ALARM) {
        return;
    }
    lv_obj_t *title = app_ui_find_label(screen, "Alarm");
    if (title == NULL) {
        return;
    }
    uint32_t keep = lv_obj_get_index(title) + 1;
    while (lv_obj_get_child_count(screen) > keep) {
        lv_obj_delete(lv_obj_get_child(screen, keep));
    }
    s_screen = screen;

    s_count = app_alarm_label(screen, 380, 21, dc_12, 0x9CA1AA);
    lv_obj_set_width(s_count, 86);
    lv_obj_set_style_text_align(s_count, LV_TEXT_ALIGN_RIGHT, 0);

    s_list = lv_obj_create(screen);
    lv_obj_remove_style_all(s_list);
    lv_obj_set_pos(s_list, 0, 56);
    lv_obj_set_size(s_list, 480, 264);
    lv_obj_set_flex_flow(s_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scroll_dir(s_list, LV_DIR_VER);
    lv_obj_set_style_width(s_list, 4, LV_PART_SCROLLBAR);
    lv_obj_set_style_radius(s_list, 2, LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_color(s_list, lv_color_hex(0x6F7681), LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(s_list, LV_OPA_COVER, LV_PART_SCROLLBAR);
    app_alarm_fill();
}

static void app_alarm_follow_ringing(void)
{
    if (s_ringing < 0) {
        return;
    }
    if (svc_audio_alarm_active()) {
        uint32_t ringing_ms = lv_tick_elaps(s_ring_started);
        if (ringing_ms > 500 && lv_display_get_inactive_time(NULL) < ringing_ms - 500) {
            svc_audio_alarm(false); /* touched since it started */
        }
        return;
    }
    int slot = s_ringing;
    s_ringing = -1;
    app_alarm_notify(APP_ALARM_STOPPED, slot);
}

void app_alarm_tick(void)
{
    app_alarm_follow_ringing();
    if (s_dirty && s_screen != NULL && s_screen == lv_screen_active()) {
        app_alarm_fill();
    }
    struct tm now;
    if (!svc_time_now(&now) || now.tm_min == s_last_minute) {
        return;
    }
    s_last_minute = now.tm_min;
    for (int i = 0; i < PROTO_ALARM_SLOTS; i++) {
        app_alarm_t *alarm = &s_alarms[i];
        if (!alarm->used || !alarm->enabled || alarm->hour != now.tm_hour || alarm->minute != now.tm_min ||
            (alarm->days != 0 && !(alarm->days & (1 << now.tm_wday)))) {
            continue;
        }
        svc_display_set_sleep(false);
        s_ring_started = lv_tick_get();
        s_ringing = i;
        svc_audio_alarm(true);
        app_alarm_notify(APP_ALARM_RING, i);
        if (alarm->days == 0) {
            alarm->enabled = 0;
            app_alarm_store();
        }
    }
}
