#include <stdio.h>
#include <string.h>
#include "board_config.h"
#include "drv_backlight.h"
#include "drv_bus.h"
#include "drv_ft6336.h"
#include "drv_st7796.h"
#include "drv_tca9554.h"
#include "esp_check.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "lvgl.h"
#include "svc_display.h"

#define SVC_DISPLAY_STRIPE_LINES 10
#define SVC_DISPLAY_STRIPE_BYTES (BOARD_LCD_H_RES * SVC_DISPLAY_STRIPE_LINES * 2)
#define SVC_DISPLAY_STRIPES      2
#define SVC_DISPLAY_TASK_STACK   (16 * 1024)
#define SVC_DISPLAY_SLOW_MS      250
#define SVC_DISPLAY_SPI_WAIT_MS  1000 /* one stripe takes about 1 ms */
#define SVC_DISPLAY_STALL_MS     3000
#define SVC_DISPLAY_WATCH_MS     2000

static const char *TAG = "svc_display";
static SemaphoreHandle_t s_lock;
static SemaphoreHandle_t s_stripes_free;
static uint8_t *s_stripe[SVC_DISPLAY_STRIPES]; /* internal DMA: SPI at 80 MHz must not wait on PSRAM */
static int s_next_stripe;
static int s_brightness = 80;
static volatile bool s_sleeping;
static uint32_t s_flushes;
static int64_t s_flushed_at_us;
static bool s_swallow_touch;
static int s_touch_x = -1;
static int s_touch_y = -1;
/* Freeze diagnosis: where the display work is now, and when the LVGL task last finished a pass. */
static const char *volatile s_stage = "start";
static volatile uint32_t s_beat_ms;
static TaskHandle_t s_task;
static uint32_t s_spi_timeouts;
static uint32_t s_draw_errors;

static bool svc_display_on_transfer_done(void)
{
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR(s_stripes_free, &woken);
    return woken == pdTRUE;
}

/* Send one rectangle of big-endian pixels through the internal stripes. */
static void svc_display_push(int x1, int y1, int x2, int y2, const uint8_t *pixels)
{
    int row_bytes = (x2 - x1) * 2;
    int rows_per_stripe = SVC_DISPLAY_STRIPE_BYTES / row_bytes;
    const char *outer_stage = s_stage;
    for (int y = y1; y < y2; y += rows_per_stripe) {
        int rows = y2 - y < rows_per_stripe ? y2 - y : rows_per_stripe;
        s_stage = "waiting for SPI done";
        if (xSemaphoreTake(s_stripes_free, pdMS_TO_TICKS(SVC_DISPLAY_SPI_WAIT_MS)) != pdTRUE) {
            /* Go on: a lost "done" must not stop the screen for ever. */
            ESP_LOGE(TAG, "no SPI done in %d ms (%u times), y=%d", SVC_DISPLAY_SPI_WAIT_MS,
                     (unsigned)++s_spi_timeouts, y);
        }
        s_stage = "sending to the LCD";
        uint8_t *stripe = s_stripe[s_next_stripe];
        s_next_stripe = (s_next_stripe + 1) % SVC_DISPLAY_STRIPES;
        memcpy(stripe, pixels, rows * row_bytes);
        pixels += rows * row_bytes;
        esp_err_t result = drv_st7796_draw(x1, y, x2, y + rows, stripe);
        if (result != ESP_OK) {
            if (s_draw_errors++ % 100 == 0) { /* a dead bus fails on every stripe */
                ESP_LOGE(TAG, "LCD draw failed: %s (%u times)", esp_err_to_name(result), (unsigned)s_draw_errors);
            }
            xSemaphoreGive(s_stripes_free);
        }
    }
    s_stage = outer_stage;
}

static void svc_display_flush(lv_display_t *display, const lv_area_t *area, uint8_t *pixels)
{
    s_flushes++;
    s_flushed_at_us = esp_timer_get_time();
    lv_draw_sw_rgb565_swap(pixels, lv_area_get_size(area));
    svc_display_push(area->x1, area->y1, area->x2 + 1, area->y2 + 1, pixels);
    lv_display_flush_ready(display);
}

