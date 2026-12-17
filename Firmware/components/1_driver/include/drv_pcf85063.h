#pragma once
#include <time.h>
#include "esp_err.h"

/* Attach the RTC. */
esp_err_t drv_pcf85063_init(void);
/* Read UTC; ESP_ERR_INVALID_STATE if the oscillator stopped (time lost). */
esp_err_t drv_pcf85063_read(struct tm *utc);
/* Store UTC. */
esp_err_t drv_pcf85063_write(const struct tm *utc);
