#include <math.h>
#include <stdio.h>
#include <string.h>
#include "UI.h"
#include "app_music.h"
#include "app_music_volume.h"
#include "app_network.h"
#include "app_ui.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "svc_ble.h"

#define APP_MUSIC_ICON_PLAY  "\xEF\x81\x8B"
#define APP_MUSIC_ICON_PAUSE "\xEF\x81\x8C"
#define APP_MUSIC_DISC_X 240
#define APP_MUSIC_DISC_Y 116
#define APP_MUSIC_DISC_RADIUS 110      /* the 220 px vinyl image */
#define APP_MUSIC_DISC_DEAD_RADIUS 20  /* too close to the centre to read an angle */
#define APP_MUSIC_SEEK_START_DEGREES 8.0f
#define APP_MUSIC_SECONDS_PER_TURN 60.0f
#define APP_MUSIC_ROTATE_STEP 15 /* 0.1 degree per UI tick: one turn in 8 s */

typedef struct {
    const char *link_name;
    uint16_t usage;
} app_music_key_t;

/* In the order of the keys in dc_media_bar. */
static const app_music_key_t s_keys[] = {
    {"repeat", SVC_BLE_KEY_REPEAT},
    {"prev", SVC_BLE_KEY_PREVIOUS},
    {"play", SVC_BLE_KEY_PLAY_PAUSE},
    {"next", SVC_BLE_KEY_NEXT},
};

static int s_position_s;
static int s_length_s;
static bool s_playing;
static int64_t s_position_at_us;
static int s_shown_position = -1;

static uint8_t *s_cover;         /* shown */
static uint8_t *s_cover_staging; /* being received */
static size_t s_cover_offset;
static bool s_cover_receiving;
static bool s_has_cover;
static bool s_cover_changed;
static lv_image_dsc_t s_cover_image;

static lv_obj_t *s_cover_slot;
static lv_obj_t *s_cover_view;
static lv_obj_t *s_play_label;
static int s_rotation;

/* What the current press is: decided by where it starts. */
typedef enum {
    APP_MUSIC_DRAG_NONE,
    APP_MUSIC_DRAG_SEEK,   /* started on the disc */
    APP_MUSIC_DRAG_VOLUME, /* started outside it */
} app_music_drag_t;

static app_music_drag_t s_drag;
static char s_cover_id[PROTO_ID_MAX];
static char s_cover_id_staging[PROTO_ID_MAX];
static char s_title[PROTO_TEXT_MAX];

static bool s_seeking;
static bool s_seek_angle_valid;
static float s_seek_angle;
static float s_seek_turned;
static int s_seek_from;
static int s_seek_target;

static int app_music_position(void)
{
    int position = s_position_s;
    if (s_playing) {
        position += (int)((esp_timer_get_time() - s_position_at_us) / 1000000);
    }
    return s_length_s > 0 && position > s_length_s ? s_length_s : position;
}

static void app_music_format(lv_subject_t *subject, int seconds)
{
    char text[24];
    snprintf(text, sizeof(text), "%02d:%02d", seconds / 60, seconds % 60);
    lv_subject_copy_string(subject, text);
}

void app_music_init(void)
{
    s_cover = heap_caps_malloc(PROTO_COVER_BYTES, MALLOC_CAP_SPIRAM);
    s_cover_staging = heap_caps_malloc(PROTO_COVER_BYTES, MALLOC_CAP_SPIRAM);
    s_cover_image = (lv_image_dsc_t) {
        .header = {.magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_RGB565,
                   .w = PROTO_COVER_SIDE, .h = PROTO_COVER_SIDE, .stride = PROTO_COVER_SIDE * 2},
        .data_size = PROTO_COVER_BYTES,
        .data = s_cover,
    };
    lv_subject_copy_string(&subject_music_title, "No music");
    lv_subject_copy_string(&subject_music_artist, "");
    lv_subject_copy_string(&subject_music_line, "");
    app_music_format(&subject_music_position, 0);
    app_music_format(&subject_music_length, 0);
    lv_subject_set_int(&subject_music_progress, 0);
}

static void app_music_on_key(lv_event_t *event)
{
    const app_music_key_t *key = lv_event_get_user_data(event);
    app_network_media_key(key->link_name, key->usage);
}

/* Stop seeking without asking for a position. */
static void app_music_seek_cancel(void)
{
    if (s_seeking) {
        s_seeking = false;
        app_network_media_hold(0);
        lv_subject_set_int(&subject_music_seeking, 0);
    }
}

