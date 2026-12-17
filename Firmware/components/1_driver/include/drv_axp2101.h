#pragma once
#include <stdbool.h>
#include "esp_err.h"

/* Attach the PMU. Rails are left at their power-on defaults. */
esp_err_t drv_axp2101_init(void);
/* Whether USB power is present. */
esp_err_t drv_axp2101_vbus_present(bool *present);
