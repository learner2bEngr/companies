#include "ekf.h"

/**
 * predicts the soc by taking the parameters as assumption
 * @param  a[2][2] state transition model
 * @param  float b[2][1] state controll model
 * @param float q[2][2] process noise covariance matrix
 * @param float current  measured current
 * @param float soc[2][1]
 * @param float p[2][2]  state covariance
 * @returns void
 */

void ekf_predict(float a[2][2], float b[2][1], float q[2][2], float current, float soc[2][1], float p[2][2])
{

  // prediction SOC
  float x1[2][1] = {0};
  multiply_matrices_2_to_1(a, soc, x1, 2, 2, 2, 1); //?
  float x2[2][1] = {0};
  multiply_matrice_on_scalar_1dim(b, current, x2, 2, 1); //?
  add_matrices_to_one(x1, x2, soc, 2, 1);
  // Prediction P
  float x3[2][2] = {0};
  multiply_matrices2_to_2(a, p, x3, 2, 2, 2, 2);
  float A_T[2][2] = {0};
  transpose_matrix2_2(a, A_T, 2, 2);
  float x4[2][2] = {0};
  multiply_matrices2_to_2(x3, A_T, x4, 2, 2, 2, 2);
  // minusMatricesToTwo(x4,  Q, P,  2, 2);
  p[0][0] = x4[0][0] + q[0][0];
  p[0][1] = x4[0][1] + q[0][1];
  p[1][0] = x4[1][0] + q[1][0];
  p[1][1] = x4[1][1] + q[1][1];
}

/**
 * updates the soc by taking the parameters as assumption  which are calculated in the predict functio
 * @param float voltage  meaurement voltage
 * @param float r measurement noise covariance
 * @param float q_capacity  battery rated capacity
 * @param float soc[2][1]
 * @param float p[2][2]   state covariance
 * @returns void
 */
void ekf_update(float voltage, float r, float q_capacity, float soc[2][1], float p[2][2])
{

  float Hx = o_c_v(soc[0][0]) - soc[1][0];
  float HJacobian[1][2] = {{ocv_deriv((soc[0][0])), -1}};
  float x1[1][2] = {0};
  multiply_matrices2_to_2(HJacobian, p, x1, 1, 2, 2, 2);

  float HJacobian_T[2][1] = {0};
  transpose_matrix2_1(HJacobian, HJacobian_T, 1, 2);

  float x2[1][1] = {0};
  multiply_matrices_2_to_1(x1, HJacobian_T, x2, 1, 2, 2, 1);

  float s[1][1] = {0};
  s[0][0] = x2[0][0] + r;

  float x3[2][1] = {0};
  multiply_matrices_2_to_1(p, HJacobian_T, x3, 2, 2, 2, 1);
  float s_i[1][1] = {0};
  inverted_matrix2_1(s, s_i, 1, 1);
  float k[2][1] = {0};
  multiply_matrices1_to_1(x3, s_i, k, 2, 1, 2, 1);
  float y = voltage - Hx;
  float x4[2][1] = {0};
  multiply_matrice_on_scalar_1dim(k, y, x4, 2, 1);

  soc[0][0] = soc[0][0] + x4[0][0];
  soc[1][0] = soc[1][0] + x4[1][0];

  float KH[2][2] = {0};
  multiply_matrices_21_to_11(k, HJacobian, KH, 2, 1, 1, 2);
  float I_KH[2][2] = {0};
  float I_tmp[2][2] = {
      {1, 0},
      {0, 1}};

  I_KH[0][0] = I_tmp[0][0] - KH[0][0];
  I_KH[0][1] = I_tmp[0][1] - KH[0][1];
  I_KH[1][0] = I_tmp[1][0] - KH[1][0];
  I_KH[1][1] = I_tmp[1][1] - KH[1][1];

  float x5[2][2] = {0};
  multiply_matrices2_to_2(I_KH, p, x5, 2, 2, 2, 2);
  float I_KH_T[2][2] = {0};
  transpose_matrix2_2(I_KH, I_KH_T, 2, 2);
  float x6[2][2] = {0};
  multiply_matrices2_to_2(x5, I_KH_T, x6, 2, 2, 2, 2);

  float x7[2][1] = {0};
  multiply_matrice_on_scalar_1dim(k, r, x7, 2, 1);
  float K_T[1][2] = {0};
  transpose_matrix1_2(k, K_T, 2, 1);
  float x8[2][2] = {0};
  multiply_matrices_21_to_11(x7, K_T, x8, 2, 1, 1, 2);

  p[0][0] = x6[0][0] + x8[0][0];
  p[0][1] = x6[0][1] + x8[0][1];
  p[1][0] = x6[1][0] + x8[1][0];
  p[1][1] = x6[1][1] + x8[1][1];
}