/* Wall clock: RTC at boot, SNTP when online, local time GMT+7. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <time.h>
#include "esp_err.h"

/* Set the time zone and load the system clock from the RTC. */
esp_err_t svc_time_init(void);
/* Start SNTP (call after the network stack exists); each sync is written to the RTC. */
esp_err_t svc_time_start_sync(void);
/* Local time; false while the time is unknown. */
bool svc_time_now(struct tm *local);
/* True once SNTP has synchronised since boot. */
bool svc_time_synced(void);
/* Time from the PC app: system clock, zone and RTC. */
void svc_time_set(int64_t epoch_utc, int offset_minutes);
/* Read the RTC chip (UTC). */
esp_err_t svc_time_read_rtc(struct tm *utc);
