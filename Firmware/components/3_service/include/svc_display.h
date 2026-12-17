/* Screen, touch and the LVGL task. Draw buffer in PSRAM; only the two small
 * DMA stripes are in internal RAM. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

/* Reset and start the panel, touch, backlight and LVGL (the LVGL task is not running yet). */
esp_err_t svc_display_init(void);
/* Start the LVGL task (stack in PSRAM). Call after the UI is built. */
esp_err_t svc_display_start(void);
/* Take the LVGL lock before any lv_* call from another task. */
void svc_display_lock(void);
/* Release the LVGL lock. */
void svc_display_unlock(void);
/* Backlight 0..100 % while awake. */
void svc_display_set_brightness(int percent);
/* Panel and backlight off/on. A touch wakes it and is swallowed. */
void svc_display_set_sleep(bool sleep);
/* True while asleep. */
bool svc_display_sleeping(void);
/* Last raw touch seen: true if any since boot. */
bool svc_display_last_touch(int *x, int *y);
/* One line telling whether LVGL still draws: flush count and age, refresh timer, invalidation.
 * Call with the LVGL lock held. */
void svc_display_health(char *out, size_t size);
/* Fill the whole panel with one RGB565 colour for `ms`, then redraw the UI. */
void svc_display_test_fill(uint16_t color, int ms);
