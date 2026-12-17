#pragma once
#include <stdbool.h>
#include "esp_err.h"

/* Attach the touch controller (polled, INT/RST not wired). */
esp_err_t drv_ft6336_init(void);
/* True while touched; x/y are landscape screen coordinates. */
bool drv_ft6336_read(int *x, int *y);
