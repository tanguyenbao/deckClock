/**
 * @file dc_clock_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_clock_gen.h"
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

lv_obj_t * dc_clock_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * dc_box_0 = dc_box_create(parent);
        lv_obj_set_name_static(dc_box_0, "dc_clock_#");
        lv_obj_set_width(dc_box_0, 84);
        lv_obj_set_height(dc_box_0, 28);

        lv_obj_t * lv_label_0 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_0, 0);
        lv_obj_set_y(lv_label_0, 0);
        lv_label_set_text(lv_label_0, "21:45");
        lv_obj_set_style_text_font(lv_label_0, dc_22, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xF2F3F5), 0);

        lv_obj_t * lv_label_1 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_1, 63);
        lv_obj_set_y(lv_label_1, 8);
        lv_label_set_text(lv_label_1, ":59");
        lv_obj_set_style_text_font(lv_label_1, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0x9CA1AA), 0);

        the_root = dc_box_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

