/* Quick Launch tiles: names and icons from the PC app, "launch <id>" on a tap. */
#pragma once
#include "lvgl.h"
#include "proto_link.h"

/* Buffers in PSRAM. */
void app_launch_init(void);
/* Hook the tiles of a screen. */
void app_launch_bind(lv_obj_t *screen);
/* Redraw after new names or icons. */
void app_launch_tick(void);
/* A tile or icon frame from the app (LVGL lock held). */
void app_launch_message(const proto_msg_t *message);
/* For the CLI: tiles named and icons held. */
void app_launch_status(int *named, int *icons);
