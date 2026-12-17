/**
 * @file dc_alarm_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_alarm_gen.h"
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

lv_obj_t * dc_alarm_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_alarm_#");
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x121317), 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_text_color(lv_obj_0, lv_color_hex(0xF2F3F5), 0);
        lv_obj_set_style_text_font(lv_obj_0, dc_14, 0);

        lv_obj_t * dc_box_0 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_0, 0);
        lv_obj_set_y(dc_box_0, 0);
        lv_obj_set_width(dc_box_0, 480);
        lv_obj_set_height(dc_box_0, 320);
        lv_obj_set_style_bg_color(dc_box_0, lv_color_hex(0x121317), 0);
        lv_obj_set_style_bg_opa(dc_box_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_0, 1, 0);
        lv_obj_set_style_border_color(dc_box_0, lv_color_hex(0x44474F), 0);

        lv_obj_t * dc_box_1 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_1, 13);
        lv_obj_set_y(dc_box_1, 9);
        lv_obj_set_width(dc_box_1, 40);
        lv_obj_set_height(dc_box_1, 40);
        lv_obj_set_style_radius(dc_box_1, 7, 0);
        lv_obj_set_style_bg_color(dc_box_1, lv_color_hex(0x1E2025), 0);
        lv_obj_set_style_bg_opa(dc_box_1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_1, 1, 0);
        lv_obj_set_style_border_color(dc_box_1, lv_color_hex(0x5C606A), 0);
        lv_obj_t * lv_label_0 = lv_label_create(dc_box_1);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_0, "");
        lv_obj_set_style_text_font(lv_label_0, dc_icon_16, 0);

        lv_obj_add_screen_create_event(dc_box_1, LV_EVENT_CLICKED, dc_quick_launch_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_1, 140);
        lv_obj_set_y(lv_label_1, 19);
        lv_label_set_text(lv_label_1, "Alarm");
        lv_obj_set_style_text_font(lv_label_1, dc_18, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xF2F3F5), 0);
        lv_obj_set_width(lv_label_1, 180);
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * dc_box_2 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_2, 406);
        lv_obj_set_y(dc_box_2, 13);
        lv_obj_set_width(dc_box_2, 63);
        lv_obj_set_height(dc_box_2, 32);
        lv_obj_set_style_radius(dc_box_2, 7, 0);
        lv_obj_set_style_bg_color(dc_box_2, lv_color_hex(0xF4F5F7), 0);
        lv_obj_set_style_bg_grad_color(dc_box_2, lv_color_hex(0xA9AEB8), 0);
        lv_obj_set_style_bg_grad_dir(dc_box_2, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_opa(dc_box_2, (255 * 100 / 100), 0);
        lv_obj_set_style_text_color(dc_box_2, lv_color_hex(0x111317), 0);
        lv_obj_t * lv_label_2 = lv_label_create(dc_box_2);
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_2, "+ New");
        lv_obj_set_style_text_font(lv_label_2, dc_12, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_3, 16);
        lv_obj_set_y(lv_label_3, 60);
        lv_label_set_text(lv_label_3, "06:30");
        lv_obj_set_style_text_font(lv_label_3, dc_22, 0);
        lv_obj_set_style_text_color(lv_label_3, lv_color_hex(0xF2F3F5), 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_4, 17);
        lv_obj_set_y(lv_label_4, 87);
        lv_label_set_text(lv_label_4, "Mon – Fri");
        lv_obj_set_style_text_font(lv_label_4, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_4, lv_color_hex(0x9CA1AA), 0);

        lv_obj_t * lv_switch_0 = lv_switch_create(lv_obj_0);
        lv_obj_set_x(lv_switch_0, 413);
        lv_obj_set_y(lv_switch_0, 66);
        lv_obj_set_width(lv_switch_0, 52);
        lv_obj_set_height(lv_switch_0, 30);
        lv_obj_set_state(lv_switch_0, LV_STATE_CHECKED, true);
        lv_obj_set_style_radius(lv_switch_0, 100, 0);
        lv_obj_set_style_radius(lv_switch_0, 100, LV_PART_INDICATOR);
        lv_obj_set_style_radius(lv_switch_0, 100, LV_PART_KNOB);
        lv_obj_set_style_bg_color(lv_switch_0, lv_color_hex(0x26282E), 0);
        lv_obj_set_style_bg_opa(lv_switch_0, (255 * 100 / 100), 0);
        lv_obj_set_style_bg_color(lv_switch_0, lv_color_hex(0xE0E2E6), LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_set_style_bg_opa(lv_switch_0, (255 * 100 / 100), LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_set_style_bg_color(lv_switch_0, lv_color_hex(0xF8F9FA), LV_PART_KNOB);
        lv_obj_set_style_bg_opa(lv_switch_0, (255 * 100 / 100), LV_PART_KNOB);
        lv_obj_set_style_pad_all(lv_switch_0, -3, LV_PART_KNOB);

        lv_obj_t * dc_box_3 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_3, 13);
        lv_obj_set_y(dc_box_3, 108);
        lv_obj_set_width(dc_box_3, 456);
        lv_obj_set_height(dc_box_3, 1);
        lv_obj_set_style_bg_color(dc_box_3, lv_color_hex(0x2E3138), 0);
        lv_obj_set_style_bg_opa(dc_box_3, (255 * 100 / 100), 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_5, 16);
        lv_obj_set_y(lv_label_5, 116);
        lv_label_set_text(lv_label_5, "08:00");
        lv_obj_set_style_text_font(lv_label_5, dc_22, 0);
        lv_obj_set_style_text_color(lv_label_5, lv_color_hex(0xF2F3F5), 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_6, 17);
        lv_obj_set_y(lv_label_6, 143);
        lv_label_set_text(lv_label_6, "Weekend");
        lv_obj_set_style_text_font(lv_label_6, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_6, lv_color_hex(0x9CA1AA), 0);

        lv_obj_t * lv_switch_1 = lv_switch_create(lv_obj_0);
        lv_obj_set_x(lv_switch_1, 413);
        lv_obj_set_y(lv_switch_1, 122);
        lv_obj_set_width(lv_switch_1, 52);
        lv_obj_set_height(lv_switch_1, 30);
        lv_obj_set_state(lv_switch_1, LV_STATE_CHECKED, false);
        lv_obj_set_style_radius(lv_switch_1, 100, 0);
        lv_obj_set_style_radius(lv_switch_1, 100, LV_PART_INDICATOR);
        lv_obj_set_style_radius(lv_switch_1, 100, LV_PART_KNOB);
        lv_obj_set_style_bg_color(lv_switch_1, lv_color_hex(0x26282E), 0);
        lv_obj_set_style_bg_opa(lv_switch_1, (255 * 100 / 100), 0);
        lv_obj_set_style_bg_color(lv_switch_1, lv_color_hex(0xE0E2E6), LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_set_style_bg_opa(lv_switch_1, (255 * 100 / 100), LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_set_style_bg_color(lv_switch_1, lv_color_hex(0x3A3D44), LV_PART_KNOB);
        lv_obj_set_style_bg_opa(lv_switch_1, (255 * 100 / 100), LV_PART_KNOB);
        lv_obj_set_style_pad_all(lv_switch_1, -3, LV_PART_KNOB);

        lv_obj_t * dc_box_4 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_4, 13);
        lv_obj_set_y(dc_box_4, 164);
        lv_obj_set_width(dc_box_4, 456);
        lv_obj_set_height(dc_box_4, 1);
        lv_obj_set_style_bg_color(dc_box_4, lv_color_hex(0x2E3138), 0);
        lv_obj_set_style_bg_opa(dc_box_4, (255 * 100 / 100), 0);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_7, 16);
        lv_obj_set_y(lv_label_7, 172);
        lv_label_set_text(lv_label_7, "22:00");
        lv_obj_set_style_text_font(lv_label_7, dc_22, 0);
        lv_obj_set_style_text_color(lv_label_7, lv_color_hex(0xF2F3F5), 0);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_8, 17);
        lv_obj_set_y(lv_label_8, 199);
        lv_label_set_text(lv_label_8, "Every day");
        lv_obj_set_style_text_font(lv_label_8, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_8, lv_color_hex(0x9CA1AA), 0);

        lv_obj_t * lv_switch_2 = lv_switch_create(lv_obj_0);
        lv_obj_set_x(lv_switch_2, 413);
        lv_obj_set_y(lv_switch_2, 178);
        lv_obj_set_width(lv_switch_2, 52);
        lv_obj_set_height(lv_switch_2, 30);
        lv_obj_set_state(lv_switch_2, LV_STATE_CHECKED, true);
        lv_obj_set_style_radius(lv_switch_2, 100, 0);
        lv_obj_set_style_radius(lv_switch_2, 100, LV_PART_INDICATOR);
        lv_obj_set_style_radius(lv_switch_2, 100, LV_PART_KNOB);
        lv_obj_set_style_bg_color(lv_switch_2, lv_color_hex(0x26282E), 0);
        lv_obj_set_style_bg_opa(lv_switch_2, (255 * 100 / 100), 0);
        lv_obj_set_style_bg_color(lv_switch_2, lv_color_hex(0xE0E2E6), LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_set_style_bg_opa(lv_switch_2, (255 * 100 / 100), LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_set_style_bg_color(lv_switch_2, lv_color_hex(0xF8F9FA), LV_PART_KNOB);
        lv_obj_set_style_bg_opa(lv_switch_2, (255 * 100 / 100), LV_PART_KNOB);
        lv_obj_set_style_pad_all(lv_switch_2, -3, LV_PART_KNOB);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

