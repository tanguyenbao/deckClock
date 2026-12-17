/* Speaker beeps and the alarm tone. */
#pragma once
#include <stdbool.h>
#include "esp_err.h"

/* Codec and audio task (stack in PSRAM). */
esp_err_t svc_audio_start(void);
/* Play a tone; ms is clamped to 3000. */
void svc_audio_beep(int hz, int ms);
/* Repeat the alarm pattern until switched off (at most 60 s). */
void svc_audio_alarm(bool on);
/* True while the alarm sounds. */
bool svc_audio_alarm_active(void);
