#include "board_config.h"
#include "drv_bus.h"
#include "hal_i2c.h"

esp_err_t drv_bus_init(void)
{
    return hal_i2c_init(BOARD_I2C_PORT, BOARD_I2C_SDA, BOARD_I2C_SCL);
}

esp_err_t drv_bus_probe(uint8_t address)
{
    return hal_i2c_probe(address);
}
