/* Eight alarms with labels, stored in NVS. The clock owns them. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "proto_link.h"

typedef struct {
    uint8_t used;
    uint8_t hour;
    uint8_t minute;
    uint8_t enabled;
    uint8_t days; /* bit 0 = Sunday; 0 = ring once, then switch off */
    char label[PROTO_LABEL_BYTES];
} app_alarm_t;

typedef enum {
    APP_ALARM_CHANGED, /* the list; slot is meaningless */
    APP_ALARM_RING,
    APP_ALARM_STOPPED,
} app_alarm_event_t;

typedef void (*app_alarm_listener_t)(app_alarm_event_t event, int slot);

/* Load the stored alarms. */
void app_alarm_init(void);
/* Told about changes and ringing, with the LVGL lock held. */
void app_alarm_listen(app_alarm_listener_t listener);
/* Show them on the Alarm screen. */
void app_alarm_bind(lv_obj_t *screen);
/* Ring on time; any touch stops it. */
void app_alarm_tick(void);

/* The following need the LVGL lock. */
/* Slot 0..PROTO_ALARM_SLOTS-1; NULL if out of range or unused. */
const app_alarm_t *app_alarm_get(int slot);
/* Add or change a slot. */
bool app_alarm_set(int slot, const app_alarm_t *alarm);
/* Delete a slot. */
bool app_alarm_delete(int slot);
/* Silence a ringing alarm. */
void app_alarm_stop(void);
