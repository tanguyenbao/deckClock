#include "board_config.h"
#include "drv_es8311.h"
#include "esp_codec_dev.h"
#include "esp_codec_dev_defaults.h"
#include "hal_i2c.h"
#include "hal_i2s.h"

static esp_codec_dev_handle_t s_codec;

esp_err_t drv_es8311_init(void)
{
    i2s_chan_handle_t tx;
    esp_err_t result = hal_i2s_init_tx(BOARD_I2S_MCLK, BOARD_I2S_BCLK, BOARD_I2S_LRCK, BOARD_I2S_DOUT,
                                       DRV_ES8311_SAMPLE_RATE, &tx);
    if (result != ESP_OK) {
        return result;
    }
    audio_codec_i2s_cfg_t data_config = {.port = I2S_NUM_0, .tx_handle = tx};
    audio_codec_i2c_cfg_t control_config = {
        .port = BOARD_I2C_PORT,
        .addr = ES8311_CODEC_DEFAULT_ADDR,
        .bus_handle = hal_i2c_bus(),
    };
    const audio_codec_data_if_t *data_if = audio_codec_new_i2s_data(&data_config);
    const audio_codec_ctrl_if_t *control_if = audio_codec_new_i2c_ctrl(&control_config);
    es8311_codec_cfg_t codec_config = {
        .codec_mode = ESP_CODEC_DEV_WORK_MODE_DAC,
        .ctrl_if = control_if,
        .gpio_if = audio_codec_new_gpio(),
        .pa_pin = -1,
        .use_mclk = true,
        .hw_gain = {.pa_voltage = 5.0, .codec_dac_voltage = 3.3},
    };
    esp_codec_dev_cfg_t device_config = {
        .dev_type = ESP_CODEC_DEV_TYPE_OUT,
        .codec_if = es8311_codec_new(&codec_config),
        .data_if = data_if,
    };
    s_codec = esp_codec_dev_new(&device_config);
    if (s_codec == NULL) {
        return ESP_FAIL;
    }
    esp_codec_dev_sample_info_t format = {
        .bits_per_sample = 16,
        .channel = 1,
        .sample_rate = DRV_ES8311_SAMPLE_RATE,
    };
    if (esp_codec_dev_open(s_codec, &format) != ESP_CODEC_DEV_OK) {
        s_codec = NULL;
        return ESP_FAIL;
    }
    esp_codec_dev_set_out_vol(s_codec, 70);
    return ESP_OK;
}

esp_err_t drv_es8311_write(const int16_t *samples, size_t count)
{
    if (s_codec == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    return esp_codec_dev_write(s_codec, (void *)samples, count * sizeof(int16_t)) == ESP_CODEC_DEV_OK
               ? ESP_OK : ESP_FAIL;
}
