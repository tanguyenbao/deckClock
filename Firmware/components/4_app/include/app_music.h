/* Media keys, track info, turning cover, disc seek and volume frames. */
#pragma once
#include "lvgl.h"
#include "proto_link.h"

/* Buffers in PSRAM and initial texts. */
void app_music_init(void);
/* Hook the media keys, disc and cover of a screen. */
void app_music_bind(lv_obj_t *screen);
/* Track time, play icon and cover rotation. */
void app_music_tick(void);
/* Id of the cover held, or "-"; reported with "screen music". */
const char *app_music_cover_id(void);
/* One line for the CLI: position, length, state, cover. */
void app_music_status(char *out, size_t size);
/* PC volume 0..100 as last known, -1 before the app sent one. */
int app_music_volume_level(void);
/* A music, cover or volume frame from the app (LVGL lock held). */
void app_music_message(const proto_msg_t *message);
