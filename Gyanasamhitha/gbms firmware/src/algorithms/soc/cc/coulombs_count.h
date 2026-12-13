#ifndef COLUMB_COUNT_H // If EXAMPLE_H is not defined
#define COLUMB_COUNT_H

#include <stdio.h>
#include <stdlib.h>
#include "../../include/bq76952_drv_api.h"
#include "ekf/ocv.h"
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#define TIME_DURATION 5 // seconds
// #define BATTERY_CAPACITY 3000 // Ah
#define BATTERY_CAPACITY 2600 // mAh

extern float prevsoc[16]; // initial
extern float coulombs_soc[16];
extern int16_t battery_current;
extern en_bq76952_retStatus_t status;
extern float deltasoc;
extern float coulombs_pack_soc;
void gbms_get_coulombs_soc();
void gbms_coulombs_init();

#endif