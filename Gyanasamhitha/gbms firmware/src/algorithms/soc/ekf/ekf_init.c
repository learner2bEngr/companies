
/******************************************************************************/
/*                                INCLUDE FILES	                              */
/******************************************************************************/
#include "ekf_init.h"
#include <stdio.h>
/**
* initializing the ekf  parameters
* @param soc
* @param time_step array
* @param time_step
* @param c_p poarised capacitience
* @param r_p  polarised resistance
* @param q_capacity battery rated capcity
* @param noise_std noise
* @param a[2][2]  state transition model
* @param b[2][1]  state control model
* @param r        measurement noise covariance
* @param p[2][2]  state covariance
* @param q[2][2]  process noise covariance matrix

* @returns void
*/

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
    float q[2][2])
{

  float exp_coef = pow(M_E, -(time_step / (c_p * r_p)));
  // state transition model
  a[0][0] = 1;
  a[0][1] = 0;
  a[1][0] = 0;
  a[1][1] = exp_coef;

  b[0][0] = -time_step / (q_capacity * 60.f * 60.f);
  b[1][0] = r_p * (1 - exp_coef);


  float noise_variance = pow(noise_std, 2);
  // measurement noise
  r = noise_variance;
  // state covariance
  p[0][0] = r;
  p[0][1] = 0;
  p[1][0] = 0;
  p[1][1] = r;

  // process noise covariance matrix
  q[0][0] = r / 50.f;
  q[0][1] = 0;
  q[1][0] = 0;
  q[1][1] = r / 50.f;

}

void ekf_parameter_update(
    float time_step,
    float c_p,
    float r_p,
    float q_capacity,
    float a[2][2],
    float b[2][1]
   )

{
  float exp_coef = pow(M_E, -(time_step / (c_p * r_p)));
  // state transition model
  a[0][0] = 1;
  a[0][1] = 0;
  a[1][0] = 0;
  a[1][1] = exp_coef;

  b[0][0] = -time_step / (q_capacity * 60.f * 60.f);
  b[1][0] = r_p * (1 - exp_coef);
}