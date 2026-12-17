/**
 * @file dc_media_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dc_media_bar_gen.h"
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

lv_obj_t * dc_media_bar_create(lv_obj_t * parent, const char * play_icon)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (UI_check_target(UI_TARGET_ALL)) {
        lv_obj_t * dc_box_0 = dc_box_create(parent);
        lv_obj_set_name_static(dc_box_0, "dc_media_bar_#");
        lv_obj_set_width(dc_box_0, 480);
        lv_obj_set_height(dc_box_0, 54);

        lv_obj_t * dc_key_0 = dc_key_create(dc_box_0, "");
        lv_obj_set_x(dc_key_0, 89);
        lv_obj_set_y(dc_key_0, 3);

        lv_obj_t * dc_key_1 = dc_key_create(dc_box_0, "");
        lv_obj_set_x(dc_key_1, 151);
        lv_obj_set_y(dc_key_1, 3);

        lv_obj_t * dc_key_primary_0 = dc_key_primary_create(dc_box_0, play_icon);
        lv_obj_set_x(dc_key_primary_0, 213);
        lv_obj_set_y(dc_key_primary_0, 0);

        lv_obj_t * dc_key_2 = dc_key_create(dc_box_0, "");
        lv_obj_set_x(dc_key_2, 281);
        lv_obj_set_y(dc_key_2, 3);

        lv_obj_t * dc_key_3 = dc_key_create(dc_box_0, "");
        lv_obj_set_x(dc_key_3, 343);
        lv_obj_set_y(dc_key_3, 3);
        lv_obj_bind_flag_if_eq(dc_key_3, &subject_bt_mode, LV_OBJ_FLAG_HIDDEN, 1);
        lv_obj_add_subject_set_int_event(dc_key_3, &subject_bt_mode, LV_EVENT_SHORT_CLICKED, 1);
        lv_obj_add_screen_create_event(dc_key_3, LV_EVENT_LONG_PRESSED, dc_ble_pairing_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * dc_key_light_0 = dc_key_light_create(dc_box_0, "");
        lv_obj_set_x(dc_key_light_0, 343);
        lv_obj_set_y(dc_key_light_0, 3);
        lv_obj_bind_flag_if_eq(dc_key_light_0, &subject_bt_mode, LV_OBJ_FLAG_HIDDEN, 0);
        lv_obj_add_subject_set_int_event(dc_key_light_0, &subject_bt_mode, LV_EVENT_SHORT_CLICKED, 0);
        lv_obj_add_screen_create_event(dc_key_light_0, LV_EVENT_LONG_PRESSED, dc_ble_pairing_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        the_root = dc_box_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

