/**
 * @file dc_music_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_music_gen.h"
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

lv_obj_t * dc_music_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_music_#");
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

        lv_obj_add_screen_create_event(dc_box_0, LV_EVENT_CLICKED, dc_desk_clock_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * lv_image_1 = lv_image_create(lv_obj_0);
        lv_obj_set_x(lv_image_1, 130);
        lv_obj_set_y(lv_image_1, 6);
        lv_image_set_src(lv_image_1, dc_vinyl);

        lv_obj_t * lv_arc_0 = lv_arc_create(lv_obj_0);
        lv_obj_set_x(lv_arc_0, 166);
        lv_obj_set_y(lv_arc_0, 42);
        lv_obj_set_width(lv_arc_0, 148);
        lv_obj_set_height(lv_arc_0, 148);
        lv_obj_set_flag(lv_arc_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_set_rotation(lv_arc_0, 270);
        lv_arc_set_bg_start_angle(lv_arc_0, 0);
        lv_arc_set_bg_end_angle(lv_arc_0, 360);
        lv_arc_set_min_value(lv_arc_0, 0);
        lv_arc_set_max_value(lv_arc_0, 1000);
        lv_arc_bind_value(lv_arc_0, &subject_music_progress);
        lv_obj_set_style_arc_opa(lv_arc_0, (255 * 0 / 100), 0);
        lv_obj_set_style_arc_width(lv_arc_0, 3, LV_PART_INDICATOR);
        lv_obj_set_style_arc_color(lv_arc_0, lv_color_hex(0xE9EBEF), LV_PART_INDICATOR);
        lv_obj_set_style_bg_opa(lv_arc_0, (255 * 0 / 100), LV_PART_KNOB);
        lv_obj_set_style_pad_all(lv_arc_0, 0, LV_PART_KNOB);
        lv_obj_set_style_pad_all(lv_arc_0, 0, 0);

        lv_obj_t * disc_seek = dc_box_create(lv_obj_0);
        lv_obj_set_name(disc_seek, "disc_seek");
        lv_obj_set_x(disc_seek, 165);
        lv_obj_set_y(disc_seek, 41);
        lv_obj_set_width(disc_seek, 150);
        lv_obj_set_height(disc_seek, 150);
        lv_obj_set_style_radius(disc_seek, 75, 0);

        lv_obj_t * cover = dc_box_create(lv_obj_0);
        lv_obj_set_name(cover, "cover");
        lv_obj_set_x(cover, 196);
        lv_obj_set_y(cover, 72);
        lv_obj_set_width(cover, 88);
        lv_obj_set_height(cover, 88);
        lv_obj_set_flag(cover, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_style_radius(cover, 44, 0);
        lv_obj_set_style_clip_corner(cover, true, 0);
        lv_obj_set_style_bg_color(cover, lv_color_hex(0x1A1C21), 0);
        lv_obj_set_style_bg_opa(cover, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(cover, 1, 0);
        lv_obj_set_style_border_color(cover, lv_color_hex(0x44474A), 0);
        lv_obj_t * lv_label_1 = lv_label_create(cover);
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_1, "");
        lv_obj_set_style_text_font(lv_label_1, dc_icon_34, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xDFE2E3), 0);
        lv_obj_set_style_text_opa(lv_label_1, (255 * 50 / 100), 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_2, 12);
        lv_obj_set_y(lv_label_2, 94);
        lv_label_bind_text(lv_label_2, &subject_music_title, NULL);
        lv_label_set_long_mode(lv_label_2, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_height(lv_label_2, 26);
        lv_obj_set_style_text_font(lv_label_2, dc_18, 0);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0xF2F4F7), 0);
        lv_obj_set_width(lv_label_2, 142);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_3, 12);
        lv_obj_set_y(lv_label_3, 124);
        lv_label_bind_text(lv_label_3, &subject_music_artist, NULL);
        lv_label_set_long_mode(lv_label_3, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_height(lv_label_3, 18);
        lv_obj_set_style_text_font(lv_label_3, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_3, lv_color_hex(0xA3AAB4), 0);
        lv_obj_set_width(lv_label_3, 142);
        lv_obj_set_style_text_align(lv_label_3, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_4, 320);
        lv_obj_set_y(lv_label_4, 56);
        lv_label_bind_text(lv_label_4, &subject_music_seek_time, NULL);
        lv_obj_set_style_text_font(lv_label_4, dc_18, 0);
        lv_obj_set_style_text_color(lv_label_4, lv_color_hex(0xF2F4F7), 0);
        lv_obj_set_width(lv_label_4, 154);
        lv_obj_set_style_text_align(lv_label_4, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_bind_flag_if_eq(lv_label_4, &subject_music_seeking, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_5, 320);
        lv_obj_set_y(lv_label_5, 82);
        lv_label_bind_text(lv_label_5, &subject_music_position, NULL);
        lv_obj_set_style_text_font(lv_label_5, dc_22, 0);
        lv_obj_set_style_text_color(lv_label_5, lv_color_hex(0xF2F4F7), 0);
        lv_obj_set_width(lv_label_5, 154);
        lv_obj_set_style_text_align(lv_label_5, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * dc_box_1 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_1, 385);
        lv_obj_set_y(dc_box_1, 120);
        lv_obj_set_width(dc_box_1, 24);
        lv_obj_set_height(dc_box_1, 1);
        lv_obj_set_flag(dc_box_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_style_bg_color(dc_box_1, lv_color_hex(0x44474A), 0);
        lv_obj_set_style_bg_opa(dc_box_1, (255 * 100 / 100), 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_6, 320);
        lv_obj_set_y(lv_label_6, 132);
        lv_label_bind_text(lv_label_6, &subject_music_length, NULL);
        lv_obj_set_style_text_font(lv_label_6, dc_16, 0);
        lv_obj_set_style_text_color(lv_label_6, lv_color_hex(0xA3AAB4), 0);
        lv_obj_set_width(lv_label_6, 154);
        lv_obj_set_style_text_align(lv_label_6, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * dc_box_2 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_2, 379);
        lv_obj_set_y(dc_box_2, 170);
        lv_obj_set_width(dc_box_2, 36);
        lv_obj_set_height(dc_box_2, 36);
        lv_obj_set_style_radius(dc_box_2, 7, 0);
        lv_obj_set_style_bg_color(dc_box_2, lv_color_hex(0x1E2025), 0);
        lv_obj_set_style_bg_opa(dc_box_2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_2, 1, 0);
        lv_obj_set_style_border_color(dc_box_2, lv_color_hex(0x5C606A), 0);
        lv_obj_t * lv_label_7 = lv_label_create(dc_box_2);
        lv_obj_set_align(lv_label_7, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_7, "");
        lv_obj_set_style_text_font(lv_label_7, dc_icon_16, 0);

        lv_obj_add_screen_create_event(dc_box_2, LV_EVENT_CLICKED, dc_playlist_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * lv_bar_0 = lv_bar_create(lv_obj_0);
        lv_obj_set_flag(lv_bar_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_x(lv_bar_0, 12);
        lv_obj_set_y(lv_bar_0, 222);
        lv_obj_set_width(lv_bar_0, 456);
        lv_obj_set_height(lv_bar_0, 4);
        lv_bar_set_min_value(lv_bar_0, 0);
        lv_bar_set_max_value(lv_bar_0, 1000);
        lv_bar_bind_value(lv_bar_0, &subject_music_progress);
        lv_obj_set_style_bg_color(lv_bar_0, lv_color_hex(0x15171B), 0);
        lv_obj_set_style_bg_opa(lv_bar_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_bar_0, 1, 0);
        lv_obj_set_style_border_color(lv_bar_0, lv_color_hex(0x44474A), 0);
        lv_obj_set_style_radius(lv_bar_0, 2, 0);
        lv_obj_set_style_pad_all(lv_bar_0, 0, 0);
        lv_obj_set_style_bg_color(lv_bar_0, lv_color_hex(0xE9EBEF), LV_PART_INDICATOR);
        lv_obj_set_style_bg_opa(lv_bar_0, (255 * 100 / 100), LV_PART_INDICATOR);
        lv_obj_set_style_radius(lv_bar_0, 2, LV_PART_INDICATOR);

        lv_obj_t * dc_box_3 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_3, 0);
        lv_obj_set_y(dc_box_3, 232);
        lv_obj_set_width(dc_box_3, 480);
        lv_obj_set_height(dc_box_3, 2);
        lv_obj_set_flag(dc_box_3, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_style_bg_color(dc_box_3, lv_color_hex(0x6F7681), 0);
        lv_obj_set_style_bg_opa(dc_box_3, (255 * 100 / 100), 0);

        lv_obj_t * dc_media_bar_0 = dc_media_bar_create(lv_obj_0, "");
        lv_obj_set_x(dc_media_bar_0, 0);
        lv_obj_set_y(dc_media_bar_0, 241);
        lv_obj_set_flag(dc_media_bar_0, LV_OBJ_FLAG_CLICKABLE, false);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_8, 0);
        lv_obj_set_y(lv_label_8, 299);
        lv_label_bind_text(lv_label_8, &subject_music_line, NULL);
        lv_label_set_long_mode(lv_label_8, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_height(lv_label_8, 18);
        lv_obj_set_style_text_font(lv_label_8, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_8, lv_color_hex(0xA3AAB4), 0);
        lv_obj_set_width(lv_label_8, 480);
        lv_obj_set_style_text_align(lv_label_8, LV_TEXT_ALIGN_CENTER, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

