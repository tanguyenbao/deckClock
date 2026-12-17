#include "board_config.h"
#include "drv_st7796.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_st7796.h"
#include "hal_lcd_bus.h"

static esp_lcd_panel_handle_t s_panel;
static drv_st7796_done_t s_done;

/* Vendor init table (Waveshare esp_lcd_st7796.c). */
static const st7796_lcd_init_cmd_t s_init_commands[] = {
    {0x11, NULL, 0, 120},
    {0x3A, (uint8_t[]){0x05}, 1, 0},
    {0xF0, (uint8_t[]){0xC3}, 1, 0},
    {0xF0, (uint8_t[]){0x96}, 1, 0},
    {0xB4, (uint8_t[]){0x01}, 1, 0},
    {0xB7, (uint8_t[]){0xC6}, 1, 0},
    {0xC0, (uint8_t[]){0x80, 0x45}, 2, 0},
    {0xC1, (uint8_t[]){0x13}, 1, 0},
    {0xC2, (uint8_t[]){0xA7}, 1, 0},
    {0xC5, (uint8_t[]){0x0A}, 1, 0},
    {0xE8, (uint8_t[]){0x40, 0x8A, 0x00, 0x00, 0x29, 0x19, 0xA5, 0x33}, 8, 0},
    {0xE0, (uint8_t[]){0xD0, 0x08, 0x0F, 0x06, 0x06, 0x33, 0x30, 0x33, 0x47, 0x17, 0x13, 0x13, 0x2B, 0x31}, 14, 0},
    {0xE1, (uint8_t[]){0xD0, 0x0A, 0x11, 0x0B, 0x09, 0x07, 0x2F, 0x33, 0x47, 0x38, 0x15, 0x16, 0x2C, 0x32}, 14, 0},
    {0xF0, (uint8_t[]){0x3C}, 1, 0},
    {0xF0, (uint8_t[]){0x69}, 1, 120},
    {0x21, NULL, 0, 0},
    {0x29, NULL, 0, 0},
};

static bool drv_st7796_on_transfer_done(esp_lcd_panel_io_handle_t io, esp_lcd_panel_io_event_data_t *data, void *context)
{
    return s_done != NULL && s_done();
}

esp_err_t drv_st7796_init(drv_st7796_done_t done, int max_transfer_bytes)
{
    s_done = done;
    esp_lcd_panel_io_handle_t io;
    esp_err_t result = hal_lcd_bus_init(BOARD_LCD_SPI_HOST, BOARD_LCD_MOSI, BOARD_LCD_SCLK, BOARD_LCD_DC,
                                        BOARD_LCD_PIXEL_HZ, max_transfer_bytes,
                                        drv_st7796_on_transfer_done, &io);
    if (result != ESP_OK) {
        return result;
    }
    static const st7796_vendor_config_t vendor = {
        .init_cmds = s_init_commands,
        .init_cmds_size = sizeof(s_init_commands) / sizeof(s_init_commands[0]),
    };
    const esp_lcd_panel_dev_config_t config = {
        .reset_gpio_num = -1,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
        .bits_per_pixel = 16,
        .vendor_config = (void *)&vendor,
    };
    result = esp_lcd_new_panel_st7796(io, &config, &s_panel);
    if (result != ESP_OK) {
        return result;
    }
    esp_lcd_panel_reset(s_panel);
    result = esp_lcd_panel_init(s_panel);
    if (result != ESP_OK) {
        return result;
    }
    esp_lcd_panel_invert_color(s_panel, true);
    esp_lcd_panel_swap_xy(s_panel, BOARD_LCD_SWAP_XY);
    esp_lcd_panel_mirror(s_panel, BOARD_LCD_MIRROR_X, BOARD_LCD_MIRROR_Y);
    return esp_lcd_panel_disp_on_off(s_panel, true);
}

esp_err_t drv_st7796_draw(int x1, int y1, int x2, int y2, const void *pixels)
{
    return esp_lcd_panel_draw_bitmap(s_panel, x1, y1, x2, y2, pixels);
}

esp_err_t drv_st7796_set_on(bool on)
{
    return esp_lcd_panel_disp_on_off(s_panel, on);
}
