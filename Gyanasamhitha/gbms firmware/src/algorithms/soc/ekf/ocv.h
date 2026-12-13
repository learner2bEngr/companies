#ifndef OCV_H
#define OCV_H

#include <math.h>
#include <stdio.h>

float ocv_deriv(float soc);
float o_c_v(float soc) ;
float ocv_get_soc_by_voltage(int16_t voltage);

#endif