/* One touch sample of a drag that started on the disc: a full turn is one minute. */
static void app_music_on_seek(lv_point_t point, bool pressed)
{
    float dx = point.x - APP_MUSIC_DISC_X;
    float dy = point.y - APP_MUSIC_DISC_Y;
    if (pressed) {
        s_seek_turned = 0;
        s_seek_from = app_music_position();
        s_seek_angle_valid = false;
    }
    if (dx * dx + dy * dy < APP_MUSIC_DISC_DEAD_RADIUS * APP_MUSIC_DISC_DEAD_RADIUS) {
        s_seek_angle_valid = false; /* crossing the centre must not jump half a turn */
        return;
    }
    float angle = atan2f(dy, dx) * 180.0f / 3.14159265f;
    float step = s_seek_angle_valid ? angle - s_seek_angle : 0.0f;
    step += step > 180.0f ? -360.0f : step < -180.0f ? 360.0f : 0.0f;
    s_seek_angle = angle;
    s_seek_angle_valid = true;
    s_seek_turned += step;
    if (!s_seeking && fabsf(s_seek_turned) < APP_MUSIC_SEEK_START_DEGREES) {
        return;
    }
    if (app_network_bluetooth_mode()) {
        /* A BLE media key cannot seek to a position, only wind; no time is known to show. */
        s_seeking = true;
        app_network_media_hold(s_seek_turned > 0 ? SVC_BLE_KEY_FORWARD : SVC_BLE_KEY_REWIND);
        return;
    }
    if (s_length_s <= 0) {
        return; /* no track, or a live stream */
    }
    s_seeking = true;
    s_seek_target = s_seek_from + (int)(s_seek_turned / 360.0f * APP_MUSIC_SECONDS_PER_TURN);
    s_seek_target = s_seek_target < 0 ? 0 : s_seek_target > s_length_s ? s_length_s : s_seek_target;
    app_music_format(&subject_music_seek_time, s_seek_target);
    lv_subject_set_int(&subject_music_seeking, 1);
}

static void app_music_seek_release(void)
{
    if (!s_seeking) {
        return;
    }
    if (!app_network_bluetooth_mode()) {
        app_network_seek(s_seek_target);
        /* Show the target now; the app confirms it with its next "music". */
        s_position_s = s_seek_target;
        s_position_at_us = esp_timer_get_time();
        s_shown_position = -1;
    }
    app_music_seek_cancel();
}

/* Presses on the disc area or on the bare screen; keys handle their own. */
static void app_music_on_touch(lv_event_t *event)
{
    lv_event_code_t code = lv_event_get_code(event);
    if (code == LV_EVENT_PRESSED || code == LV_EVENT_PRESSING) {
        lv_point_t point;
        lv_indev_get_point(lv_indev_active(), &point);
        if (code == LV_EVENT_PRESSED) {
            int dx = point.x - APP_MUSIC_DISC_X;
            int dy = point.y - APP_MUSIC_DISC_Y;
            s_drag = dx * dx + dy * dy <= APP_MUSIC_DISC_RADIUS * APP_MUSIC_DISC_RADIUS ? APP_MUSIC_DRAG_SEEK
                                                                                    : APP_MUSIC_DRAG_VOLUME;
            if (s_drag == APP_MUSIC_DRAG_VOLUME) {
                app_music_volume_press(point);
            }
        }
        if (s_drag == APP_MUSIC_DRAG_SEEK) {
            app_music_on_seek(point, code == LV_EVENT_PRESSED);
        } else if (s_drag == APP_MUSIC_DRAG_VOLUME) {
            app_music_volume_move(point);
        }
        return;
    }
    if (s_drag == APP_MUSIC_DRAG_SEEK) {
        if (code == LV_EVENT_RELEASED) {
            app_music_seek_release();
        } else {
            app_music_seek_cancel();
        }
    } else if (s_drag == APP_MUSIC_DRAG_VOLUME) {
        app_music_volume_release();
    }
    s_drag = APP_MUSIC_DRAG_NONE;
}

