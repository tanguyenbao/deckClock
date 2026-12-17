/* Waveshare ESP32-S3-Touch-LCD-3.5. Constants only.
 * Source: vendor example 02_lvgl_example. NOT checked against the schematic. */
#pragma once

#define BOARD_I2C_PORT            0
#define BOARD_I2C_SDA             8
#define BOARD_I2C_SCL             7
#define BOARD_I2C_HZ              400000

#define BOARD_ADDR_TCA9554        0x20
#define BOARD_ADDR_AXP2101        0x34
#define BOARD_ADDR_FT6336         0x38
#define BOARD_ADDR_PCF85063       0x51
#define BOARD_ADDR_ES8311         0x18
#define BOARD_ADDR_QMI8658        0x6B

#define BOARD_LCD_SPI_HOST        1        /* SPI2_HOST */
#define BOARD_LCD_MOSI            1
#define BOARD_LCD_SCLK            5
#define BOARD_LCD_DC              3
#define BOARD_LCD_BACKLIGHT       6
#define BOARD_LCD_PIXEL_HZ        (80 * 1000 * 1000)
#define BOARD_LCD_RESET_EXPANDER_PIN 1

/* Landscape 480x320. Panel is native 320x480 portrait. */
#define BOARD_LCD_H_RES           480
#define BOARD_LCD_V_RES           320
#define BOARD_LCD_SWAP_XY         1
#define BOARD_LCD_MIRROR_X        1
#define BOARD_LCD_MIRROR_Y        1
#define BOARD_TOUCH_RAW_Y_MAX     480      /* screen_x = 479 - raw_y, screen_y = raw_x */

/* Audio data direction: the vendor comments look swapped; verify with `speaker`. */
#define BOARD_I2S_MCLK            12
#define BOARD_I2S_BCLK            13
#define BOARD_I2S_LRCK            15
#define BOARD_I2S_DOUT            16       /* ESP -> codec */
#define BOARD_I2S_DIN             14       /* codec -> ESP, unused */
