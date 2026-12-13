// #ifndef GBMS_DISPLAY_H
// #define GBMS_DISPLAY_H

#include <lvgl_input_device.h>
#define per(value) (float)((value)*100)
#define NUM_TOUCH_SCREENS 5

void display_func(void);
void touchpad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
bool touchpad_is_pressed(void);
void touchpad_get_xy(lv_coord_t * x, lv_coord_t * y);
// void create_touch_screens(void);
void update_screen(uint32_t idx);
void load_next_screen(void);
void load_prev_screen(void);

#include "../algorithms/soc/cc/coulombs_count.h"//cc
#include "../algorithms/soc/ekf/soc_lib.h"
#include "../algorithms/soh/ir_soh.h"            //soh
#include "../algorithms/sol/sol.h"               //sol
#include "../../../include/bq76952_drv_api.h"

void get_update_vals_touch(void);

// void _create_screens(void);
// void _display_func(void);
// void _get_update_vals_touch(void);

// #endif