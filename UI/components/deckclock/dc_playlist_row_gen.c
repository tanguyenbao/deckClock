/**
 * @file dc_playlist_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_playlist_row_gen.h"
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

lv_obj_t * dc_playlist_row_create(lv_obj_t * parent, const char * title)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * dc_box_0 = dc_box_create(parent);
        lv_obj_set_name_static(dc_box_0, "dc_playlist_row_#");
        lv_obj_set_width(dc_box_0, 456);
        lv_obj_set_height(dc_box_0, 56);
        lv_obj_set_style_radius(dc_box_0, 7, 0);
        lv_obj_set_style_bg_color(dc_box_0, lv_color_hex(0x17191E), 0);
        lv_obj_set_style_bg_grad_color(dc_box_0, lv_color_hex(0x0A0B0E), 0);
        lv_obj_set_style_bg_grad_dir(dc_box_0, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_opa(dc_box_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_0, 1, 0);
        lv_obj_set_style_border_color(dc_box_0, lv_color_hex(0x5C606A), 0);

        lv_obj_t * lv_label_0 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_0, 16);
        lv_obj_set_y(lv_label_0, 19);
        lv_label_set_text(lv_label_0, "");
        lv_obj_set_style_text_font(lv_label_0, dc_icon_16, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xDFE2E7), 0);

        lv_obj_t * lv_label_1 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_1, 46);
        lv_obj_set_y(lv_label_1, 18);
        lv_obj_set_width(lv_label_1, 364);
        lv_obj_set_height(lv_label_1, 20);
        lv_label_set_text(lv_label_1, title);
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_style_text_font(lv_label_1, dc_14, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xF2F4F7), 0);

        lv_obj_t * lv_label_2 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_2, 428);
        lv_obj_set_y(lv_label_2, 19);
        lv_label_set_text(lv_label_2, "");
        lv_obj_set_style_text_font(lv_label_2, dc_icon_16, 0);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0x9CA1AA), 0);

        the_root = dc_box_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

