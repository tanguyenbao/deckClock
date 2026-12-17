/**
 * @file dc_desk_clock_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_desk_clock_gen.h"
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

lv_obj_t * dc_desk_clock_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_desk_clock_#");
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x050607), 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_text_color(lv_obj_0, lv_color_hex(0xF2F4F7), 0);
        lv_obj_set_style_text_font(lv_obj_0, dc_14, 0);

        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, dc_bg);

        lv_obj_t * dc_box_0 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_0, 0);
        lv_obj_set_y(dc_box_0, 69);
        lv_obj_set_width(dc_box_0, 480);
        lv_obj_set_height(dc_box_0, 100);
        lv_obj_set_style_layout(dc_box_0, LV_LAYOUT_FLEX, 0);
        lv_obj_set_style_flex_flow(dc_box_0, LV_FLEX_FLOW_ROW, 0);
        lv_obj_set_style_flex_main_place(dc_box_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(dc_box_0, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_track_place(dc_box_0, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_pad_column(dc_box_0, 4, 0);
        lv_obj_t * lv_label_0 = lv_label_create(dc_box_0);
        lv_label_set_text(lv_label_0, "15:47");
        lv_obj_set_style_text_font(lv_label_0, dc_time, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xF2F4F7), 0);

        lv_obj_t * lv_label_1 = lv_label_create(dc_box_0);
        lv_label_set_text(lv_label_1, ":25");
        lv_obj_set_style_translate_y(lv_label_1, 48, 0);
        lv_obj_set_style_text_font(lv_label_1, dc_30, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xA3AAB4), 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_2, 0);
        lv_obj_set_y(lv_label_2, 185);
        lv_label_set_text(lv_label_2, "Sunday, 06 Dec 2026");
        lv_obj_set_style_text_font(lv_label_2, dc_16, 0);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0xA3AAB4), 0);
        lv_obj_set_width(lv_label_2, 480);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * dc_box_1 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_1, 204);
        lv_obj_set_y(dc_box_1, 211);
        lv_obj_set_width(dc_box_1, 72);
        lv_obj_set_height(dc_box_1, 4);
        lv_obj_set_style_bg_color(dc_box_1, lv_color_hex(0x15171B), 0);
        lv_obj_set_style_bg_opa(dc_box_1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_1, 1, 0);
        lv_obj_set_style_border_color(dc_box_1, lv_color_hex(0x44474A), 0);
        lv_obj_set_style_radius(dc_box_1, 2, 0);

        lv_obj_t * dc_box_2 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_2, 201);
        lv_obj_set_y(dc_box_2, 210);
        lv_obj_set_width(dc_box_2, 24);
        lv_obj_set_height(dc_box_2, 8);
        lv_obj_set_style_bg_color(dc_box_2, lv_color_hex(0xE9EBEF), 0);
        lv_obj_set_style_bg_opa(dc_box_2, (255 * 100 / 100), 0);
        lv_obj_set_style_radius(dc_box_2, 2, 0);

        lv_obj_t * dc_box_3 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_3, -1);
        lv_obj_set_y(dc_box_3, 219);
        lv_obj_set_width(dc_box_3, 480);
        lv_obj_set_height(dc_box_3, 2);
        lv_obj_set_style_bg_color(dc_box_3, lv_color_hex(0x6F7681), 0);
        lv_obj_set_style_bg_opa(dc_box_3, (255 * 100 / 100), 0);

        lv_obj_t * dc_media_bar_0 = dc_media_bar_create(lv_obj_0, "");
        lv_obj_set_x(dc_media_bar_0, 0);
        lv_obj_set_y(dc_media_bar_0, 234);

        lv_obj_t * dc_box_4 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_4, 0);
        lv_obj_set_y(dc_box_4, 296);
        lv_obj_set_width(dc_box_4, 480);
        lv_obj_set_height(dc_box_4, 24);
        lv_obj_set_style_layout(dc_box_4, LV_LAYOUT_FLEX, 0);
        lv_obj_set_style_flex_flow(dc_box_4, LV_FLEX_FLOW_ROW, 0);
        lv_obj_set_style_flex_main_place(dc_box_4, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(dc_box_4, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(dc_box_4, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(dc_box_4, 6, 0);
        lv_obj_t * dc_box_5 = dc_box_create(dc_box_4);
        lv_obj_set_width(dc_box_5, 24);
        lv_obj_set_height(dc_box_5, 24);
        lv_obj_t * lv_image_1 = lv_image_create(dc_box_5);
        lv_image_set_src(lv_image_1, dc_key_small);

        lv_obj_t * lv_label_3 = lv_label_create(dc_box_5);
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_3, "");
        lv_obj_set_style_text_font(lv_label_3, dc_icon_16, 0);
        lv_obj_set_style_text_color(lv_label_3, lv_color_hex(0xDFE2E7), 0);

        lv_obj_t * lv_label_4 = lv_label_create(dc_box_4);
        lv_label_set_text(lv_label_4, "Artist - Song title");
        lv_obj_set_style_text_font(lv_label_4, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_4, lv_color_hex(0xA3AAB4), 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

