#pragma once
#include "esp_err.h"

/* PWM on the backlight pin, starting dark. */
esp_err_t drv_backlight_init(void);
/* Brightness 0..100 %. */
esp_err_t drv_backlight_set(int percent);
