/**
 * @file UI.h
 */
#ifndef LVGL_PRO_UI_H
#define LVGL_PRO_UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "UI_gen.h"

/* Initialize the UI (generated part plus user code). */
void UI_init(const char * asset_path);

#ifdef __cplusplus
}
#endif

#endif /* LVGL_PRO_UI_H */
