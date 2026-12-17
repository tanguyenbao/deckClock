/* Volume by vertical drag on the Music screen; used only by app_music.c.
 * Every call needs the LVGL lock. */
#pragma once
#include <stdbool.h>
#include "lvgl.h"

/* Every screen change: forget the old readout and, on the Music screen, draw it
 * (pass NULL for any other screen). */
void app_music_volume_bind(lv_obj_t *screen);
/* A press started outside the disc. */
void app_music_volume_press(lv_point_t point);
/* The finger moved: the level follows the travel, 240 px = 0..100. */
void app_music_volume_move(lv_point_t point);
/* End of the drag (also safe when there is none). */
void app_music_volume_release(void);
/* Send pending Bluetooth key taps. */
void app_music_volume_tick(void);
/* "volume" from the PC app; ignored while the finger is changing it. */
void app_music_volume_remote(int level, bool muted);
