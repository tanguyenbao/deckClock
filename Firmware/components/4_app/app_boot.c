#include "UI.h"
#include "app_alarm.h"
#include "app_boot.h"
#include "app_cli.h"
#include "app_launch.h"
#include "app_music.h"
#include "app_network.h"
#include "app_pc_link.h"
#include "app_power.h"
#include "app_ui.h"
#include "esp_log.h"
#include "lvgl.h"
#include "svc_audio.h"
#include "svc_console.h"
#include "svc_display.h"
#include "svc_link.h"
#include "svc_ota.h"
#include "svc_power.h"
#include "svc_settings.h"
#include "svc_time.h"

static const char *TAG = "app_boot";

void app_boot(void)
{
    ESP_ERROR_CHECK(svc_settings_init());
    ESP_ERROR_CHECK(svc_display_init()); /* also creates the I2C bus */

    /* A missing part must not stop the clock. */
    if (svc_time_init() != ESP_OK) {
        ESP_LOGE(TAG, "RTC not available");
    }
    if (svc_power_init() != ESP_OK) {
        ESP_LOGE(TAG, "PMU not available");
    }
    if (svc_audio_start() != ESP_OK) {
        ESP_LOGE(TAG, "audio not available");
    }

    UI_init(NULL);
    app_music_init();
    app_launch_init();
    app_alarm_init();
    app_power_init();
    app_pc_link_init();
    app_network_start();

    ESP_ERROR_CHECK(svc_link_start(app_pc_link_receive, app_pc_link_connected, app_pc_link_closed));
    ESP_ERROR_CHECK(svc_console_start(app_cli_line));

    app_ui_start();
    if (app_network_provisioning()) {
        lv_screen_load(dc_wifi_qr_create());
    }
    ESP_ERROR_CHECK(svc_display_start());
    svc_ota_mark_healthy(); /* everything started: keep this image */
    ESP_LOGI(TAG, "ready");
}
