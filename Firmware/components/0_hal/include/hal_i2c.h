#pragma once
#include <stddef.h>
#include <stdint.h>
#include "driver/i2c_master.h"
#include "esp_err.h"

/* Create the shared I2C bus. */
esp_err_t hal_i2c_init(int port, int sda_pin, int scl_pin);
/* Attach a device at a 7-bit address. */
esp_err_t hal_i2c_add_device(uint8_t address, uint32_t speed_hz, i2c_master_dev_handle_t *device);
/* Write bytes to a register. */
esp_err_t hal_i2c_write_register(i2c_master_dev_handle_t device, uint8_t reg, const uint8_t *data, size_t length);
/* Read bytes from a register. */
esp_err_t hal_i2c_read_register(i2c_master_dev_handle_t device, uint8_t reg, uint8_t *data, size_t length);
/* ESP_OK if something acknowledges the address. */
esp_err_t hal_i2c_probe(uint8_t address);
/* Raw bus handle, for vendor components that need it. */
i2c_master_bus_handle_t hal_i2c_bus(void);
