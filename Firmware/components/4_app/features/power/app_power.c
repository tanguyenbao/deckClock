#include "app_network.h"
#include "svc_settings.h"
#include "app_power.h"
#include "lvgl.h"
#include "svc_audio.h"
#include "svc_display.h"
#include "svc_power.h"

#define APP_POWER_SLEEP_MS 30000
#define APP_POWER_CHECK_MS 1000

static uint8_t s_keep_on;

void app_power_init(void)
{
    svc_settings_get("keep_on", &s_keep_on, sizeof(s_keep_on));
}

void app_power_set_keep_on(bool keep_on)
{
    s_keep_on = keep_on;
    svc_settings_set("keep_on", &s_keep_on, sizeof(s_keep_on));
    if (keep_on) {
        svc_display_set_sleep(false);
    }
}

bool app_power_keep_on(void)
{
    return s_keep_on;
}

void app_power_tick(void)
{
    static uint32_t last_check;
    if (lv_tick_elaps(last_check) < APP_POWER_CHECK_MS) {
        return;
    }
    last_check = lv_tick_get();
    if (s_keep_on || !svc_power_on_battery()) {
        svc_display_set_sleep(false); /* USB plugged in wakes it */
    } else if (lv_display_get_inactive_time(NULL) > APP_POWER_SLEEP_MS && !svc_audio_alarm_active() &&
               !app_network_provisioning()) {
        svc_display_set_sleep(true);
    }
}
