/**
 * @file dc_gpu_bar_gen.h
 */

#ifndef LVGL_PRO_DC_GPU_BAR_GEN_H
#define LVGL_PRO_DC_GPU_BAR_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
    #include "lvgl_private.h"
#else
    #include "lvgl/lvgl.h"
    #include "lvgl/lvgl_private.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * dc_gpu_bar_create(lv_obj_t * parent, const char * title, const char * value, int32_t percent, int32_t title_y, int32_t value_y, lv_font_t * value_font);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_DC_GPU_BAR_GEN_H*/