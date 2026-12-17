#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "drv_pcf85063.h"
#include "esp_log.h"
#include "esp_netif_sntp.h"
#include "svc_time.h"

#define SVC_TIME_ZONE "<+07>-7"
#define SVC_TIME_VALID_YEAR 2026
#define SVC_TIME_TOLERANCE_S 2
#define SVC_TIME_EARLIEST 1767225600LL /* 2026-01-01 UTC */

static const char *TAG = "svc_time";
static volatile bool s_synced;

static void svc_time_on_sync(struct timeval *now)
{
    struct tm utc;
    gmtime_r(&now->tv_sec, &utc);
    if (drv_pcf85063_write(&utc) != ESP_OK) {
        ESP_LOGE(TAG, "RTC write failed");
    }
    s_synced = true;
    ESP_LOGI(TAG, "SNTP synchronised");
}

esp_err_t svc_time_init(void)
{
    esp_err_t result = drv_pcf85063_init();
    struct tm utc;
    /* mktime() works in local time, so convert the RTC value while the zone is UTC. */
    setenv("TZ", "UTC0", 1);
    tzset();
    if (result == ESP_OK && drv_pcf85063_read(&utc) == ESP_OK) {
        const struct timeval now = {.tv_sec = mktime(&utc)};
        settimeofday(&now, NULL);
    } else {
        ESP_LOGW(TAG, "RTC has no valid time");
    }
    setenv("TZ", SVC_TIME_ZONE, 1);
    tzset();
    return result;
}

esp_err_t svc_time_start_sync(void)
{
    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    config.sync_cb = svc_time_on_sync;
    return esp_netif_sntp_init(&config);
}

bool svc_time_now(struct tm *local)
{
    time_t now = time(NULL);
    localtime_r(&now, local);
    return local->tm_year + 1900 >= SVC_TIME_VALID_YEAR;
}

bool svc_time_synced(void)
{
    return s_synced;
}

void svc_time_set(int64_t epoch_utc, int offset_minutes)
{
    if (epoch_utc < SVC_TIME_EARLIEST) {
        return;
    }
    /* A POSIX zone counts west of Greenwich, so its offset has the opposite sign. */
    char zone[32];
    int minutes = abs(offset_minutes);
    snprintf(zone, sizeof(zone), "<%c%02d%02d>%c%d:%02d", offset_minutes < 0 ? '-' : '+', minutes / 60, minutes % 60,
             offset_minutes < 0 ? '+' : '-', minutes / 60, minutes % 60);
    setenv("TZ", zone, 1);
    tzset();
    /* The PC sends whole seconds, late by the link delay: setting a clock that is already
     * right would make the seconds stall and then jump. */
    if (llabs((long long)time(NULL) - (long long)epoch_utc) < SVC_TIME_TOLERANCE_S) {
        return;
    }
    const struct timeval now = {.tv_sec = (time_t)epoch_utc};
    settimeofday(&now, NULL);
    struct tm utc;
    gmtime_r(&now.tv_sec, &utc);
    if (drv_pcf85063_write(&utc) != ESP_OK) {
        ESP_LOGE(TAG, "RTC write failed");
    }
}

esp_err_t svc_time_read_rtc(struct tm *utc)
{
    return drv_pcf85063_read(utc);
}