static void svc_display_read_touch(lv_indev_t *indev, lv_indev_data_t *data)
{
    int x, y;
    bool touched = drv_ft6336_read(&x, &y);
    data->state = LV_INDEV_STATE_RELEASED;
    if (!touched) {
        s_swallow_touch = false;
        return;
    }
    s_touch_x = x;
    s_touch_y = y;
    if (s_sleeping) {
        s_swallow_touch = true;
        lv_display_trigger_activity(NULL);
        svc_display_set_sleep(false);
    }
    if (!s_swallow_touch) {
        data->point.x = x;
        data->point.y = y;
        data->state = LV_INDEV_STATE_PRESSED;
    }
}

static uint32_t svc_display_tick(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

static void svc_display_task(void *argument)
{
    for (;;) {
        s_stage = "waiting for the screen lock";
        svc_display_lock();
        int64_t started_us = esp_timer_get_time();
        s_stage = "inside LVGL";
        uint32_t wait_ms = lv_timer_handler();
        s_stage = "idle";
        s_beat_ms = svc_display_tick();
        int busy_ms = (int)((esp_timer_get_time() - started_us) / 1000);
        svc_display_unlock();
        if (busy_ms > SVC_DISPLAY_SLOW_MS) {
            ESP_LOGW(TAG, "slow pass: %d ms", busy_ms); /* what a user sees as a freeze */
        }
        if (wait_ms > 30) {
            wait_ms = 30;
        }
        /* Always sleep at least one tick: a zero delay never lets lower tasks run or take the lock. */
        TickType_t ticks = pdMS_TO_TICKS(wait_ms < 5 ? 5 : wait_ms);
        vTaskDelay(ticks > 0 ? ticks : 1);
    }
}

/* Runs on the other core, so it still reports when the LVGL task hangs or spins. */
static void svc_display_watch_task(void *argument)
{
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(SVC_DISPLAY_WATCH_MS));
        uint32_t beat_ms = s_beat_ms; /* read before the clock: the difference stays positive */
        uint32_t stalled_ms = svc_display_tick() - beat_ms;
        if (stalled_ms > SVC_DISPLAY_STALL_MS) {
            ESP_LOGE(TAG, "LVGL stalled %u ms: %s, task %s, flush %u, SPI timeouts %u, draw errors %u",
                     (unsigned)stalled_ms, s_stage, eTaskGetState(s_task) == eBlocked ? "blocked" : "running",
                     (unsigned)s_flushes, (unsigned)s_spi_timeouts, (unsigned)s_draw_errors);
        }
    }
}

