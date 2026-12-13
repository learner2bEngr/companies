#ifndef IR_SoH_H
#define IR_SoH_H

#include <stdio.h>
#include "ekf/soc_lib.h"
#include "ekf/ocv.h"
#include "cc/coulombs_count.h"
#include <math.h>
#include "../../include/bq76952_drv_api.h"
#include <zephyr/kernel.h>
extern float r_eol;
extern float r_initial;
extern float r_present;
extern float soh_m1[16];
extern float soh_m2[16];
void gbms_get_soh(void);
extern en_bq76952_retStatus_t status;

#endif