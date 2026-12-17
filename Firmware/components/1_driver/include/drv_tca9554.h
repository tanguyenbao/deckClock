#pragma once
#include <stdbool.h>
#include "esp_err.h"

/* Attach the IO expander. */
esp_err_t drv_tca9554_init(void);
/* Make a pin an output and set its level. */
esp_err_t drv_tca9554_set_output(int pin, bool high);
