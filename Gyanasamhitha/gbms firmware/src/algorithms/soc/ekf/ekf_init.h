
#ifndef EKF_INIT_H
#define EKF_INIT_H

#include <math.h>
# define M_E 2.7182818284590452354


void ekf_init(
        float time_step,
        float c_p,
        float r_p,
        float q_capacity,
        float noise_std,
        float a[2][2],
        float b[2][1],
        float r,
        float p[2][2],
        float q[2][2]
);

void ekf_parameter_update(
    float time_step,
    float c_p,
    float r_p,
    float q_capacity,
    float a[2][2],
    float b[2][1]
   );
#endif