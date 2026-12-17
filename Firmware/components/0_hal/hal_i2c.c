#include <string.h>
#include "hal_i2c.h"

#define HAL_I2C_TIMEOUT_MS 100

static i2c_master_bus_handle_t s_bus;

esp_err_t hal_i2c_init(int port, int sda_pin, int scl_pin)
{
    const i2c_master_bus_config_t config = {
        .i2c_port = port,
        .sda_io_num = sda_pin,
        .scl_io_num = scl_pin,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = 1,
    };
    return i2c_new_master_bus(&config, &s_bus);
}

esp_err_t hal_i2c_add_device(uint8_t address, uint32_t speed_hz, i2c_master_dev_handle_t *device)
{
    const i2c_device_config_t config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = address,
        .scl_speed_hz = speed_hz,
    };
    return i2c_master_bus_add_device(s_bus, &config, device);
}

esp_err_t hal_i2c_write_register(i2c_master_dev_handle_t device, uint8_t reg, const uint8_t *data, size_t length)
{
    uint8_t frame[17];
    if (length > sizeof(frame) - 1) {
        return ESP_ERR_INVALID_SIZE;
    }
    frame[0] = reg;
    memcpy(&frame[1], data, length);
    return i2c_master_transmit(device, frame, length + 1, HAL_I2C_TIMEOUT_MS);
}

esp_err_t hal_i2c_read_register(i2c_master_dev_handle_t device, uint8_t reg, uint8_t *data, size_t length)
{
    return i2c_master_transmit_receive(device, &reg, 1, data, length, HAL_I2C_TIMEOUT_MS);
}

esp_err_t hal_i2c_probe(uint8_t address)
{
    return i2c_master_probe(s_bus, address, HAL_I2C_TIMEOUT_MS);
}

i2c_master_bus_handle_t hal_i2c_bus(void)
{
    return s_bus;
}
