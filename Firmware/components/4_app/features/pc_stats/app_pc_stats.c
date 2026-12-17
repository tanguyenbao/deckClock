#include <stdio.h>
#include "app_pc_stats.h"
#include "app_ui.h"
#include "esp_attr.h"
#include "esp_timer.h"

#define APP_PC_STALE_US (10 * 1000 * 1000)
#define APP_PC_DEGREE "\xC2\xB0" "C"

static EXT_RAM_BSS_ATTR proto_msg_t s_pc;
static EXT_RAM_BSS_ATTR proto_msg_t s_gpu;
static int64_t s_pc_at;
static int64_t s_gpu_at;
static bool s_dirty;
static bool s_pc_shown;
static bool s_gpu_shown;
static lv_obj_t *s_screen;
static lv_obj_t *s_gpu_name;

void app_pc_stats_bind(lv_obj_t *screen)
{
    app_screen_t current = app_ui_screen();
    s_screen = current == APP_SCREEN_PC || current == APP_SCREEN_GPU ? screen : NULL;
    /* Found here, while it still holds its placeholder. */
    s_gpu_name = current == APP_SCREEN_GPU ? app_ui_find_label(screen, "NVIDIA GeForce RTX 4070") : NULL;
    s_dirty = true;
}

/* The value label follows the title label; the bar or note follows the value. */
static void app_pc_stats_tile(const char *title, const char *value, int percent, const char *note)
{
    lv_obj_t *heading = app_ui_find_label(s_screen, title);
    if (heading == NULL) {
        return;
    }
    app_ui_set_text(app_ui_sibling(heading, 1), value);
    lv_obj_t *next = app_ui_sibling(heading, 2);
    if (next != NULL && lv_obj_check_type(next, &lv_bar_class)) {
        lv_bar_set_value(next, percent, LV_ANIM_OFF);
    } else if (note != NULL) {
        app_ui_set_text(app_ui_sibling(heading, 3), note); /* dot, then word */
    }
}

static void app_pc_stats_value(char *out, size_t size, bool live, int value, const char *unit)
{
    if (live && value >= 0) {
        snprintf(out, size, "%d%s", value, unit);
    } else {
        snprintf(out, size, "--");
    }
}

static const char *app_pc_stats_word(bool live, int temperature)
{
    return !live || temperature < 0 ? "No data" : temperature < 70 ? "Normal" : temperature < 85 ? "Warm" : "Hot";
}

/* A bar shows 0 for a value the PC cannot read. */
static int app_pc_stats_bar(bool live, int value)
{
    return live && value > 0 ? value : 0;
}

static void app_pc_stats_draw_pc(bool live)
{
    char text[24];
    app_pc_stats_value(text, sizeof(text), live, s_pc.pc.cpu_load, "%");
    app_pc_stats_tile("CPU LOAD", text, app_pc_stats_bar(live, s_pc.pc.cpu_load), NULL);
    app_pc_stats_value(text, sizeof(text), live, s_pc.pc.cpu_temp, APP_PC_DEGREE);
    app_pc_stats_tile("CPU TEMP", text, 0, app_pc_stats_word(live, s_pc.pc.cpu_temp));
    app_pc_stats_value(text, sizeof(text), live, s_pc.pc.gpu_temp, APP_PC_DEGREE);
    app_pc_stats_tile("GPU TEMP", text, 0, app_pc_stats_word(live, s_pc.pc.gpu_temp));
    app_pc_stats_value(text, sizeof(text), live, s_pc.pc.gpu_load, "%");
    app_pc_stats_tile("GPU LOAD", text, app_pc_stats_bar(live, s_pc.pc.gpu_load), NULL);
    app_pc_stats_value(text, sizeof(text), live, s_pc.pc.ram_load, "%");
    app_pc_stats_tile("RAM", text, app_pc_stats_bar(live, s_pc.pc.ram_load), NULL);
    app_pc_stats_value(text, sizeof(text), live, s_pc.pc.disk_load, "%");
    app_pc_stats_tile("STORAGE", text, app_pc_stats_bar(live, s_pc.pc.disk_load), NULL);
}

static void app_pc_stats_draw_gpu(bool gpu_live)
{
    char text[32];
    app_ui_set_text(s_gpu_name, gpu_live ? s_gpu.gpu.name : "No data");

    app_pc_stats_value(text, sizeof(text), gpu_live, s_gpu.gpu.temp, APP_PC_DEGREE);
    app_pc_stats_tile("TEMPERATURE", text, 0, NULL);
    app_pc_stats_value(text, sizeof(text), gpu_live, s_gpu.gpu.load, "%");
    app_pc_stats_tile("LOAD", text, app_pc_stats_bar(gpu_live, s_gpu.gpu.load), NULL);
    int percent = 0;
    if (gpu_live && s_gpu.gpu.vram_total_mb > 0 && s_gpu.gpu.vram_used_mb >= 0) {
        percent = s_gpu.gpu.vram_used_mb * 100 / s_gpu.gpu.vram_total_mb;
        snprintf(text, sizeof(text), "%.1f / %.0f GB", s_gpu.gpu.vram_used_mb / 1024.0,
                 s_gpu.gpu.vram_total_mb / 1024.0);
    } else {
        snprintf(text, sizeof(text), "--");
    }
    app_pc_stats_tile("VRAM", text, percent, NULL);
    app_pc_stats_value(text, sizeof(text), gpu_live, s_gpu.gpu.core_mhz, " MHz");
    app_pc_stats_tile("CORE CLOCK", text, 0, NULL);
    app_pc_stats_value(text, sizeof(text), gpu_live, s_gpu.gpu.fan_percent, "%");
    app_pc_stats_tile("FAN", text, 0, NULL);
    app_pc_stats_value(text, sizeof(text), gpu_live, s_gpu.gpu.power_w, " W");
    app_pc_stats_tile("POWER", text, 0, NULL);
}

void app_pc_stats_tick(void)
{
    int64_t now = esp_timer_get_time();
    bool pc_live = s_pc_at != 0 && now - s_pc_at < APP_PC_STALE_US;
    bool gpu_live = s_gpu_at != 0 && now - s_gpu_at < APP_PC_STALE_US;
    if (s_screen == NULL || (!s_dirty && pc_live == s_pc_shown && gpu_live == s_gpu_shown)) {
        return;
    }
    s_dirty = false;
    s_pc_shown = pc_live;
    s_gpu_shown = gpu_live;
    if (app_ui_screen() == APP_SCREEN_PC) {
        app_pc_stats_draw_pc(pc_live);
    } else {
        app_pc_stats_draw_gpu(gpu_live);
    }
}

void app_pc_stats_message(const proto_msg_t *message)
{
    if (message->type == PROTO_MSG_PC) {
        s_pc = *message;
        s_pc_at = esp_timer_get_time();
    } else {
        s_gpu = *message;
        s_gpu_at = esp_timer_get_time();
    }
    s_dirty = true;
}
