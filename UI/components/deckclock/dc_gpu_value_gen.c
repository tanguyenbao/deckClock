/**
 * @file dc_gpu_value_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_gpu_value_gen.h"
#include "../../UI.h"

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

lv_obj_t * dc_gpu_value_create(lv_obj_t * parent, const char * title, const char * value)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * dc_box_0 = dc_box_create(parent);
        lv_obj_set_name_static(dc_box_0, "dc_gpu_value_#");
        lv_obj_set_width(dc_box_0, 146);
        lv_obj_set_height(dc_box_0, 120);
        lv_obj_set_style_radius(dc_box_0, 4, 0);
        lv_obj_set_style_bg_color(dc_box_0, lv_color_hex(0x15171B), 0);
        lv_obj_set_style_bg_grad_color(dc_box_0, lv_color_hex(0x0C0D10), 0);
        lv_obj_set_style_bg_grad_dir(dc_box_0, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_opa(dc_box_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_0, 1, 0);
        lv_obj_set_style_border_color(dc_box_0, lv_color_hex(0x6F7681), 0);

        lv_obj_t * lv_label_0 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_0, 8);
        lv_obj_set_y(lv_label_0, 10);
        lv_label_set_text(lv_label_0, title);
        lv_obj_set_style_text_font(lv_label_0, dc_11, 0);
        lv_obj_set_style_text_letter_space(lv_label_0, 1, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xA3AAB4), 0);

        lv_obj_t * lv_label_1 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_1, 8);
        lv_obj_set_y(lv_label_1, 79);
        lv_label_set_text(lv_label_1, value);
        lv_obj_set_style_text_font(lv_label_1, dc_24, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xF2F4F7), 0);

        the_root = dc_box_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

