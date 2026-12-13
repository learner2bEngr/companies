

#include "soc_lib.h"

uint16_t ret = 0;
float q_capacity = 2.6; // 2600; // Ah
float noise_std = 0.015;
float c_p = 0;
float r_p = 0;
float r_int = 0;
float r = 0;
float SOC = 0;
float measured_voltage_in_volts[16] = {0};
float ocv_from_soc = 0;
float temp;
int16_t c_meas;
float current_in_amps = 0;
int16_t ekf_cell_voltage[16] = {0};
float ekf_pack_soc = 0;

float a[2][2] = {0};
float b[2][1] = {0};
float q[2][2] = {0};
float p[2][2 * 16] = {0};
float soc[2][16] = {0};
float time_step = 5; // declare as unsigned int 32
float ekf_soc[2][16] = {0};

typedef enum temp_s
{
  tmp_0 = 0,
  tmp_10 = 10,
  tmp_25 = 25,
  tmp_40 = 40,

} temp_t;
float volt[10] = {3.3, 3.4, 3.5, 3.6, 3.7, 3.8, 3.9, 4.0, 4.1, 4.2};
float temp_0[10][5] =
    {
        {100, 0.06649317, 0.0845767, 117.0534, 4.16725},
        {95, 0.05644005, 0.0696414, 142.15664, 4.09258},
        {90, 0.04907932, 0.0601987, 164.45529, 4.071},
        {80, 0.0426216, 0.0527846, 187.5544, 3.99346},
        {70, 0.04144202, 0.0509754, 194.21099, 3.89165},
        {20, 0.04087888, 0.0492312, 201.09165, 3.78006},
        {15, 0.04070561, 0.0485128, 204.0696, 3.67572},
        {10, 0.04104216, 0.0486827, 203.35724, 3.60762},
        {5, 0.04323139, 0.0514884, 192.27604, 3.48962},
        {0, 0.05457405, 0.0708649, 139.70232, 3.27875}};
float temp_10[11][5] =
    {
        {100, 0.042847435, 0.056619734, 174.8506982, 4.17602},
        {95, 0.036272504, 0.046607097, 212.414001, 4.10033},
        {90, 0.031622449, 0.041542084, 238.3125498, 4.07808},
        {80, 0.028307387, 0.037900714, 261.2088013, 4.00998},
        {70, 0.027665762, 0.03656227, 270.7709312, 3.91053},
        {20, 0.027313903, 0.034527009, 286.7320511, 3.80366},
        {15, 0.026906851, 0.034208691, 289.4001412, 3.70067},
        {10, 0.026965494, 0.033911765, 291.9340867, 3.62717},
        {5, 0.027603669, 0.034696039, 285.335166, 3.52013},
        {2.5, 0.030508229, 0.040394772, 245.0812211, 3.37517},
        {0, 0.034868519, 0.048575098, 203.8081313, 3.21925}};
float temp_25[22][5] =
    {
        {1, 0.029904016, 0.002863221, 3457.64407, 4.17214},
        {0.95, 0.005829652, 0.004151671, 2384.582117, 4.10033},
        {0.90, 0.024011107, 0.004318137, 2293.350025, 4.07774},
        {0.85, 0.02549, 0.004123, 2406.791, 4.0378},
        {0.80, 0.026986859, 0.003928606, 2520.232425, 3.99801},
        {0.75, 0.0267, 0.00448, 2240.35, 3.94955},
        {0.70, 0.026425498, 0.005051346, 1960.467599, 3.90109},
        {0.65, 0.02633, 0.004839, 2092.634, 3.8886},
        {0.60, 0.02623, 0.004627, 2224.801, 3.8761},
        {0.55, 0.026142, 0.004415, 2356.969, 3.8637},
        {0.50, 0.026047, 0.004203, 2489.136, 3.85126},
        {0.45, 0.02595, 0.003991, 2621.303, 3.8388},
        {0.40, 0.025859, 0.003779, 2753.47, 3.82635},
        {0.35, 0.02576, 0.003566, 2885.637, 3.8139},
        {0.30, 0.02567, 0.003354, 3017.805, 3.80144},
        {0.25, 0.02557589, 0.003142885, 3149.972352, 3.78899},
        {0.20, 0.011546106, 0.00375881, 2634.078176, 3.68954},
        {0.15, 0.011602705, 0.008193474, 1208.644853, 3.63796},
        {0.10, 0.011769171, 0.003199483, 3094.249636, 3.50378},
        {0.05, 0.029108306, 0.010926851, 906.0249543, 3.38646},
        {0.025, 0.013616948, 0.006342368, 1561.088851, 3.24588},
        {0.0, 0.033062112, 0.006782739, 1460.029548, 3.07394}};

