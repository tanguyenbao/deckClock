#include "drv_es8311.h"
#include "esp_attr.h"
#include "esp_check.h"
#include "esp_heap_caps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/queue.h"
#include "svc_audio.h"

#define SVC_AUDIO_BLOCK 320 /* 20 ms at 16 kHz */
#define SVC_AUDIO_AMPLITUDE 9000
#define SVC_AUDIO_ALARM_LOOPS 60

typedef struct {
    int hz;
    int ms;
} svc_audio_tone_t;

static const char *TAG = "svc_audio";
static QueueHandle_t s_tones;
static volatile bool s_alarm;

static void svc_audio_play(int hz, int ms)
{
    static EXT_RAM_BSS_ATTR int16_t block[SVC_AUDIO_BLOCK]; /* the I2S driver copies it into its own DMA memory */
    int phase = 0;
    for (int played = 0; played < ms; played += 20) {
        for (int i = 0; i < SVC_AUDIO_BLOCK; i++) {
            block[i] = hz > 0 && phase < DRV_ES8311_SAMPLE_RATE / 2 ? SVC_AUDIO_AMPLITUDE
                       : hz > 0 ? -SVC_AUDIO_AMPLITUDE : 0;
            phase = (phase + hz) % DRV_ES8311_SAMPLE_RATE;
        }
        if (drv_es8311_write(block, SVC_AUDIO_BLOCK) != ESP_OK) {
            return;
        }
    }
}

static void svc_audio_task(void *argument)
{
    int loops = 0;
    for (;;) {
        svc_audio_tone_t tone;
        if (xQueueReceive(s_tones, &tone, s_alarm ? 0 : pdMS_TO_TICKS(100)) == pdTRUE) {
            svc_audio_play(tone.hz, tone.ms);
            svc_audio_play(0, 40);
        } else if (s_alarm) {
            for (int i = 0; i < 3 && s_alarm; i++) {
                svc_audio_play(1760, 120);
                svc_audio_play(0, 80);
            }
            svc_audio_play(0, 400);
            if (++loops >= SVC_AUDIO_ALARM_LOOPS) {
                s_alarm = false;
            }
        } else {
            loops = 0;
        }
    }
}

esp_err_t svc_audio_start(void)
{
    ESP_RETURN_ON_ERROR(drv_es8311_init(), TAG, "codec");
    s_tones = xQueueCreateWithCaps(4, sizeof(svc_audio_tone_t), MALLOC_CAP_SPIRAM);
    ESP_RETURN_ON_FALSE(s_tones != NULL, ESP_ERR_NO_MEM, TAG, "queue");
    BaseType_t created = xTaskCreateWithCaps(svc_audio_task, "audio", 4 * 1024, NULL, 6, NULL, MALLOC_CAP_SPIRAM);
    return created == pdPASS ? ESP_OK : ESP_ERR_NO_MEM;
}

void svc_audio_beep(int hz, int ms)
{
    const svc_audio_tone_t tone = {.hz = hz, .ms = ms > 3000 ? 3000 : ms};
    if (s_tones != NULL) {
        xQueueSend(s_tones, &tone, 0);
    }
}

void svc_audio_alarm(bool on)
{
    s_alarm = on && s_tones != NULL;
}

bool svc_audio_alarm_active(void)
{
    return s_alarm;
}
