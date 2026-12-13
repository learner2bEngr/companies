#ifndef SOC_LIB_H
#define SOC_LIB_H

#include "ekf_init.h"
#include "ekf.h"
#include "ocv.h"
#include <time.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include "../../include/bq76952_drv_api.h"
#include "../cc/coulombs_count.h"
#include <zephyr/kernel.h>
// int soc_init();
// #define CELL_NUMBERS 14
extern float q_capacity; // Ah
extern float noise_std;
extern float c_p;
extern float r_p;
extern float r_int;
extern float r;
extern float SOC;
extern float ocv[16];
extern float ocv_from_soc;
extern float temp;
extern int16_t c_meas;
extern int16_t ekf_cell_voltage[16];
extern float ekf_pack_soc ;

extern float a[2][2];
extern float b[2][1];
extern float q[2][2];
extern float p[2][2 * 16];
extern float soc[2][16];
extern float time_step;
extern float ekf_soc[2][16]; // declare as unsigned int 32
extern en_bq76952_retStatus_t status;

int gbms_get_ekf_soc();
int gbms_ekf_soc_init();
void get_parameters(float soc, int16_t temp);

#endif