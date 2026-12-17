/**
 * @file dc_stat_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_stat_bar_gen.h"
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

lv_obj_t * dc_stat_bar_create(lv_obj_t * parent, const char * icon, const char * title, const char * value, int32_t percent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * dc_box_0 = dc_box_create(parent);
        lv_obj_set_name_static(dc_box_0, "dc_stat_bar_#");
        lv_obj_set_width(dc_box_0, 146);
        lv_obj_set_height(dc_box_0, 111);
        lv_obj_set_style_radius(dc_box_0, 7, 0);
        lv_obj_set_style_bg_color(dc_box_0, lv_color_hex(0x17191E), 0);
        lv_obj_set_style_bg_grad_color(dc_box_0, lv_color_hex(0x0A0B0E), 0);
        lv_obj_set_style_bg_grad_dir(dc_box_0, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_opa(dc_box_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_0, 1, 0);
        lv_obj_set_style_border_color(dc_box_0, lv_color_hex(0x5C606A), 0);

        lv_obj_t * lv_label_0 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_0, 9);
        lv_obj_set_y(lv_label_0, 9);
        lv_label_set_text(lv_label_0, icon);
        lv_obj_set_style_text_font(lv_label_0, dc_icon_16, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xF2F3F5), 0);

        lv_obj_t * lv_label_1 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_1, 130);
        lv_obj_set_y(lv_label_1, 9);
        lv_label_set_text(lv_label_1, "");
        lv_obj_set_style_text_font(lv_label_1, dc_icon_16, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0x6B6F78), 0);

        lv_obj_t * lv_label_2 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_2, 9);
        lv_obj_set_y(lv_label_2, 40);
        lv_label_set_text(lv_label_2, title);
        lv_obj_set_style_text_font(lv_label_2, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0x9CA1AA), 0);

        lv_obj_t * lv_label_3 = lv_label_create(dc_box_0);
        lv_obj_set_x(lv_label_3, 9);
        lv_obj_set_y(lv_label_3, 56);
        lv_label_set_text(lv_label_3, value);
        lv_obj_set_style_text_font(lv_label_3, dc_26, 0);
        lv_obj_set_style_text_color(lv_label_3, lv_color_hex(0xF2F3F5), 0);

        lv_obj_t * lv_bar_0 = lv_bar_create(dc_box_0);
        lv_obj_set_x(lv_bar_0, 9);
        lv_obj_set_y(lv_bar_0, 97);
        lv_obj_set_width(lv_bar_0, 128);
        lv_obj_set_height(lv_bar_0, 6);
        lv_bar_set_value(lv_bar_0, percent, false);
        lv_obj_set_style_radius(lv_bar_0, 3, 0);
        lv_obj_set_style_radius(lv_bar_0, 3, LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(lv_bar_0, lv_color_hex(0x30333A), 0);
        lv_obj_set_style_bg_opa(lv_bar_0, (255 * 100 / 100), 0);
        lv_obj_set_style_bg_color(lv_bar_0, lv_color_hex(0xF2F3F5), LV_PART_INDICATOR);
        lv_obj_set_style_bg_opa(lv_bar_0, (255 * 100 / 100), LV_PART_INDICATOR);

        the_root = dc_box_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

