#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"

/* Called from the SPI ISR when a colour transfer finished; return true to yield. */
typedef bool (*drv_st7796_done_t)(void);

/* Bring up bus and panel in landscape. The panel reset line must already be released. */
esp_err_t drv_st7796_init(drv_st7796_done_t done, int max_transfer_bytes);
/* Start a transfer of big-endian RGB565 pixels from DMA-capable memory; x2/y2 are exclusive. */
esp_err_t drv_st7796_draw(int x1, int y1, int x2, int y2, const void *pixels);
/* Panel output on or off. */
esp_err_t drv_st7796_set_on(bool on);
