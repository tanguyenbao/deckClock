/* Wi-Fi mode, Bluetooth mode, provisioning, and everything sent to the host. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "lvgl.h"

/* Start the radios according to the stored mode. */
void app_network_start(void);
/* Handle the BLE pairing and Wi-Fi QR screens. */
void app_network_bind(lv_obj_t *screen);
/* Apply mode changes. */
void app_network_tick(void);
/* Media key: HID in Bluetooth mode, else "key <name>" to the app. */
void app_network_media_key(const char *link_name, uint16_t usage);
/* Hold or release (0) a wind key; Bluetooth mode only. */
void app_network_media_hold(uint16_t usage);
/* Ask the app to seek; Wi-Fi mode only. */
void app_network_seek(int seconds);
/* "screen <name> [argument]"; the report may hold the TAB before the argument. */
void app_network_send_screen(const char *report);
/* The volume set by dragging; Wi-Fi mode only. */
void app_network_volume(int level);
/* Volume up or down key tap; Bluetooth mode only. */
void app_network_volume_tap(bool up);
/* "verb[<TAB>argument]" to the PC: the BLE terminal in Bluetooth mode, else the
 * TCP client once it has logged in. */
void app_network_send(const char *verb, const char *argument);
/* True while in Bluetooth mode. */
bool app_network_bluetooth_mode(void);
/* Ask the app to start a program. */
void app_network_launch(const char *name);
/* True while the board is in provisioning boot. */
bool app_network_provisioning(void);
/* Advertised BLE name, DeckClock-XXXX. */
const char *app_network_name(void);
