#include "hal_i2s.h"

esp_err_t hal_i2s_init_tx(int mclk_pin, int bclk_pin, int lrck_pin, int dout_pin,
                          int sample_rate, i2s_chan_handle_t *tx)
{
    i2s_chan_config_t channel = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    channel.auto_clear = true;
    esp_err_t result = i2s_new_channel(&channel, tx, NULL);
    if (result != ESP_OK) {
        return result;
    }
    const i2s_std_config_t config = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(sample_rate),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
        .gpio_cfg = {
            .mclk = mclk_pin,
            .bclk = bclk_pin,
            .ws = lrck_pin,
            .dout = dout_pin,
            .din = -1,
        },
    };
    result = i2s_channel_init_std_mode(*tx, &config);
    return result == ESP_OK ? i2s_channel_enable(*tx) : result;
}
