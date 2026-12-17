/* BLE peripheral: HID consumer control (media keys for phone or PC) and a
 * Nordic-UART-style terminal for the PC app. Bonded, encrypted link only. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

/* HID consumer usages. */
#define SVC_BLE_KEY_NEXT       0x00B5
#define SVC_BLE_KEY_PREVIOUS   0x00B6
#define SVC_BLE_KEY_PLAY_PAUSE 0x00CD
#define SVC_BLE_KEY_FORWARD    0x00B3
#define SVC_BLE_KEY_REWIND     0x00B4
#define SVC_BLE_KEY_REPEAT     0x00BC
#define SVC_BLE_KEY_VOLUME_UP   0x00E9
#define SVC_BLE_KEY_VOLUME_DOWN 0x00EA

/* Received terminal bytes. */
typedef void (*svc_ble_rx_t)(const uint8_t *data, size_t length);

/* Start the stack and services; no advertising until enabled. */
esp_err_t svc_ble_init(const char *name, svc_ble_rx_t rx);
/* Advertise and accept a host, or disconnect and stay silent. */
void svc_ble_set_enabled(bool enabled);
/* True with an encrypted connection. */
bool svc_ble_connected(void);
/* Hold a media key down (usage) or release all (0). */
void svc_ble_key_hold(uint16_t usage);
/* Press and release a media key. */
void svc_ble_key_tap(uint16_t usage);
/* Send text to the terminal, split to the MTU. */
void svc_ble_send(const char *text, size_t length);
