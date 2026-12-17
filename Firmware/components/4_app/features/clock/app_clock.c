#include <stdio.h>
#include <string.h>
#include "app_clock.h"
#include "app_ui.h"
#include "svc_time.h"

static lv_obj_t *s_hours_minutes;
static lv_obj_t *s_seconds;
static lv_obj_t *s_date;
static int s_shown_second = -1;

void app_clock_bind(lv_obj_t *screen)
{
    s_date = app_ui_find_label(screen, "Sunday, 06 Dec 2026");
    if (s_date != NULL) { /* desk clock: the big digits */
        s_hours_minutes = app_ui_find_label(screen, "15:47");
        s_seconds = app_ui_find_label(screen, ":25");
    } else { /* small header clock: two labels */
        lv_obj_t *header = app_ui_find_name(screen, "dc_clock_");
        s_hours_minutes = header == NULL ? NULL : lv_obj_get_child(header, 0);
        s_seconds = header == NULL ? NULL : lv_obj_get_child(header, 1);
    }
    s_shown_second = -1;
}

void app_clock_tick(void)
{
    struct tm now;
    bool known = svc_time_now(&now);
    int second = known ? now.tm_sec : 60;
    if (second == s_shown_second) {
        return;
    }
    s_shown_second = second;
    char hours_minutes[8] = "00:00"; /* the big font has digits and ':' only */
    char seconds[8] = ":--";
    char date[32] = "Time not set";
    if (known) {
        strftime(hours_minutes, sizeof(hours_minutes), "%H:%M", &now);
        strftime(seconds, sizeof(seconds), ":%S", &now);
        strftime(date, sizeof(date), "%A, %d %b %Y", &now);
    }
    app_ui_set_text(s_hours_minutes, hours_minutes);
    app_ui_set_text(s_seconds, seconds);
    app_ui_set_text(s_date, date);
}