float temp_40[11][5] =
    {{100, 0.046917958, 0.056619733, 174.850698, 4.17079},
     {95, 0.038076643, 0.046607097, 212.414001, 4.10185},
     {90, 0.032902249, 0.041542084, 238.312549, 4.08128},
     {80, 0.029293971, 0.037900713, 261.208801, 4.00189},
     {70, 0.028593703, 0.03656227, 270.770931, 3.9048},
     {20, 0.028186651, 0.034527008, 286.732051, 3.79051},
     {15, 0.027838242, 0.03420869, 289.400141, 3.69274},
     {10, 0.027838242, 0.033911764, 291.934086, 3.61032},
     {5, 0.028593703, 0.034696038, 285.335166, 3.49889},
     {2.5, 0.031846672, 0.040394771, 245.081221, 3.34938},
     {0, 0.036614014, 0.048575098, 203.808131, 3.18115}};

/**
 * calculating hppc parameters
 * @param soc
 * @param temp array
 * @param length of array
 * @returns updates the r_p, c_p, ocv, r_int
 */

void parameters(float soc, float ptr[][5], int l)
{
  uint8_t i;
  for (i = 0; i < l; i++)
  {
    if (*(*(ptr + i) + 0) == soc)
    {

      r_int = *(*(ptr + i) + 1);
      r_p = *(*(ptr + i) + 2);
      c_p = *(*(ptr + i) + 3);
      ocv_from_soc = (*(*(ptr + i) + 4));
      break;
    }
  }
}

/**
 * calculating hppc parameters
 * @param soc
 * @param temp
 * @returns updates the r_p, c_p, ocv, r_int
 */
void get_parameters(float soc, int16_t temp)
{

  temp = 25;
  if (soc >= 0.97 && soc <= 1.0)
  {
    soc = 1.0;
  }
  else if (soc >= 0.93 && soc < 0.97)
  {
    soc = 0.95;
  }
  else if (soc >= 0.87 && soc < 0.93)
  {
    soc = 0.90;
  }
  else if (soc >= 0.83 && soc < 0.87)
  {
    soc = 0.85;
  }
  else if (soc >= 0.77 && soc < 0.83)
  {
    soc = 0.80;
  }
  else if (soc >= 0.73 && soc < 0.77)
  {
    soc = 0.75;
  }
  //
  else if (soc >= 0.67 && soc < 0.73)
  {
    soc = 0.70;
  }
  else if (soc >= 0.63 && soc < 0.67)
  {
    soc = 0.65;
  }
  else if (soc >= 0.57 && soc < 0.63)
  {
    soc = 0.60;
  }
  else if (soc >= 0.53 && soc < 0.57)
  {
    soc = 0.55;
  }
  else if (soc >= 0.47 && soc < 0.53)
  {
    soc = 0.50;
  }
  else if (soc >= 0.43 && soc < 0.47)
  {
    soc = 0.45;
  }
  else if (soc >= 0.37 && soc < 0.43)
  {
    soc = 0.40;
  }
  else if (soc >= 0.33 && soc < 0.37)
  {
    soc = 0.35;
  }
  else if (soc >= 0.27 && soc < 0.33)
  {
    soc = 0.30;
  }
  else if (soc >= 0.23 && soc < 0.27)
  {
    soc = 0.25;
  }
  //
  else if (soc >= 0.18 && soc < 0.23)
  {
    soc = 0.20;
  }
  else if (soc >= 0.14 && soc < 0.18)
  {
    soc = 0.15;
  }
  else if (soc >= 0.07 && soc < 0.14)
  {
    soc = 0.10;
  }
  else if (soc >= 0.04 && soc < 0.07)
  {
    soc = 0.05;
  }
  else if (soc >= 0.02 && soc < 0.04)
  {
    soc = 0.025;
  }
  else if (soc >= 0 && soc < 0.025)
  {
    soc = 0;
  }
  switch (temp)
  {
  case tmp_0:
    parameters(soc, temp_0, 10);
    break;
  case tmp_10:
    parameters(soc, temp_10, 11);
    break;
  case tmp_25:
    parameters(soc, temp_25, 22);
    break;
  case tmp_40:
    parameters(soc, temp_40, 11);
    break;
  }
}

/**
 * initializes  the default paramereters required for calculating the ekf soc
 *
 * @param NULL
 * @returns void
 */
