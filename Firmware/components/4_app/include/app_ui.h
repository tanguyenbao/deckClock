/* Screen tracking, swipe loop and widget lookup. The XML screens carry static
 * placeholders, so widgets are found by the placeholder text or name. */
#pragma once
#include "lvgl.h"

typedef enum {
    APP_SCREEN_CLOCK,
    APP_SCREEN_PC,
    APP_SCREEN_LAUNCH,
    APP_SCREEN_MUSIC,
    APP_SCREEN_GPU,
    APP_SCREEN_ALARM,
    APP_SCREEN_BLE,
    APP_SCREEN_WIFI_QR,
    APP_SCREEN_OTHER,
} app_screen_t;

/* Load the clock and start the UI timer (LVGL lock held or task not started). */
void app_ui_start(void);
/* The "screen <name> [argument]" line for what is shown now, without the verb
 * ("music<TAB>-"); false if there is nothing to report. LVGL lock held. */
bool app_ui_screen_report(char *out, size_t size);
/* Send it to the PC app again (new connection). Takes the LVGL lock itself. */
void app_ui_report_screen(void);
/* The screen currently bound. */
app_screen_t app_ui_screen(void);
/* First label under root whose text equals `text`, or NULL. */
lv_obj_t *app_ui_find_label(lv_obj_t *root, const char *text);
/* First object under root whose name starts with `prefix`, or NULL. */
lv_obj_t *app_ui_find_name(lv_obj_t *root, const char *prefix);
/* The sibling `offset` places after obj, or NULL. */
lv_obj_t *app_ui_sibling(lv_obj_t *obj, int offset);
/* Set a label only if it exists and the text differs. */
void app_ui_set_text(lv_obj_t *label, const char *text);
