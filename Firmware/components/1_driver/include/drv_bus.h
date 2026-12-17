#pragma once
#include <stdint.h>
#include "esp_err.h"

/* Create the shared I2C bus from the board pins. */
esp_err_t drv_bus_init(void);
/* ESP_OK if a chip answers at the 7-bit address. */
esp_err_t drv_bus_probe(uint8_t address);
