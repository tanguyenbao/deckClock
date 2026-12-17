/* Text console: lines from the USB serial port, output to serial and BLE terminal. */
#pragma once
#include <stddef.h>
#include "esp_err.h"

/* Gets one command line; may modify it. */
typedef void (*svc_console_line_t)(char *line);

/* Start reading the serial port (stack in PSRAM). */
esp_err_t svc_console_start(svc_console_line_t on_line);
/* Feed bytes that arrived over the BLE terminal. */
void svc_console_feed_ble(const unsigned char *data, size_t length);
/* printf to serial and to the BLE terminal. */
void svc_console_print(const char *format, ...) __attribute__((format(printf, 1, 2)));
