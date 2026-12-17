/* Wi-Fi station and ESP BLE provisioning. Credentials live in NVS. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"

/* Network stack and Wi-Fi driver; the radio stays off. */
esp_err_t svc_wifi_init(void);
/* Station on, connect and keep reconnecting. */
esp_err_t svc_wifi_start(void);
/* Radio off. */
esp_err_t svc_wifi_stop(void);
/* Store credentials and reconnect. */
esp_err_t svc_wifi_set_credentials(const char *ssid, const char *password);
/* True if a network name is stored. */
bool svc_wifi_has_credentials(void);
/* True with an IP address; writes it as text. */
bool svc_wifi_ip(char *text, size_t size);
/* Run BLE provisioning; done() is called once credentials connected. BLE must not be in use. */
esp_err_t svc_wifi_provision(const char *service_name, const char *pop, void (*done)(void));
