/**
 * @file dc_pc_performance_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_pc_performance_gen.h"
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

lv_obj_t * dc_pc_performance_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_pc_performance_#");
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

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_0, 12);
        lv_obj_set_y(lv_label_0, 12);
        lv_label_set_text(lv_label_0, "PC");
        lv_obj_set_style_text_font(lv_label_0, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0x9CA1AA), 0);

        lv_obj_t * dc_clock_0 = dc_clock_create(lv_obj_0);
        lv_obj_set_x(dc_clock_0, 393);
        lv_obj_set_y(dc_clock_0, 10);

        lv_obj_t * dc_stat_bar_0 = dc_stat_bar_create(lv_obj_0, "", "CPU LOAD", "32%", 32);
        lv_obj_set_x(dc_stat_bar_0, 12);
        lv_obj_set_y(dc_stat_bar_0, 52);

        lv_obj_t * dc_stat_note_0 = dc_stat_note_create(lv_obj_0, "", "CPU TEMP", "58°C", "Optimal");
        lv_obj_set_x(dc_stat_note_0, 167);
        lv_obj_set_y(dc_stat_note_0, 52);

        lv_obj_t * dc_stat_note_1 = dc_stat_note_create(lv_obj_0, "", "GPU TEMP", "64°C", "Normal");
        lv_obj_set_x(dc_stat_note_1, 321);
        lv_obj_set_y(dc_stat_note_1, 52);
        lv_obj_add_screen_create_event(dc_stat_note_1, LV_EVENT_CLICKED, dc_gpu_detail_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * dc_stat_bar_1 = dc_stat_bar_create(lv_obj_0, "", "GPU LOAD", "41%", 41);
        lv_obj_set_x(dc_stat_bar_1, 12);
        lv_obj_set_y(dc_stat_bar_1, 172);
        lv_obj_add_screen_create_event(dc_stat_bar_1, LV_EVENT_CLICKED, dc_gpu_detail_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * dc_stat_bar_2 = dc_stat_bar_create(lv_obj_0, "", "RAM", "58%", 58);
        lv_obj_set_x(dc_stat_bar_2, 167);
        lv_obj_set_y(dc_stat_bar_2, 172);

        lv_obj_t * dc_stat_bar_3 = dc_stat_bar_create(lv_obj_0, "", "STORAGE", "74%", 74);
        lv_obj_set_x(dc_stat_bar_3, 321);
        lv_obj_set_y(dc_stat_bar_3, 172);

        lv_obj_t * dc_box_0 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_0, 204);
        lv_obj_set_y(dc_box_0, 308);
        lv_obj_set_width(dc_box_0, 72);
        lv_obj_set_height(dc_box_0, 4);
        lv_obj_set_style_bg_color(dc_box_0, lv_color_hex(0x15171B), 0);
        lv_obj_set_style_bg_opa(dc_box_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_0, 1, 0);
        lv_obj_set_style_border_color(dc_box_0, lv_color_hex(0x44474A), 0);
        lv_obj_set_style_radius(dc_box_0, 2, 0);

        lv_obj_t * dc_box_1 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_1, 229);
        lv_obj_set_y(dc_box_1, 308);
        lv_obj_set_width(dc_box_1, 24);
        lv_obj_set_height(dc_box_1, 4);
        lv_obj_set_style_bg_color(dc_box_1, lv_color_hex(0xE9EBEF), 0);
        lv_obj_set_style_bg_opa(dc_box_1, (255 * 100 / 100), 0);
        lv_obj_set_style_radius(dc_box_1, 2, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

