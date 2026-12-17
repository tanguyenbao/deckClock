#include "drv_axp2101.h"
#include "svc_power.h"

static bool s_ready;

esp_err_t svc_power_init(void)
{
    esp_err_t result = drv_axp2101_init();
    s_ready = result == ESP_OK;
    return result;
}

bool svc_power_on_battery(void)
{
    bool usb_present = true;
    return s_ready && drv_axp2101_vbus_present(&usb_present) == ESP_OK && !usb_present;
}
