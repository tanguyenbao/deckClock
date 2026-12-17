#pragma once
#include "driver/i2s_std.h"
#include "esp_err.h"

/* I2S0 master, 16-bit mono Philips, transmit only. */
esp_err_t hal_i2s_init_tx(int mclk_pin, int bclk_pin, int lrck_pin, int dout_pin,
                          int sample_rate, i2s_chan_handle_t *tx);
