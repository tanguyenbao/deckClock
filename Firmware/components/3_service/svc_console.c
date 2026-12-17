#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_check.h"
#include "esp_heap_caps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/stream_buffer.h"
#include "proto_link.h"
#include "svc_ble.h"
#include "svc_console.h"

static const char *TAG = "svc_console";
static svc_console_line_t s_on_line;
static StreamBufferHandle_t s_ble_bytes; /* BLE input is run here, not on the NimBLE task */
static proto_line_t *s_serial_line;
static proto_line_t *s_ble_line;

static void svc_console_push(proto_line_t *buffer, char byte)
{
    /* Terminals may end a line with CR only. */
    char *line = proto_line_push(buffer, byte == '\r' ? '\n' : byte);
    if (line != NULL) {
        s_on_line(line);
    }
}

static void svc_console_task(void *argument)
{
    for (;;) {
        char chunk[64];
        int length = usb_serial_jtag_read_bytes(chunk, sizeof(chunk), pdMS_TO_TICKS(10));
        for (int i = 0; i < length; i++) {
            svc_console_push(s_serial_line, chunk[i]);
        }
        size_t received = xStreamBufferReceive(s_ble_bytes, chunk, sizeof(chunk), 0);
        while (received > 0) {
            for (size_t i = 0; i < received; i++) {
                svc_console_push(s_ble_line, chunk[i]);
            }
            received = xStreamBufferReceive(s_ble_bytes, chunk, sizeof(chunk), 0);
        }
    }
}

esp_err_t svc_console_start(svc_console_line_t on_line)
{
    s_on_line = on_line;
    s_ble_bytes = xStreamBufferCreateWithCaps(8 * 1024, 1, MALLOC_CAP_SPIRAM);
    s_serial_line = heap_caps_calloc(1, sizeof(proto_line_t), MALLOC_CAP_SPIRAM);
    s_ble_line = heap_caps_calloc(1, sizeof(proto_line_t), MALLOC_CAP_SPIRAM);
    ESP_RETURN_ON_FALSE(s_ble_bytes && s_serial_line && s_ble_line, ESP_ERR_NO_MEM, TAG, "buffers");
    usb_serial_jtag_driver_config_t config = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    ESP_RETURN_ON_ERROR(usb_serial_jtag_driver_install(&config), TAG, "usb serial");
    usb_serial_jtag_vfs_use_driver();
    BaseType_t created = xTaskCreateWithCaps(svc_console_task, "console", 6 * 1024, NULL, 3, NULL, MALLOC_CAP_SPIRAM);
    return created == pdPASS ? ESP_OK : ESP_ERR_NO_MEM;
}

void svc_console_feed_ble(const unsigned char *data, size_t length)
{
    if (s_ble_bytes != NULL) {
        xStreamBufferSend(s_ble_bytes, data, length, 0);
    }
}

void svc_console_print(const char *format, ...)
{
    char text[192];
    va_list arguments;
    va_start(arguments, format);
    int length = vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    if (length <= 0) {
        return;
    }
    fputs(text, stdout);
    fflush(stdout);
    svc_ble_send(text, strlen(text));
}
