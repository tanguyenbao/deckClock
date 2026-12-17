#include <string.h>
#include "UI.h" /* lv_image_cache_drop() */
#include "app_launch.h"
#include "app_network.h"
#include "app_ui.h"
#include "esp_attr.h"
#include "esp_heap_caps.h"

/* Placeholder titles of the XML tiles; the Alarm tile is wired there. */
static const char *const s_names[PROTO_TILES] = {"Browser", "Terminal", "Files", "VS Code",
                                                 "Spotify", "Discord",  "Steam"};

static EXT_RAM_BSS_ATTR char s_title[PROTO_TILES][PROTO_TEXT_MAX];
static char s_id[PROTO_TILES][PROTO_ID_MAX];
static uint8_t *s_pixels[PROTO_TILES];
static uint8_t *s_staging;
static size_t s_offset;
static int s_receiving = -1; /* slot of the icon arriving */
static bool s_has_icon[PROTO_TILES];
static lv_image_dsc_t s_icon[PROTO_TILES];

static lv_obj_t *s_screen;
static lv_obj_t *s_tile[PROTO_TILES];
static lv_obj_t *s_view[PROTO_TILES]; /* image added to a tile */
static bool s_dirty;

void app_launch_init(void)
{
    s_staging = heap_caps_malloc(PROTO_ICON_BYTES, MALLOC_CAP_SPIRAM);
    for (int i = 0; i < PROTO_TILES; i++) {
        s_pixels[i] = heap_caps_malloc(PROTO_ICON_BYTES, MALLOC_CAP_SPIRAM);
        s_icon[i] = (lv_image_dsc_t) {
            .header = {.magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_RGB565A8,
                       .w = PROTO_ICON_SIDE, .h = PROTO_ICON_SIDE, .stride = PROTO_ICON_SIDE * 2},
            .data_size = PROTO_ICON_BYTES,
            .data = s_pixels[i],
        };
    }
}

static void app_launch_on_tile(lv_event_t *event)
{
    int slot = (int)(intptr_t)lv_event_get_user_data(event);
    app_network_launch(s_id[slot][0] != '\0' ? s_id[slot] : s_names[slot]);
}

/* Children of dc_launch_tile: background, icon glyph, title. */
static void app_launch_show(int slot)
{
    lv_obj_t *tile = s_tile[slot];
    if (tile == NULL) {
        return;
    }
    lv_obj_t *glyph = lv_obj_get_child(tile, 1);
    app_ui_set_text(lv_obj_get_child(tile, 2), s_title[slot][0] != '\0' ? s_title[slot] : s_names[slot]);
    if (s_has_icon[slot] && s_view[slot] == NULL) {
        s_view[slot] = lv_image_create(tile);
        lv_obj_align(s_view[slot], LV_ALIGN_TOP_MID, 0, 18);
    }
    if (s_view[slot] != NULL) {
        lv_obj_set_flag(s_view[slot], LV_OBJ_FLAG_HIDDEN, !s_has_icon[slot]);
    }
    lv_obj_set_flag(glyph, LV_OBJ_FLAG_HIDDEN, s_has_icon[slot]);
    if (s_has_icon[slot]) {
        lv_image_cache_drop(&s_icon[slot]);
        lv_image_set_src(s_view[slot], &s_icon[slot]);
        lv_obj_invalidate(s_view[slot]);
    }
}

void app_launch_bind(lv_obj_t *screen)
{
    s_screen = NULL;
    memset(s_tile, 0, sizeof(s_tile));
    memset(s_view, 0, sizeof(s_view));
    if (app_ui_screen() != APP_SCREEN_LAUNCH) {
        return;
    }
    s_screen = screen;
    for (int i = 0; i < PROTO_TILES; i++) {
        lv_obj_t *title = app_ui_find_label(screen, s_names[i]);
        if (title != NULL) {
            s_tile[i] = lv_obj_get_parent(title);
            lv_obj_add_event_cb(s_tile[i], app_launch_on_tile, LV_EVENT_SHORT_CLICKED, (void *)(intptr_t)i);
        }
    }
    s_dirty = true;
}

void app_launch_tick(void)
{
    if (!s_dirty || s_screen == NULL || s_screen != lv_screen_active()) {
        return;
    }
    s_dirty = false;
    for (int i = 0; i < PROTO_TILES; i++) {
        app_launch_show(i);
    }
}

void app_launch_message(const proto_msg_t *message)
{
    switch (message->type) {
    case PROTO_MSG_TILE: {
        int slot = message->tile.slot;
        strcpy(s_title[slot], message->tile.title); /* both PROTO_TEXT_MAX */
        strcpy(s_id[slot], message->tile.id);
        s_has_icon[slot] = false; /* its icon follows, if it has one */
        s_dirty = true;
        break;
    }
    case PROTO_MSG_ICON_BEGIN:
        s_receiving = s_staging != NULL && s_pixels[message->tile.slot] != NULL ? message->tile.slot : -1;
        s_offset = 0;
        break;
    case PROTO_MSG_ICON_DATA:
        if (s_receiving >= 0 && !proto_link_decode(message->base64, s_staging, PROTO_ICON_BYTES, &s_offset)) {
            s_receiving = -1;
        }
        break;
    case PROTO_MSG_ICON_END:
        if (s_receiving >= 0 && s_offset == PROTO_ICON_BYTES) {
            memcpy(s_pixels[s_receiving], s_staging, PROTO_ICON_BYTES);
            s_has_icon[s_receiving] = true;
            s_dirty = true;
        }
        s_receiving = -1;
        break;
    default:
        break;
    }
}

void app_launch_status(int *named, int *icons)
{
    *named = 0;
    *icons = 0;
    for (int i = 0; i < PROTO_TILES; i++) {
        *named += s_title[i][0] != '\0';
        *icons += s_has_icon[i];
    }
}
