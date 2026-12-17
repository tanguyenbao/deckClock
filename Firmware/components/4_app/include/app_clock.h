#pragma once
#include "lvgl.h"

/* Find the time and date labels of a screen. */
void app_clock_bind(lv_obj_t *screen);
/* Refresh them once a second. */
void app_clock_tick(void);
