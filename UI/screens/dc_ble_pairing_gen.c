/**
 * @file dc_ble_pairing_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_ble_pairing_gen.h"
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

lv_obj_t * dc_ble_pairing_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_ble_pairing_#");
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

        lv_obj_t * dc_box_0 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_0, 16);
        lv_obj_set_y(dc_box_0, 12);
        lv_obj_set_width(dc_box_0, 32);
        lv_obj_set_height(dc_box_0, 32);
        lv_obj_set_style_radius(dc_box_0, 3, 0);
        lv_obj_set_style_bg_color(dc_box_0, lv_color_hex(0x1E2025), 0);
        lv_obj_set_style_bg_opa(dc_box_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_0, 1, 0);
        lv_obj_set_style_border_color(dc_box_0, lv_color_hex(0x5C606A), 0);
        lv_obj_t * lv_label_0 = lv_label_create(dc_box_0);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_0, "");
        lv_obj_set_style_text_font(lv_label_0, dc_icon_16, 0);

        lv_obj_add_screen_create_event(dc_box_0, LV_EVENT_CLICKED, dc_desk_clock_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_1, 56);
        lv_obj_set_y(lv_label_1, 19);
        lv_label_set_text(lv_label_1, "BLE Pairing / Provisioning");
        lv_obj_set_style_text_font(lv_label_1, dc_14, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xF2F3F5), 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_2, 423);
        lv_obj_set_y(lv_label_2, 20);
        lv_label_set_text(lv_label_2, "v1.0.4");
        lv_obj_set_style_text_font(lv_label_2, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0x9CA1AA), 0);

        lv_obj_t * dc_box_1 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_1, 204);
        lv_obj_set_y(dc_box_1, 108);
        lv_obj_set_width(dc_box_1, 72);
        lv_obj_set_height(dc_box_1, 47);
        lv_obj_set_style_radius(dc_box_1, 10, 0);
        lv_obj_set_style_bg_color(dc_box_1, lv_color_hex(0x1E2025), 0);
        lv_obj_set_style_bg_opa(dc_box_1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_1, 1, 0);
        lv_obj_set_style_border_color(dc_box_1, lv_color_hex(0x5C606A), 0);
        lv_obj_t * lv_label_3 = lv_label_create(dc_box_1);
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_3, "");
        lv_obj_set_style_text_font(lv_label_3, dc_icon_34, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_4, 0);
        lv_obj_set_y(lv_label_4, 165);
        lv_label_set_text(lv_label_4, "Bluetooth mode");
        lv_obj_set_style_text_font(lv_label_4, dc_18, 0);
        lv_obj_set_style_text_color(lv_label_4, lv_color_hex(0xF2F3F5), 0);
        lv_obj_set_width(lv_label_4, 480);
        lv_obj_set_style_text_align(lv_label_4, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_5, 0);
        lv_obj_set_y(lv_label_5, 191);
        lv_label_set_text(lv_label_5, "Wi-Fi off · Advertising as DeckClock-A1B2");
        lv_obj_set_style_text_font(lv_label_5, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_5, lv_color_hex(0x9CA1AA), 0);
        lv_obj_set_width(lv_label_5, 480);
        lv_obj_set_style_text_align(lv_label_5, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * dc_box_2 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_2, 165);
        lv_obj_set_y(dc_box_2, 216);
        lv_obj_set_width(dc_box_2, 150);
        lv_obj_set_height(dc_box_2, 22);
        lv_obj_set_style_radius(dc_box_2, 11, 0);
        lv_obj_set_style_border_width(dc_box_2, 1, 0);
        lv_obj_set_style_border_color(dc_box_2, lv_color_hex(0x5C606A), 0);
        lv_obj_t * lv_label_6 = lv_label_create(dc_box_2);
        lv_obj_set_align(lv_label_6, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_6, "Waiting for connection...");
        lv_obj_set_style_text_font(lv_label_6, dc_11, 0);

        lv_obj_t * dc_box_3 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_3, 140);
        lv_obj_set_y(dc_box_3, 251);
        lv_obj_set_width(dc_box_3, 83);
        lv_obj_set_height(dc_box_3, 33);
        lv_obj_set_style_radius(dc_box_3, 4, 0);
        lv_obj_set_style_bg_color(dc_box_3, lv_color_hex(0x17191E), 0);
        lv_obj_set_style_bg_grad_color(dc_box_3, lv_color_hex(0x0A0B0E), 0);
        lv_obj_set_style_bg_grad_dir(dc_box_3, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_opa(dc_box_3, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(dc_box_3, 1, 0);
        lv_obj_set_style_border_color(dc_box_3, lv_color_hex(0x5C606A), 0);
        lv_obj_t * lv_label_7 = lv_label_create(dc_box_3);
        lv_obj_set_align(lv_label_7, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_7, "Exit BLE");
        lv_obj_set_style_text_font(lv_label_7, dc_12, 0);

        lv_obj_add_screen_create_event(dc_box_3, LV_EVENT_CLICKED, dc_desk_clock_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * dc_box_4 = dc_box_create(lv_obj_0);
        lv_obj_set_x(dc_box_4, 235);
        lv_obj_set_y(dc_box_4, 251);
        lv_obj_set_width(dc_box_4, 105);
        lv_obj_set_height(dc_box_4, 33);
        lv_obj_set_style_radius(dc_box_4, 4, 0);
        lv_obj_set_style_bg_color(dc_box_4, lv_color_hex(0xF4F5F7), 0);
        lv_obj_set_style_bg_grad_color(dc_box_4, lv_color_hex(0xA9AEB8), 0);
        lv_obj_set_style_bg_grad_dir(dc_box_4, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_opa(dc_box_4, (255 * 100 / 100), 0);
        lv_obj_set_style_text_color(dc_box_4, lv_color_hex(0x111317), 0);
        lv_obj_t * lv_label_8 = lv_label_create(dc_box_4);
        lv_obj_set_align(lv_label_8, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_8, "Change Wi-Fi");
        lv_obj_set_style_text_font(lv_label_8, dc_12, 0);

        lv_obj_add_screen_create_event(dc_box_4, LV_EVENT_CLICKED, dc_wifi_qr_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_9, 0);
        lv_obj_set_y(lv_label_9, 294);
        lv_label_set_text(lv_label_9, "Scan and pair from the PC app, then set Wi-Fi in its BLE terminal.");
        lv_obj_set_style_text_font(lv_label_9, dc_11, 0);
        lv_obj_set_style_text_color(lv_label_9, lv_color_hex(0x9CA1AA), 0);
        lv_obj_set_width(lv_label_9, 480);
        lv_obj_set_style_text_align(lv_label_9, LV_TEXT_ALIGN_CENTER, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

