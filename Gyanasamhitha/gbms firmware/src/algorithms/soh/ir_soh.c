
#include "ir_soh.h"

float r_eol = 0;
float r_initial = 0;
float r_present = 0;
float soh_m1[16] = {0};
float soh_m2[16] = {0};
int16_t i_measured = 0;
int16_t v_measured[16] = {0};
float voltage_in_volts_soh[16] = {0};
float current_in_amps_soh = 0;

/**
 * calculates the soh of the cells using internal resistance method
 * @param NULL
 * @returns void
 */
void gbms_get_soh()
{
   for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
   {
      status = gbms_bq76952_getvoltage_cell(cell_, &v_measured[cell_]);
      if (status == 2)
      {
         printf("\n %s:recieved a fault signal for %d cell \n",__func__, cell_);
      }

      else if (status == 4)
      {
         printf("\n %s:%d cell is invalid \n",__func__, cell_);
      }
      voltage_in_volts_soh[cell_] = (float)(v_measured[cell_]) / 1000.0f;
      status = gbms_bq76952_gettemperature_internal(&temp);
      if (status == 2)
      {
         printf("\n %s:recieved a fault signal  \n",__func__);
      }
      if (!status)
      {
      }
      get_parameters(coulombs_soc[cell_], temp);

      r_initial = r_int;
      status = gbms_bq76952_getcurrent(&i_measured);
      if (status == 2)
      {
         printf("\n %s:recieved a fault signal  \n",__func__);
      }
      current_in_amps_soh = (float)i_measured / 1000.0f;
      r_present = (ocv_from_soc - voltage_in_volts_soh[cell_]) / current_in_amps_soh;
      r_eol = (r_initial * 1.6);
      soh_m1[cell_] = ((r_eol - r_present) / (r_eol - r_initial));
      soh_m2[cell_] = (1 - (((r_present - r_initial) / r_initial)));

      if (soh_m2[cell_] > 100)
      {
         soh_m2[cell_] = 100;
      }
      }
   // printf("\n");
   // printf(" [SOH]:soh_method1 of cell[0] is %.3f \n", soh_m1[0]);
   // printf(" [SOH]:soh_method1 of cell[1] is %.3f \n", soh_m1[1]);
   // printf(" [SOH]:soh_method1 of cell[2] is %.3f \n", soh_m1[2]);
   // printf(" [SOH]:soh_method1 of cell[15] is %.3f \n", soh_m1[15]);
   // printf("\n");
   // printf(" [SOH]:soh_method2 of cell[0]] is %.3f \n", soh_m2[0]);
   // printf(" [SOH]:soh_method2 of cell[1]] is %.3f \n", soh_m2[1]);
   // printf(" [SOH]:soh_method2 of cell[2]] is %.3f \n", soh_m2[2]);
   // printf(" [SOH]:soh_method2 of cell[15]] is %.3f \n", soh_m2[15]);
   // printf("\n");
}