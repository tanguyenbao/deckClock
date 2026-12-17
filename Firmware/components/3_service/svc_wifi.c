#include <stdio.h>
#include <string.h>
#include "esp_check.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "mdns.h"
#include "svc_wifi.h"
#include "wifi_provisioning/manager.h"
#include "wifi_provisioning/scheme_ble.h"

#define SVC_WIFI_RETRY_US (3 * 1000 * 1000)
#define SVC_WIFI_HOSTNAME "deckclock" /* the PC app looks for deckclock.local */

static const char *TAG = "svc_wifi";
static esp_timer_handle_t s_retry;
static volatile bool s_wanted;
static volatile bool s_provisioning;
static char s_ip[16];
static void (*s_provision_done)(void);

static void svc_wifi_retry(void *argument)
{
    if (s_wanted) {
        esp_wifi_connect();
    }
}

static void svc_wifi_on_event(void *argument, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START && s_wanted && !s_provisioning) {
        esp_wifi_connect();
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        s_ip[0] = '\0';
        if (s_wanted && !s_provisioning) {
            ESP_LOGW(TAG, "disconnected, retry in 3 s");
            esp_timer_stop(s_retry);
            esp_timer_start_once(s_retry, SVC_WIFI_RETRY_US);
        }
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        const ip_event_got_ip_t *event = data;
        snprintf(s_ip, sizeof(s_ip), IPSTR, IP2STR(&event->ip_info.ip));
        ESP_LOGI(TAG, "IP %s", s_ip);
    } else if (base == WIFI_PROV_EVENT && id == WIFI_PROV_CRED_FAIL) {
        ESP_LOGE(TAG, "provisioning: wrong password or network not found");
        wifi_prov_mgr_reset_sm_state_on_failure();
    } else if (base == WIFI_PROV_EVENT && id == WIFI_PROV_CRED_SUCCESS && s_provision_done != NULL) {
        s_provision_done();
    }
}

esp_err_t svc_wifi_init(void)
{
    ESP_RETURN_ON_ERROR(esp_netif_init(), TAG, "netif");
    ESP_RETURN_ON_ERROR(esp_event_loop_create_default(), TAG, "event loop");
    esp_netif_create_default_wifi_sta();
    if (mdns_init() != ESP_OK || mdns_hostname_set(SVC_WIFI_HOSTNAME) != ESP_OK) {
        ESP_LOGW(TAG, "mDNS unavailable, use the IP address");
    }
    const wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
    ESP_RETURN_ON_ERROR(esp_wifi_init(&config), TAG, "wifi init");
    const esp_timer_create_args_t retry = {.callback = svc_wifi_retry, .name = "wifi_retry"};
    ESP_RETURN_ON_ERROR(esp_timer_create(&retry, &s_retry), TAG, "timer");
    ESP_RETURN_ON_ERROR(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, svc_wifi_on_event, NULL), TAG, "events");
    ESP_RETURN_ON_ERROR(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, svc_wifi_on_event, NULL), TAG, "events");
    return esp_event_handler_register(WIFI_PROV_EVENT, ESP_EVENT_ANY_ID, svc_wifi_on_event, NULL);
}

esp_err_t svc_wifi_start(void)
{
    s_wanted = true;
    ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_STA), TAG, "mode");
    return esp_wifi_start();
}

esp_err_t svc_wifi_stop(void)
{
    s_wanted = false;
    s_ip[0] = '\0';
    esp_timer_stop(s_retry);
    return esp_wifi_stop();
}

esp_err_t svc_wifi_set_credentials(const char *ssid, const char *password)
{
    wifi_config_t config = {0};
    if (strlen(ssid) == 0 || strlen(ssid) > sizeof(config.sta.ssid) || strlen(password) >= sizeof(config.sta.password)) {
        return ESP_ERR_INVALID_ARG;
    }
    memcpy(config.sta.ssid, ssid, strlen(ssid));
    memcpy(config.sta.password, password, strlen(password));
    ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_STA), TAG, "mode");
    ESP_RETURN_ON_ERROR(esp_wifi_set_config(WIFI_IF_STA, &config), TAG, "config");
    if (s_wanted) {
        /* The disconnect event reconnects; connect() covers the not-connected case. */
        esp_wifi_disconnect();
        esp_wifi_connect();
    }
    return ESP_OK;
}

bool svc_wifi_has_credentials(void)
{
    wifi_config_t config;
    return esp_wifi_get_config(WIFI_IF_STA, &config) == ESP_OK && config.sta.ssid[0] != '\0';
}

bool svc_wifi_ip(char *text, size_t size)
{
    snprintf(text, size, "%s", s_ip);
    return s_ip[0] != '\0';
}

esp_err_t svc_wifi_provision(const char *service_name, const char *pop, void (*done)(void))
{
    s_provisioning = true;
    s_wanted = true;
    s_provision_done = done;
    const wifi_prov_mgr_config_t config = {
        .scheme = wifi_prov_scheme_ble,
        .scheme_event_handler = WIFI_PROV_SCHEME_BLE_EVENT_HANDLER_FREE_BT,
    };
    ESP_RETURN_ON_ERROR(wifi_prov_mgr_init(config), TAG, "prov init");
    return wifi_prov_mgr_start_provisioning(WIFI_PROV_SECURITY_1, pop, service_name, NULL);
}
