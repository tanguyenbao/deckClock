/* Firmware update from the PC app: touch to accept, then receive over TCP. */
#pragma once
#include "proto_link.h"

/* An ota_* frame from the TCP link (LVGL lock held). */
void app_ota_message(const proto_msg_t *message);
/* Timeouts, progress and restart; call from the UI tick. */
void app_ota_tick(void);
/* The PC has gone: give up (LVGL lock held). */
void app_ota_link_closed(void);