static void app_music_hook_touch(lv_obj_t *obj)
{
    lv_obj_add_event_cb(obj, app_music_on_touch, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(obj, app_music_on_touch, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(obj, app_music_on_touch, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(obj, app_music_on_touch, LV_EVENT_PRESS_LOST, NULL);
}

void app_music_bind(lv_obj_t *screen)
{
    s_play_label = NULL;
    s_cover_slot = NULL;
    s_cover_view = NULL;
    app_music_seek_cancel();
    app_music_volume_bind(app_ui_find_name(screen, "disc_seek") != NULL ? screen : NULL);
    s_drag = APP_MUSIC_DRAG_NONE;
    lv_obj_t *bar = app_ui_find_name(screen, "dc_media_bar_");
    if (bar != NULL) {
        for (size_t i = 0; i < sizeof(s_keys) / sizeof(s_keys[0]); i++) {
            lv_obj_add_event_cb(lv_obj_get_child(bar, i), app_music_on_key, LV_EVENT_SHORT_CLICKED, (void *)&s_keys[i]);
        }
        s_play_label = lv_obj_get_child(lv_obj_get_child(bar, 2), 1);
    }
    lv_obj_t *disc = app_ui_find_name(screen, "disc_seek");
    if (disc != NULL) {
        app_music_hook_touch(disc);
        app_music_hook_touch(screen); /* the ring of the vinyl and everything outside it */
    }
    /* The song line of the desk clock: the exported screen holds only the mockup text. */
    lv_obj_t *line = app_ui_find_label(screen, "Artist - Song title");
    if (line != NULL && app_ui_find_name(screen, "disc_seek") == NULL) {
        lv_label_set_long_mode(line, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_height(line, 18);
        lv_obj_set_style_max_width(line, 420, 0);
        lv_label_bind_text(line, &subject_music_line, NULL);
    }
    s_cover_slot = app_ui_find_name(screen, "cover");
    s_cover_changed = true;
}

static void app_music_show_cover(void)
{
    if (s_cover_slot == NULL || !s_has_cover) {
        return;
    }
    if (s_cover_view == NULL) {
        lv_obj_add_flag(lv_obj_get_child(s_cover_slot, 0), LV_OBJ_FLAG_HIDDEN); /* note glyph */
        s_cover_view = lv_image_create(s_cover_slot);
        lv_obj_center(s_cover_view);
        lv_image_set_pivot(s_cover_view, PROTO_COVER_SIDE / 2, PROTO_COVER_SIDE / 2);
    }
    lv_image_cache_drop(&s_cover_image);
    lv_image_set_src(s_cover_view, &s_cover_image);
    lv_obj_invalidate(s_cover_view);
}

const char *app_music_cover_id(void)
{
    return s_has_cover && s_cover_id[0] != '\0' ? s_cover_id : "-";
}

void app_music_status(char *out, size_t size)
{
    snprintf(out, size, "position %d/%d s, %s, cover %s", app_music_position(), s_length_s,
             s_playing ? "playing" : "paused", app_music_cover_id());
}

void app_music_tick(void)
{
    app_music_volume_tick();
    int position = app_music_position();
    if (position != s_shown_position) {
        s_shown_position = position;
        app_music_format(&subject_music_position, position);
        lv_subject_set_int(&subject_music_progress, s_length_s > 0 ? position * 1000 / s_length_s : 0);
    }
    app_ui_set_text(s_play_label, s_playing ? APP_MUSIC_ICON_PAUSE : APP_MUSIC_ICON_PLAY);
    if (s_cover_changed) {
        s_cover_changed = false;
        app_music_show_cover();
    }
    if (s_cover_view != NULL && s_playing && !s_seeking) {
        s_rotation = (s_rotation + APP_MUSIC_ROTATE_STEP) % 3600;
        lv_image_set_rotation(s_cover_view, s_rotation);
    }
}

void app_music_message(const proto_msg_t *message)
{
    switch (message->type) {
    case PROTO_MSG_MUSIC: {
        char line[2 * PROTO_TEXT_MAX + 4];
        if (strcmp(s_title, message->music.title) != 0) {
            strcpy(s_title, message->music.title); /* both PROTO_TEXT_MAX */
            if (s_drag == APP_MUSIC_DRAG_SEEK) {
                app_music_seek_cancel(); /* the drag was aimed at the old track */
                s_drag = APP_MUSIC_DRAG_NONE;
            }
        }
        snprintf(line, sizeof(line), "%s%s%s", message->music.artist,
                 message->music.artist[0] ? " - " : "", message->music.title);
        lv_subject_copy_string(&subject_music_title, message->music.title);
        lv_subject_copy_string(&subject_music_artist, message->music.artist);
        lv_subject_copy_string(&subject_music_line, line);
        app_music_format(&subject_music_length, message->music.length_s);
        s_position_s = message->music.position_s;
        s_length_s = message->music.length_s;
        s_playing = message->music.playing;
        s_position_at_us = esp_timer_get_time();
        s_shown_position = -1;
        break;
    }
    case PROTO_MSG_VOLUME:
        app_music_volume_remote(message->volume.level, message->volume.muted);
        break;
    case PROTO_MSG_COVER_BEGIN:
        strcpy(s_cover_id_staging, message->cover_id);
        s_cover_offset = 0;
        s_cover_receiving = s_cover_staging != NULL && s_cover != NULL;
        break;
    case PROTO_MSG_COVER_DATA:
        if (s_cover_receiving) {
            s_cover_receiving = proto_link_decode(message->base64, s_cover_staging, PROTO_COVER_BYTES,
                                                  &s_cover_offset);
        }
        break;
    case PROTO_MSG_COVER_END:
        if (s_cover_receiving && s_cover_offset == PROTO_COVER_BYTES) {
            memcpy(s_cover, s_cover_staging, PROTO_COVER_BYTES);
            s_has_cover = true;
            s_cover_changed = true;
            strcpy(s_cover_id, s_cover_id_staging);
        }
        s_cover_receiving = false;
        break;
    default:
        break;
    }
}
