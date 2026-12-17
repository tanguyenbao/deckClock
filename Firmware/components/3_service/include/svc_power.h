/* Power source. */
#pragma once
#include <stdbool.h>
#include "esp_err.h"

/* Attach the PMU. */
esp_err_t svc_power_init(void);
/* True when running from the battery (no USB power); false if unknown. */
bool svc_power_on_battery(void);
