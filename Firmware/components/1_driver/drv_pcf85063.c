#include "board_config.h"
#include "drv_pcf85063.h"
#include "hal_i2c.h"

#define PCF85063_REG_SECONDS 0x04

static i2c_master_dev_handle_t s_device;

static int drv_pcf85063_from_bcd(uint8_t value)
{
    return (value >> 4) * 10 + (value & 0x0F);
}

static uint8_t drv_pcf85063_to_bcd(int value)
{
    return (uint8_t)(((value / 10) << 4) | (value % 10));
}

esp_err_t drv_pcf85063_init(void)
{
    return hal_i2c_add_device(BOARD_ADDR_PCF85063, BOARD_I2C_HZ, &s_device);
}

esp_err_t drv_pcf85063_read(struct tm *utc)
{
    uint8_t data[7];
    esp_err_t result = hal_i2c_read_register(s_device, PCF85063_REG_SECONDS, data, sizeof(data));
    if (result != ESP_OK) {
        return result;
    }
    if (data[0] & 0x80) {
        return ESP_ERR_INVALID_STATE;
    }
    *utc = (struct tm) {
        .tm_sec = drv_pcf85063_from_bcd(data[0] & 0x7F),
        .tm_min = drv_pcf85063_from_bcd(data[1] & 0x7F),
        .tm_hour = drv_pcf85063_from_bcd(data[2] & 0x3F),
        .tm_mday = drv_pcf85063_from_bcd(data[3] & 0x3F),
        .tm_wday = data[4] & 0x07,
        .tm_mon = drv_pcf85063_from_bcd(data[5] & 0x1F) - 1,
        .tm_year = drv_pcf85063_from_bcd(data[6]) + 100,
    };
    return ESP_OK;
}

esp_err_t drv_pcf85063_write(const struct tm *utc)
{
    const uint8_t data[7] = {
        drv_pcf85063_to_bcd(utc->tm_sec),
        drv_pcf85063_to_bcd(utc->tm_min),
        drv_pcf85063_to_bcd(utc->tm_hour),
        drv_pcf85063_to_bcd(utc->tm_mday),
        (uint8_t)utc->tm_wday,
        drv_pcf85063_to_bcd(utc->tm_mon + 1),
        drv_pcf85063_to_bcd(utc->tm_year % 100),
    };
    return hal_i2c_write_register(s_device, PCF85063_REG_SECONDS, data, sizeof(data));
}
