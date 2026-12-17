#include "nvs.h"
#include "nvs_flash.h"
#include "svc_settings.h"

#define SVC_SETTINGS_NAMESPACE "deckclock"

esp_err_t svc_settings_init(void)
{
    esp_err_t result = nvs_flash_init();
    if (result == ESP_ERR_NVS_NO_FREE_PAGES || result == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        result = nvs_flash_erase();
        if (result == ESP_OK) {
            result = nvs_flash_init();
        }
    }
    return result;
}

bool svc_settings_get(const char *key, void *value, size_t size)
{
    nvs_handle_t handle;
    if (nvs_open(SVC_SETTINGS_NAMESPACE, NVS_READONLY, &handle) != ESP_OK) {
        return false;
    }
    size_t length = 0;
    bool found = nvs_get_blob(handle, key, NULL, &length) == ESP_OK && length == size &&
                 nvs_get_blob(handle, key, value, &length) == ESP_OK;
    nvs_close(handle);
    return found;
}

esp_err_t svc_settings_set(const char *key, const void *value, size_t size)
{
    nvs_handle_t handle;
    esp_err_t result = nvs_open(SVC_SETTINGS_NAMESPACE, NVS_READWRITE, &handle);
    if (result != ESP_OK) {
        return result;
    }
    result = nvs_set_blob(handle, key, value, size);
    if (result == ESP_OK) {
        result = nvs_commit(handle);
    }
    nvs_close(handle);
    return result;
}
