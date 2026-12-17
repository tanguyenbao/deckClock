#include <stdio.h>
#include <string.h>
#include <strings.h>
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "mbedtls/sha256.h"
#include "svc_ota.h"

static const char *TAG = "svc_ota";
static const esp_partition_t *s_partition;
static esp_ota_handle_t s_handle;
static mbedtls_sha256_context s_hash;
static char s_expected[65];
static size_t s_size;
static size_t s_written;
static bool s_running;

size_t svc_ota_capacity(void)
{
    const esp_partition_t *next = esp_ota_get_next_update_partition(NULL);
    return next == NULL ? 0 : next->size;
}

esp_err_t svc_ota_begin(size_t size, const char *sha256_hex)
{
    svc_ota_abort();
    s_partition = esp_ota_get_next_update_partition(NULL);
    if (s_partition == NULL || size == 0 || size > s_partition->size || strlen(sha256_hex) != 64) {
        return ESP_ERR_INVALID_ARG;
    }
    /* Erase while writing, so the start does not stall for seconds. */
    esp_err_t result = esp_ota_begin(s_partition, OTA_WITH_SEQUENTIAL_WRITES, &s_handle);
    if (result != ESP_OK) {
        return result;
    }
    mbedtls_sha256_init(&s_hash);
    mbedtls_sha256_starts(&s_hash, 0);
    memcpy(s_expected, sha256_hex, sizeof(s_expected));
    s_size = size;
    s_written = 0;
    s_running = true;
    return ESP_OK;
}

esp_err_t svc_ota_write(const uint8_t *data, size_t length)
{
    if (!s_running || s_written + length > s_size) {
        return ESP_ERR_INVALID_SIZE;
    }
    esp_err_t result = esp_ota_write(s_handle, data, length);
    if (result == ESP_OK) {
        mbedtls_sha256_update(&s_hash, data, length);
        s_written += length;
    }
    return result;
}

size_t svc_ota_written(void)
{
    return s_written;
}

esp_err_t svc_ota_finish(void)
{
    if (!s_running || s_written != s_size) {
        svc_ota_abort();
        return ESP_ERR_INVALID_SIZE;
    }
    unsigned char digest[32];
    char hex[65];
    mbedtls_sha256_finish(&s_hash, digest);
    for (int i = 0; i < 32; i++) {
        snprintf(hex + i * 2, 3, "%02x", digest[i]);
    }
    if (strcasecmp(hex, s_expected) != 0) {
        svc_ota_abort();
        return ESP_ERR_INVALID_CRC;
    }
    mbedtls_sha256_free(&s_hash);
    s_running = false;
    esp_err_t result = esp_ota_end(s_handle); /* validates the image */
    if (result == ESP_OK) {
        result = esp_ota_set_boot_partition(s_partition);
    }
    ESP_LOGI(TAG, "update %s", esp_err_to_name(result));
    return result;
}

void svc_ota_abort(void)
{
    if (s_running) {
        s_running = false;
        mbedtls_sha256_free(&s_hash);
        esp_ota_abort(s_handle);
    }
}

void svc_ota_mark_healthy(void)
{
    esp_ota_img_states_t state;
    if (esp_ota_get_state_partition(esp_ota_get_running_partition(), &state) == ESP_OK &&
        state == ESP_OTA_IMG_PENDING_VERIFY) {
        ESP_LOGI(TAG, "new firmware kept: %s", esp_err_to_name(esp_ota_mark_app_valid_cancel_rollback()));
    }
}
