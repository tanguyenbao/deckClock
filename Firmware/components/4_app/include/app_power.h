/* Screen sleep on battery, and "keep screen on". */
#pragma once
#include <stdbool.h>

/* Load the setting. */
void app_power_init(void);
/* On battery: screen off 30 s after the last touch, unless kept on; a touch wakes it. */
void app_power_tick(void);
/* Stored; also holds on battery. */
void app_power_set_keep_on(bool keep_on);
/* The stored setting. */
bool app_power_keep_on(void);
