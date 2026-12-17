/**
 * @file dc_quick_launch_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_quick_launch_gen.h"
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

lv_obj_t * dc_quick_launch_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_quick_launch_#");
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

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_0, 12);
        lv_obj_set_y(lv_label_0, 16);
        lv_label_set_text(lv_label_0, "Quick launch");
        lv_obj_set_style_text_font(lv_label_0, dc_14, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xF2F4F7), 0);

        lv_obj_t * dc_clock_0 = dc_clock_create(lv_obj_0);
        lv_obj_set_x(dc_clock_0, 388);
        lv_obj_set_y(dc_clock_0, 15);

        lv_obj_t * dc_launch_tile_0 = dc_launch_tile_create(lv_obj_0, "", "Browser");
        lv_obj_set_x(dc_launch_tile_0, 12);
        lv_obj_set_y(dc_launch_tile_0, 52);

        lv_obj_t * dc_launch_tile_1 = dc_launch_tile_create(lv_obj_0, "", "Terminal");
        lv_obj_set_x(dc_launch_tile_1, 124);
        lv_obj_set_y(dc_launch_tile_1, 52);

        lv_obj_t * dc_launch_tile_2 = dc_launch_tile_create(lv_obj_0, "", "Files");
        lv_obj_set_x(dc_launch_tile_2, 236);
        lv_obj_set_y(dc_launch_tile_2, 52);

        lv_obj_t * dc_launch_tile_3 = dc_launch_tile_create(lv_obj_0, "", "VS Code");
        lv_obj_set_x(dc_launch_tile_3, 348);
        lv_obj_set_y(dc_launch_tile_3, 52);

        lv_obj_t * dc_launch_tile_4 = dc_launch_tile_create(lv_obj_0, "", "Spotify");
        lv_obj_set_x(dc_launch_tile_4, 12);
        lv_obj_set_y(dc_launch_tile_4, 172);

        lv_obj_t * dc_launch_tile_5 = dc_launch_tile_create(lv_obj_0, "", "Discord");
        lv_obj_set_x(dc_launch_tile_5, 124);
        lv_obj_set_y(dc_launch_tile_5, 172);

        lv_obj_t * dc_launch_tile_6 = dc_launch_tile_create(lv_obj_0, "", "Steam");
        lv_obj_set_x(dc_launch_tile_6, 236);
        lv_obj_set_y(dc_launch_tile_6, 172);

        lv_obj_t * dc_launch_tile_7 = dc_launch_tile_create(lv_obj_0, "", "Alarm");
        lv_obj_set_x(dc_launch_tile_7, 348);
        lv_obj_set_y(dc_launch_tile_7, 172);
        lv_obj_add_screen_create_event(dc_launch_tile_7, LV_EVENT_CLICKED, dc_alarm_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * dc_box_0 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_0, 472);
        lv_obj_set_y(dc_box_0, 136);
        lv_obj_set_width(dc_box_0, 4);
        lv_obj_set_height(dc_box_0, 48);
        lv_obj_set_style_bg_color(dc_box_0, lv_color_hex(0x15171B), 0);
        lv_obj_set_style_bg_opa(dc_box_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_0, 1, 0);
        lv_obj_set_style_border_color(dc_box_0, lv_color_hex(0x44474A), 0);
        lv_obj_set_style_radius(dc_box_0, 2, 0);

        lv_obj_t * dc_box_1 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_1, 472);
        lv_obj_set_y(dc_box_1, 136);
        lv_obj_set_width(dc_box_1, 4);
        lv_obj_set_height(dc_box_1, 24);
        lv_obj_set_style_bg_color(dc_box_1, lv_color_hex(0xE9EBEF), 0);
        lv_obj_set_style_bg_opa(dc_box_1, (255 * 100 / 100), 0);
        lv_obj_set_style_radius(dc_box_1, 2, 0);

        lv_obj_t * dc_box_2 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_2, 204);
        lv_obj_set_y(dc_box_2, 308);
        lv_obj_set_width(dc_box_2, 72);
        lv_obj_set_height(dc_box_2, 4);
        lv_obj_set_style_bg_color(dc_box_2, lv_color_hex(0x15171B), 0);
        lv_obj_set_style_bg_opa(dc_box_2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_2, 1, 0);
        lv_obj_set_style_border_color(dc_box_2, lv_color_hex(0x44474A), 0);
        lv_obj_set_style_radius(dc_box_2, 2, 0);

        lv_obj_t * dc_box_3 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_3, 253);
        lv_obj_set_y(dc_box_3, 308);
        lv_obj_set_width(dc_box_3, 24);
        lv_obj_set_height(dc_box_3, 4);
        lv_obj_set_style_bg_color(dc_box_3, lv_color_hex(0xE9EBEF), 0);
        lv_obj_set_style_bg_opa(dc_box_3, (255 * 100 / 100), 0);
        lv_obj_set_style_radius(dc_box_3, 2, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

