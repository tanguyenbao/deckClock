/**
 * @file dc_wifi_qr_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_wifi_qr_gen.h"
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

lv_obj_t * dc_wifi_qr_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "dc_wifi_qr_#");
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

        lv_obj_add_screen_create_event(dc_box_0, LV_EVENT_CLICKED, dc_ble_pairing_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_1, 56);
        lv_obj_set_y(lv_label_1, 19);
        lv_label_set_text(lv_label_1, "Change Wi-Fi");

        lv_obj_t * wifi_qr = lv_qrcode_create(lv_obj_0);
        lv_obj_set_name(wifi_qr, "wifi_qr");
        lv_obj_set_x(wifi_qr, 140);
        lv_obj_set_y(wifi_qr, 60);
        lv_qrcode_set_size(wifi_qr, 200);
        lv_qrcode_set_data(wifi_qr, "DeckClock");
        lv_qrcode_set_quiet_zone(wifi_qr, true);
        lv_qrcode_set_dark_color(wifi_qr, lv_color_hex(0x050607));
        lv_qrcode_set_light_color(wifi_qr, lv_color_hex(0xFFFFFF));

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_2, 0);
        lv_obj_set_y(lv_label_2, 280);
        lv_label_set_text(lv_label_2, "Scan with the ESP BLE Provisioning app.");
        lv_obj_set_style_text_font(lv_label_2, dc_12, 0);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0x9CA1AA), 0);
        lv_obj_set_width(lv_label_2, 480);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_CENTER, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

