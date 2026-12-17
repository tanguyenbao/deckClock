/* Write a firmware image to the inactive slot and switch to it. */
#pragma once
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

/* Size of one OTA slot in bytes, 0 if there is none. */
size_t svc_ota_capacity(void);
/* Start an image of `size` bytes with the expected SHA-256 (64 hex characters). */
esp_err_t svc_ota_begin(size_t size, const char *sha256_hex);
/* Append the next bytes. */
esp_err_t svc_ota_write(const uint8_t *data, size_t length);
/* Bytes written so far. */
size_t svc_ota_written(void);
/* Check size, hash and image, then boot it next time. Ends the update either way. */
esp_err_t svc_ota_finish(void);
/* Give up; safe when nothing runs. */
void svc_ota_abort(void);
/* The running image works: keep it (rollback otherwise). */
void svc_ota_mark_healthy(void);
