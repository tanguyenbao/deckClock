#include "board_config.h"
#include "drv_tca9554.h"
#include "hal_i2c.h"

#define TCA9554_REG_OUTPUT 0x01
#define TCA9554_REG_CONFIG 0x03

static i2c_master_dev_handle_t s_device;

esp_err_t drv_tca9554_init(void)
{
    return hal_i2c_add_device(BOARD_ADDR_TCA9554, BOARD_I2C_HZ, &s_device);
}

esp_err_t drv_tca9554_set_output(int pin, bool high)
{
    uint8_t output;
    uint8_t direction;
    esp_err_t result = hal_i2c_read_register(s_device, TCA9554_REG_OUTPUT, &output, 1);
    if (result != ESP_OK) {
        return result;
    }
    output = high ? (output | (1 << pin)) : (output & ~(1 << pin));
    result = hal_i2c_write_register(s_device, TCA9554_REG_OUTPUT, &output, 1);
    if (result == ESP_OK) {
        result = hal_i2c_read_register(s_device, TCA9554_REG_CONFIG, &direction, 1);
    }
    if (result != ESP_OK) {
        return result;
    }
    direction &= ~(1 << pin);
    return hal_i2c_write_register(s_device, TCA9554_REG_CONFIG, &direction, 1);
}
