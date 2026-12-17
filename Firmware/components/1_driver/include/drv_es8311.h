#pragma once
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

#define DRV_ES8311_SAMPLE_RATE 16000

/* Codec as speaker output, 16 kHz mono. */
esp_err_t drv_es8311_init(void);
/* Blocking write of samples. */
esp_err_t drv_es8311_write(const int16_t *samples, size_t count);
