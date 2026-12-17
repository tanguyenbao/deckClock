#include "board_config.h"
#include "drv_axp2101.h"
#include "hal_i2c.h"

#define AXP2101_REG_STATUS1 0x00
#define AXP2101_VBUS_GOOD   (1 << 5)

static i2c_master_dev_handle_t s_device;

esp_err_t drv_axp2101_init(void)
{
    return hal_i2c_add_device(BOARD_ADDR_AXP2101, BOARD_I2C_HZ, &s_device);
}

esp_err_t drv_axp2101_vbus_present(bool *present)
{
    uint8_t status;
    esp_err_t result = hal_i2c_read_register(s_device, AXP2101_REG_STATUS1, &status, 1);
    if (result == ESP_OK) {
        *present = (status & AXP2101_VBUS_GOOD) != 0;
    }
    return result;
}