esp_err_t svc_display_init(void)
{
    ESP_RETURN_ON_ERROR(drv_bus_init(), TAG, "i2c bus");
    ESP_RETURN_ON_ERROR(drv_tca9554_init(), TAG, "expander");
    ESP_RETURN_ON_ERROR(drv_tca9554_set_output(BOARD_LCD_RESET_EXPANDER_PIN, false), TAG, "reset low");
    vTaskDelay(pdMS_TO_TICKS(100));
    ESP_RETURN_ON_ERROR(drv_tca9554_set_output(BOARD_LCD_RESET_EXPANDER_PIN, true), TAG, "reset high");
    vTaskDelay(pdMS_TO_TICKS(100));

    s_lock = xSemaphoreCreateRecursiveMutex();
    s_stripes_free = xSemaphoreCreateCounting(SVC_DISPLAY_STRIPES, SVC_DISPLAY_STRIPES);
    for (int i = 0; i < SVC_DISPLAY_STRIPES; i++) {
        s_stripe[i] = heap_caps_malloc(SVC_DISPLAY_STRIPE_BYTES, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
        ESP_RETURN_ON_FALSE(s_stripe[i] != NULL, ESP_ERR_NO_MEM, TAG, "stripe");
    }
    ESP_RETURN_ON_ERROR(drv_st7796_init(svc_display_on_transfer_done, SVC_DISPLAY_STRIPE_BYTES), TAG, "panel");
    ESP_RETURN_ON_ERROR(drv_ft6336_init(), TAG, "touch");
    ESP_RETURN_ON_ERROR(drv_backlight_init(), TAG, "backlight");

    lv_init();
    lv_tick_set_cb(svc_display_tick);
    const size_t draw_bytes = BOARD_LCD_H_RES * BOARD_LCD_V_RES * 2;
    void *draw_buffer = heap_caps_aligned_alloc(64, draw_bytes, MALLOC_CAP_SPIRAM);
    ESP_RETURN_ON_FALSE(draw_buffer != NULL, ESP_ERR_NO_MEM, TAG, "draw buffer");
    lv_display_t *display = lv_display_create(BOARD_LCD_H_RES, BOARD_LCD_V_RES);
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
    lv_display_set_buffers(display, draw_buffer, NULL, draw_bytes, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(display, svc_display_flush);

    lv_indev_t *touch = lv_indev_create();
    lv_indev_set_type(touch, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(touch, svc_display_read_touch);
    return ESP_OK;
}

esp_err_t svc_display_start(void)
{
    s_beat_ms = svc_display_tick();
    BaseType_t created = xTaskCreatePinnedToCoreWithCaps(svc_display_task, "lvgl", SVC_DISPLAY_TASK_STACK,
                                                         NULL, 5, &s_task, 1, MALLOC_CAP_SPIRAM);
    if (created != pdPASS) {
        return ESP_ERR_NO_MEM;
    }
    created = xTaskCreatePinnedToCoreWithCaps(svc_display_watch_task, "lvgl_watch", 3 * 1024, NULL, 6, NULL, 0,
                                              MALLOC_CAP_SPIRAM);
    if (created != pdPASS) {
        return ESP_ERR_NO_MEM;
    }
    vTaskDelay(pdMS_TO_TICKS(100)); /* let the first frame out before lighting up */
    drv_backlight_set(s_brightness);
    return ESP_OK;
}

void svc_display_lock(void)
{
    xSemaphoreTakeRecursive(s_lock, portMAX_DELAY);
}

void svc_display_unlock(void)
{
    xSemaphoreGiveRecursive(s_lock);
}

void svc_display_set_brightness(int percent)
{
    s_brightness = percent < 5 ? 5 : percent > 100 ? 100 : percent;
    if (!s_sleeping) {
        drv_backlight_set(s_brightness);
    }
}

void svc_display_set_sleep(bool sleep)
{
    svc_display_lock();
    if (sleep != s_sleeping) {
        s_sleeping = sleep;
        if (sleep) {
            drv_backlight_set(0);
            drv_st7796_set_on(false);
        } else {
            drv_st7796_set_on(true);
            drv_backlight_set(s_brightness);
        }
    }
    svc_display_unlock();
}

bool svc_display_sleeping(void)
{
    return s_sleeping;
}

bool svc_display_last_touch(int *x, int *y)
{
    *x = s_touch_x;
    *y = s_touch_y;
    return s_touch_x >= 0;
}

void svc_display_health(char *out, size_t size)
{
    lv_display_t *display = lv_display_get_default();
    lv_timer_t *refresh = lv_display_get_refr_timer(display);
    snprintf(out, size, "flush %u, last %d ms ago, refresh %s, invalidation %s", (unsigned)s_flushes,
             (int)((esp_timer_get_time() - s_flushed_at_us) / 1000),
             refresh == NULL ? "missing" : lv_timer_get_paused(refresh) ? "paused" : "running",
             lv_display_is_invalidation_enabled(display) ? "on" : "off");
}

void svc_display_test_fill(uint16_t color, int ms)
{
    uint16_t *line = heap_caps_malloc(BOARD_LCD_H_RES * 2, MALLOC_CAP_SPIRAM);
    if (line == NULL) {
        return;
    }
    for (int x = 0; x < BOARD_LCD_H_RES; x++) {
        line[x] = (uint16_t)((color >> 8) | (color << 8));
    }
    svc_display_lock();
    for (int y = 0; y < BOARD_LCD_V_RES; y++) {
        svc_display_push(0, y, BOARD_LCD_H_RES, y + 1, (const uint8_t *)line);
    }
    vTaskDelay(pdMS_TO_TICKS(ms));
    lv_obj_invalidate(lv_screen_active());
    svc_display_unlock();
    heap_caps_free(line);
}
