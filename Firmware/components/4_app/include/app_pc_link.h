/* The session with the PC app: hello, token, and where each frame goes. */
#pragma once
#include <stdbool.h>
#include "proto_link.h"

/* Buffers and alarm events. */
void app_pc_link_init(void);
/* TCP client arrived, sent a line, or left (link task). */
void app_pc_link_connected(void);
void app_pc_link_receive(char *line);
void app_pc_link_closed(void);
/* A frame typed on serial or the BLE terminal; false if the line is no frame.
 * Firmware update and login are not accepted there. */
bool app_pc_link_feed(char *line);
/* True after "auth" on the current TCP connection. */
bool app_pc_link_authorized(void);
/* The token, made on first use (32 hex characters and the terminator). */
void app_pc_link_token(char out[PROTO_ID_MAX]);
/* Send "keep_on" after a change (LVGL lock held). */
void app_pc_link_send_keep_on(void);
