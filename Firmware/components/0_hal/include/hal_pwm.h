#pragma once
#include "esp_err.h"

/* 5 kHz PWM on one pin, starting at 0 %. */
esp_err_t hal_pwm_init(int pin);
/* Duty 0..100 %. */
esp_err_t hal_pwm_set_percent(int percent);
