/* TCP server for the PC app (one client) carrying proto_link lines. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"

#define SVC_LINK_PORT 3333

/* Gets every received line, on the link task; the line may be modified. */
typedef void (*svc_link_line_t)(char *line);

/* Called on the link task for a new client, and again after it has gone. */
typedef void (*svc_link_event_t)(void);

/* Start listening (stack and buffers in PSRAM). */
esp_err_t svc_link_start(svc_link_line_t on_line, svc_link_event_t on_connect, svc_link_event_t on_close);
/* Send bytes to the client; dropped if there is none. */
void svc_link_send(const char *data, size_t length);
/* True while a client is connected. */
bool svc_link_connected(void);
/* Close the client (before the radio goes off). */
void svc_link_drop(void);
