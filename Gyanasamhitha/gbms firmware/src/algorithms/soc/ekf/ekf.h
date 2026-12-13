#ifndef EKF_H // If EXAMPLE_H is not defined
#define EKF_H // Define EXAMPLE_H
#include "matrix_operators.h"
#include "ocv.h"
void ekf_update(float voltage, float r, float q_capacity, float soc[2][1], float p[2][2]);
void ekf_predict(float a[2][2], float b[2][1], float q[2][2], float current, float soc[2][1], float p[2][2]);

#endif // EXAMPLE_H