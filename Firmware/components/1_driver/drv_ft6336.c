#include "board_config.h"
#include "drv_ft6336.h"
#include "hal_i2c.h"

#define FT6336_REG_POINT_COUNT 0x02

static i2c_master_dev_handle_t s_device;

esp_err_t drv_ft6336_init(void)
{
    return hal_i2c_add_device(BOARD_ADDR_FT6336, BOARD_I2C_HZ, &s_device);
}

bool drv_ft6336_read(int *x, int *y)
{
    uint8_t data[5];
    if (hal_i2c_read_register(s_device, FT6336_REG_POINT_COUNT, data, sizeof(data)) != ESP_OK) {
        return false;
    }
    int points = data[0] & 0x0F;
    if (points == 0 || points > 2) {
        return false;
    }
    int raw_x = ((data[1] & 0x0F) << 8) | data[2];
    int raw_y = ((data[3] & 0x0F) << 8) | data[4];
    *x = BOARD_TOUCH_RAW_Y_MAX - 1 - raw_y;
    *y = raw_x;
    return true;
}
