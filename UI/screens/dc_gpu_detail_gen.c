/**
 * @file dc_gpu_detail_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_gpu_detail_gen.h"
#include "../UI.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * dc_gpu_detail_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_gpu_detail_#");
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x050607), 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_text_color(lv_obj_0, lv_color_hex(0xF2F3F5), 0);
        lv_obj_set_style_text_font(lv_obj_0, dc_14, 0);

        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, dc_bg);

        lv_obj_t * dc_box_0 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_0, 12);
        lv_obj_set_y(dc_box_0, 14);
        lv_obj_set_width(dc_box_0, 36);
        lv_obj_set_height(dc_box_0, 36);
        lv_obj_set_style_radius(dc_box_0, 7, 0);
        lv_obj_set_style_bg_color(dc_box_0, lv_color_hex(0x1E2025), 0);
        lv_obj_set_style_bg_opa(dc_box_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_0, 1, 0);
        lv_obj_set_style_border_color(dc_box_0, lv_color_hex(0x5C606A), 0);
        lv_obj_t * lv_label_0 = lv_label_create(dc_box_0);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_0, "");
        lv_obj_set_style_text_font(lv_label_0, dc_icon_16, 0);

        lv_obj_add_screen_create_event(dc_box_0, LV_EVENT_CLICKED, dc_pc_performance_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_1, 56);
        lv_obj_set_y(lv_label_1, 14);
        lv_label_set_text(lv_label_1, "GPU");
        lv_obj_set_style_text_font(lv_label_1, dc_18, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xF2F3F5), 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_2, 56);
        lv_obj_set_y(lv_label_2, 37);
        lv_label_set_text(lv_label_2, "NVIDIA GeForce RTX 4070");
        lv_obj_set_style_text_font(lv_label_2, dc_11, 0);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0xA3AAB4), 0);

        lv_obj_t * dc_clock_0 = dc_clock_create(lv_obj_0);
        lv_obj_set_flag(dc_clock_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_x(dc_clock_0, 388);
        lv_obj_set_y(dc_clock_0, 21);

        lv_obj_t * dc_gpu_value_0 = dc_gpu_value_create(lv_obj_0, "TEMPERATURE", "64°C");
        lv_obj_set_flag(dc_gpu_value_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_x(dc_gpu_value_0, 12);
        lv_obj_set_y(dc_gpu_value_0, 59);

        lv_obj_t * dc_gpu_bar_0 = dc_gpu_bar_create(lv_obj_0, "LOAD", "41%", 41, 13, 12, dc_14);
        lv_obj_set_flag(dc_gpu_bar_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_x(dc_gpu_bar_0, 167);
        lv_obj_set_y(dc_gpu_bar_0, 59);

        lv_obj_t * dc_gpu_bar_1 = dc_gpu_bar_create(lv_obj_0, "VRAM", "5.2 / 12 GB", 43, 11, 11, dc_11);
        lv_obj_set_flag(dc_gpu_bar_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_x(dc_gpu_bar_1, 321);
        lv_obj_set_y(dc_gpu_bar_1, 59);

        lv_obj_t * dc_gpu_value_1 = dc_gpu_value_create(lv_obj_0, "CORE CLOCK", "2475 MHz");
        lv_obj_set_flag(dc_gpu_value_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_x(dc_gpu_value_1, 12);
        lv_obj_set_y(dc_gpu_value_1, 188);

        lv_obj_t * dc_gpu_value_2 = dc_gpu_value_create(lv_obj_0, "FAN", "38%");
        lv_obj_set_flag(dc_gpu_value_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_x(dc_gpu_value_2, 167);
        lv_obj_set_y(dc_gpu_value_2, 188);

        lv_obj_t * dc_gpu_value_3 = dc_gpu_value_create(lv_obj_0, "POWER", "142 W");
        lv_obj_set_flag(dc_gpu_value_3, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_x(dc_gpu_value_3, 321);
        lv_obj_set_y(dc_gpu_value_3, 188);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

