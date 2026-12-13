#ifndef SoL_H
#define SoL_H

#include "ekf/soc_lib.h"
#include "ir_soh.h"
#include <math.h>
#include <stdio.h>
#include "../../include/bq76952_drv_api.h"
#include "cc/coulombs_count.h"
#include <zephyr/kernel.h>
extern float average_dod[16];
extern float cc_dod[16];
extern float dod_start[16];
extern en_bq76952_retStatus_t status;
extern int charging; // initialize with the charge indication bit or rigister
extern float sol[16];
extern float latest_capacity;
extern float rated_capacity; // mAh
extern int16_t discharge_rate;
extern float no_of_cycles_left;
void gbms_get_sol();
void calculate_depth_of_discharge();
#endif