/* Small persistent values in NVS (external flash). */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"

/* Initialise NVS, erasing it if its layout is unusable. */
esp_err_t svc_settings_init(void);
/* Read a blob of exactly `size` bytes; false if missing or a different size. */
bool svc_settings_get(const char *key, void *value, size_t size);
/* Store a blob and commit. */
esp_err_t svc_settings_set(const char *key, const void *value, size_t size);
