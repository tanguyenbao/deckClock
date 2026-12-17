#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"
#include "esp_lcd_panel_io.h"

/* SPI bus and LCD panel IO (no CS, no MISO). done() runs in the ISR after each colour transfer. */
esp_err_t hal_lcd_bus_init(int spi_host, int mosi_pin, int sclk_pin, int dc_pin, int pixel_hz,
                           size_t max_transfer_bytes,
                           esp_lcd_panel_io_color_trans_done_cb_t done,
                           esp_lcd_panel_io_handle_t *io);
