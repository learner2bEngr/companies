
#include "coulombs_count.h"

en_bq76952_retStatus_t status;
float prevsoc[16] = {0}; // initial
float coulombs_soc[16] = {0};
int16_t battery_current = 0;
int16_t cell_voltage[16] = {0};
float deltasoc = 0;
float coulombs_pack_soc = 0;

/**
 * calculation of the soc using the  coulombs counting method
 *
 * @param NULL
 * @returns void
 */

void gbms_coulombs_init()
{
    for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
    {
        status = gbms_bq76952_getvoltage_cell(cell_, &cell_voltage[cell_]);
        if (status == 2)
        {
            printf("\n %s:recieved a fault signal for %d cell \n",__func__, cell_);
        }

        else if (status == 4)
        {
            printf("\n%s: %d cell is invalid \n",__func__ ,cell_);
        }
        prevsoc[cell_] = ocv_get_soc_by_voltage(cell_voltage[cell_]);
    }
}

/**
 * calculation of the soc using the  coulombs counting method
 *
 * @param NULL
 * @returns void
 */
void gbms_get_coulombs_soc()
{
    float current_in_milli_amps = 0;
    // float time_in_sec = 0;
    float time_in_milli_hrs = 0;
    float voltage_in_volts[16] = {0};
    for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
    {

        time_in_milli_hrs = (float)(TIME_DURATION) / (3600.0f); // milli Hours
        status = gbms_bq76952_getcurrent(&battery_current);

        if (status == 2)
        {
             printf("\n %s:recieved a fault signal for %d cell \n",__func__, cell_);
        }

        status = gbms_bq76952_getvoltage_cell(cell_, &cell_voltage[cell_]);
        if (status == 2)
        {
             printf("\n %s:recieved a fault signal for %d cell \n",__func__, cell_);
        }

        else if (status == 4)
        {
            printf("\n %s:*********************%d cell is invalid****************** \n",__func__, cell_);
        }
        current_in_milli_amps = (float)battery_current;
        voltage_in_volts[cell_] = (float)cell_voltage[cell_] / 1000.0f;
        deltasoc = (current_in_milli_amps * time_in_milli_hrs) / (float)BATTERY_CAPACITY;
#if 0
   if(charging)
   {
         finalSoC = prevSoC + deltaSoC;

   }
   else
   {
        finalSoC = prevSoC - deltaSoC;

   }
#endif
        coulombs_soc[cell_] = prevsoc[cell_] + deltasoc;
        // Limit SOC to 0-100% range
        coulombs_soc[cell_] = coulombs_soc[cell_] > 1.0f ? 1.0f : coulombs_soc[cell_];
        coulombs_soc[cell_] = coulombs_soc[cell_] < 0.0f ? 0.0f : coulombs_soc[cell_];
        prevsoc[cell_] = coulombs_soc[cell_];
        if (cell_ == 15)
        {
            for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
                coulombs_pack_soc += coulombs_soc[cell_];
            if (cell_ == 15)
            {
                coulombs_pack_soc = coulombs_pack_soc / 16;
            }
        }
    }
    // printf("\n %f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f \n", current_in_milli_amps, prevsoc[0] * 100, voltage_in_volts[0], prevsoc[1] * 100, voltage_in_volts[1], prevsoc[2] * 100, voltage_in_volts[2], prevsoc[15] * 100, voltage_in_volts[15]);
    // printf("\n");
    // printf("\n current_in_milli_amps = %.3f \n ", current_in_milli_amps);
    // printf("\n Coulombs soc for cell[0]  = %.3f and voltage[0]  = %.3f ", prevsoc[0] * 100, voltage_in_volts[0]);
    // printf("\n Coulombs soc for cell[1]  = %.3f and voltage[1]  = %.3f ", prevsoc[1] * 100, voltage_in_volts[1]);
    // printf("\n Coulombs soc for cell[2]  = %.3f and voltage[2]  = %.3f ", prevsoc[2] * 100, voltage_in_volts[2]);
    // printf("\n Coulombs soc for cell[15] = %.3f and voltage[15] = %.3f ", prevsoc[15] * 100, voltage_in_volts[15]);
    // printf("\n");
    // printf("\n ******************Coulombs PACK SOC is %.3f%% ****************\n", coulombs_pack_soc*100);
    return;
}
