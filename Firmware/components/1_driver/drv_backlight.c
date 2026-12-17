#include "board_config.h"
#include "drv_backlight.h"
#include "hal_pwm.h"

esp_err_t drv_backlight_init(void)
{
    return hal_pwm_init(BOARD_LCD_BACKLIGHT);
}

esp_err_t drv_backlight_set(int percent)
{
    return hal_pwm_set_percent(percent);
}
