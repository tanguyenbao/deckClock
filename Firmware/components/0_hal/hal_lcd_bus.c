#include "driver/spi_master.h"
#include "hal_lcd_bus.h"

esp_err_t hal_lcd_bus_init(int spi_host, int mosi_pin, int sclk_pin, int dc_pin, int pixel_hz,
                           size_t max_transfer_bytes,
                           esp_lcd_panel_io_color_trans_done_cb_t done,
                           esp_lcd_panel_io_handle_t *io)
{
    const spi_bus_config_t bus = {
        .mosi_io_num = mosi_pin,
        .miso_io_num = -1,
        .sclk_io_num = sclk_pin,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = max_transfer_bytes,
    };
    esp_err_t result = spi_bus_initialize(spi_host, &bus, SPI_DMA_CH_AUTO);
    if (result != ESP_OK) {
        return result;
    }
    const esp_lcd_panel_io_spi_config_t config = {
        .cs_gpio_num = -1,
        .dc_gpio_num = dc_pin,
        .spi_mode = 0,
        .pclk_hz = pixel_hz,
        .trans_queue_depth = 4,
        .on_color_trans_done = done,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
    };
    return esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)spi_host, &config, io);
}
