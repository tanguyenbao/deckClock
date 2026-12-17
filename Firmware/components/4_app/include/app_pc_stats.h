#pragma once
#include "lvgl.h"
#include "proto_link.h"

/* Find the tiles of PC Performance or GPU Detail. */
void app_pc_stats_bind(lv_obj_t *screen);
/* Redraw on new or expired data. */
void app_pc_stats_tick(void);
/* A pc or gpu frame from the app (LVGL lock held). */
void app_pc_stats_message(const proto_msg_t *message);