int gbms_ekf_soc_init()
{
  float cell_P[2][2] = {0};
  for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
  {
    status = gbms_bq76952_getcurrent(&c_meas);

    if (status == 2)
    {
      printf("\n %s:recieved a fault signal  \n",__func__);
    }

    current_in_amps = (float)c_meas / 1000.0f;

    ekf_soc[0][cell_] = prevsoc[cell_]; // initial soc from coulombs
    ekf_soc[1][cell_] = 0;
    status = gbms_bq76952_gettemperature_internal(&temp);
    if (status == 2)
    {
      printf("\n %s:recieved a fault signal  \n",__func__);
    }
    get_parameters(ekf_soc[0][cell_], (int16_t)temp);
    ekf_init(time_step, c_p, r_p, q_capacity, noise_std, a, b, r, cell_P, q);
    p[0][cell_ * 2] = cell_P[0][0];
    p[0][cell_ * 2 + 1] = cell_P[0][1];
    p[1][cell_ * 2] = cell_P[1][0];
    p[1][cell_ * 2 + 1] = cell_P[1][1];
  }
  return 0;
}

/**
 * calculates the soc by ekf algorithm
 *
 * @param NULL
 * @returns void
 */

int gbms_get_ekf_soc()
{
  for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
  {
    status = gbms_bq76952_getvoltage_cell(cell_, &ekf_cell_voltage[cell_]);
    if (status == 2)
    {
      printf("\n %s:recieved a fault signal for %d cell \n", __func__,cell_);
    }

    else if (status == 4)
    {
      printf("\n %s:%d cell is invalid \n", __func__,cell_);
    }
    measured_voltage_in_volts[cell_] = (float)ekf_cell_voltage[cell_] / 1000.0f;

    status = gbms_bq76952_getcurrent(&c_meas);
    if (status == 2)
    {
      printf("\n %s:recieved a fault signal  \n",__func__);
    }
    current_in_amps = (float)c_meas / 1000.0f;
    if (!status)
    {
    }
    // Edge conditions
    if (measured_voltage_in_volts[cell_] > (4.2 + 0.015))
    {
      ekf_soc[0][cell_] = 1;
    }
    else if (measured_voltage_in_volts[cell_] < (3.2 - 0.015))
    {
      ekf_soc[0][cell_] = 0;
    }
    else
    {
      // main EKF algorithms
      float cell_P[2][2] = {0};
      float cell_soc[2][1] = {0};

      cell_P[0][0] = p[0][cell_ * 2];
      cell_P[0][1] = p[0][cell_ * 2 + 1];
      cell_P[1][0] = p[1][cell_ * 2];
      cell_P[1][1] = p[1][cell_ * 2 + 1];

      cell_soc[0][0] = ekf_soc[0][cell_];
      cell_soc[1][0] = ekf_soc[1][cell_];

      status = gbms_bq76952_gettemperature_internal(&temp);
      if (status == 2)
      {
        printf("\n %s:recieved a fault signal  \n",__func__);
      }
      get_parameters(ekf_soc[0][cell_], (int16_t)temp); // initialilize with the battery internal parameters from HPPC LOOKUP table
      ekf_parameter_update(time_step, c_p, r_p, q_capacity, a, b);
      ekf_predict(a, b, q, current_in_amps, cell_soc, cell_P);
      ekf_update(measured_voltage_in_volts[cell_] + r_int * current_in_amps, 0.015 * 0.015, q_capacity, cell_soc, cell_P);

      p[0][cell_ * 2] = cell_P[0][0];
      p[0][cell_ * 2 + 1] = cell_P[0][1];
      p[1][cell_ * 2] = cell_P[1][0];
      p[1][cell_ * 2 + 1] = cell_P[1][1];

      ekf_soc[0][cell_] = cell_soc[0][0];
      ekf_soc[1][cell_] = cell_soc[1][0];
    }
    // control law
    if (ekf_soc[0][cell_] > 1)
    {
      ekf_soc[0][cell_] = 1;
    }
    else if (ekf_soc[0][cell_] < 0)
    {
      ekf_soc[0][cell_] = 0;
    }
     if (cell_ == 15)
        {
            for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
                 ekf_pack_soc +=  ekf_soc[0][cell_];
            if (cell_ == 15)
            {
               ekf_pack_soc = ekf_pack_soc / 16;
            }
        }
  }

  // printf("\n");
  // printf("ekf_soc for cell[0]  is %.3f and voltage[0]  is %.3f \n", ekf_soc[0][0] * 100, measured_voltage_in_volts[0]);
  // printf("ekf_soc for cell[1]  is %.3f and voltage[1]  is %.3f \n", ekf_soc[0][1] * 100, measured_voltage_in_volts[1]);
  // printf("ekf_soc for cell[2]  is %.3f and voltage[2]  is %.3f \n", ekf_soc[0][2] * 100, measured_voltage_in_volts[2]);
  // printf("ekf_soc for cell[15] is %.3f and voltage[15] is %.3f \n", ekf_soc[0][15] * 100, measured_voltage_in_volts[15]);
  // printf(" \n **********************************end******************************************************* %s  \n", __func__);
  return 0;
}
