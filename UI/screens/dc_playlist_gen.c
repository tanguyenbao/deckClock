/**
 * @file dc_playlist_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_playlist_gen.h"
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

lv_obj_t * dc_playlist_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_playlist_#");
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

        lv_obj_t * dc_clock_0 = dc_clock_create(lv_obj_0);
        lv_obj_set_x(dc_clock_0, 388);
        lv_obj_set_y(dc_clock_0, 15);
        lv_obj_set_flag(dc_clock_0, LV_OBJ_FLAG_CLICKABLE, false);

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

        lv_obj_add_screen_create_event(dc_box_0, LV_EVENT_CLICKED, dc_music_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * dc_box_1 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_1, 98);
        lv_obj_set_y(dc_box_1, 14);
        lv_obj_set_width(dc_box_1, 124);
        lv_obj_set_height(dc_box_1, 36);
        lv_obj_set_style_radius(dc_box_1, 7, 0);
        lv_obj_set_style_bg_color(dc_box_1, lv_color_hex(0x1E2025), 0);
        lv_obj_set_style_bg_opa(dc_box_1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_1, 1, 0);
        lv_obj_set_style_border_color(dc_box_1, lv_color_hex(0x5C606A), 0);
        lv_obj_bind_flag_if_eq(dc_box_1, &subject_playlist_source, LV_OBJ_FLAG_HIDDEN, 0);
        lv_obj_add_subject_set_int_event(dc_box_1, &subject_playlist_source, LV_EVENT_SHORT_CLICKED, 0);
        lv_obj_t * lv_label_1 = lv_label_create(dc_box_1);
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_1, "Spotify");
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xA3AAB4), 0);

        lv_obj_t * dc_box_2 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_2, 98);
        lv_obj_set_y(dc_box_2, 14);
        lv_obj_set_width(dc_box_2, 124);
        lv_obj_set_height(dc_box_2, 36);
        lv_obj_set_style_radius(dc_box_2, 7, 0);
        lv_obj_set_style_bg_color(dc_box_2, lv_color_hex(0xE9EBEF), 0);
        lv_obj_set_style_bg_opa(dc_box_2, (255 * 100 / 100), 0);
        lv_obj_bind_flag_if_eq(dc_box_2, &subject_playlist_source, LV_OBJ_FLAG_HIDDEN, 1);
        lv_obj_t * lv_label_2 = lv_label_create(dc_box_2);
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_2, "Spotify");
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0x101216), 0);

        lv_obj_t * dc_box_3 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_3, 228);
        lv_obj_set_y(dc_box_3, 14);
        lv_obj_set_width(dc_box_3, 124);
        lv_obj_set_height(dc_box_3, 36);
        lv_obj_set_style_radius(dc_box_3, 7, 0);
        lv_obj_set_style_bg_color(dc_box_3, lv_color_hex(0x1E2025), 0);
        lv_obj_set_style_bg_opa(dc_box_3, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_3, 1, 0);
        lv_obj_set_style_border_color(dc_box_3, lv_color_hex(0x5C606A), 0);
        lv_obj_bind_flag_if_eq(dc_box_3, &subject_playlist_source, LV_OBJ_FLAG_HIDDEN, 1);
        lv_obj_add_subject_set_int_event(dc_box_3, &subject_playlist_source, LV_EVENT_SHORT_CLICKED, 1);
        lv_obj_t * lv_label_3 = lv_label_create(dc_box_3);
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_3, "YT Music");
        lv_obj_set_style_text_color(lv_label_3, lv_color_hex(0xA3AAB4), 0);

        lv_obj_t * dc_box_4 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_4, 228);
        lv_obj_set_y(dc_box_4, 14);
        lv_obj_set_width(dc_box_4, 124);
        lv_obj_set_height(dc_box_4, 36);
        lv_obj_set_style_radius(dc_box_4, 7, 0);
        lv_obj_set_style_bg_color(dc_box_4, lv_color_hex(0xE9EBEF), 0);
        lv_obj_set_style_bg_opa(dc_box_4, (255 * 100 / 100), 0);
        lv_obj_bind_flag_if_eq(dc_box_4, &subject_playlist_source, LV_OBJ_FLAG_HIDDEN, 0);
        lv_obj_t * lv_label_4 = lv_label_create(dc_box_4);
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_4, "YT Music");
        lv_obj_set_style_text_color(lv_label_4, lv_color_hex(0x101216), 0);

        lv_obj_t * playlist_list = dc_box_create(lv_obj_0);
        lv_obj_set_name(playlist_list, "playlist_list");
        lv_obj_set_x(playlist_list, 12);
        lv_obj_set_y(playlist_list, 62);
        lv_obj_set_width(playlist_list, 456);
        lv_obj_set_height(playlist_list, 250);
        lv_obj_set_flag(playlist_list, LV_OBJ_FLAG_SCROLLABLE, true);
        lv_obj_set_flex_flow(playlist_list, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(playlist_list, 6, 0);
        lv_obj_set_style_width(playlist_list, 4, LV_PART_SCROLLBAR);
        lv_obj_set_style_radius(playlist_list, 2, LV_PART_SCROLLBAR);
        lv_obj_set_style_bg_color(playlist_list, lv_color_hex(0x6F7681), LV_PART_SCROLLBAR);
        lv_obj_set_style_bg_opa(playlist_list, (255 * 100 / 100), LV_PART_SCROLLBAR);
        dc_playlist_row_create(playlist_list, "Nhạc làm việc");

        dc_playlist_row_create(playlist_list, "Chansons françaises");

        dc_playlist_row_create(playlist_list, "Liked Songs");

        dc_playlist_row_create(playlist_list, "Deutsche Klassiker");

        dc_playlist_row_create(playlist_list, "Chill cuối tuần");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

