
#include "sol.h"

#define CHARGING 50
#define DISCHARGING -50
float average_dod[16] = {0};
float cc_dod[16] = {0}, dod_start[16] = {0};
int charging, discharge; // initialize with the charge indication bit or rigister
float sol[16] = {0};
float latest_capacity = 0;
float rated_capacity = 2.6; // Ah
int16_t discharge_rate = 0;
float discharge_rate_in_amps = 0;
float no_of_cycles_left = 0;
int16_t current_meas_ma = 0;

#if 1
void calculate_depth_of_discharge()
{
    while (1)
    {
        status = gbms_bq76952_getcurrent(&current_meas_ma);
        if (status == 2)
        {
            printf("\n %s:recieved a fault signal  \n",__func__);
        }
        // if (charging)
        if (current_meas_ma > CHARGING)
        {
            for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
            {

                cc_dod[cell_] = dod_start[cell_] - coulombs_soc[cell_];
                average_dod[cell_] = (average_dod[cell_] + cc_dod[cell_]) / 2;
                //  printf("\n **************************************************  hello in the dod sol ************************************************** \n");
            }
        }
        else if (current_meas_ma < DISCHARGING)
        {
            for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
            {
                gbms_get_coulombs_soc();
              
                dod_start[cell_] = prevsoc[cell_];
            }
        }
          k_msleep(1000);

    }
}
#endif
/**
 * calculates the sol based on soh capacity and average depth of discharge
 * @param NULL
 * @returns void
 */

void gbms_get_sol()
{
    for (en_CellNumber_t cell_ = CELL_1; cell_ < CELL_16 + 1; cell_++)
    {
        status = gbms_bq76952_getcurrent(&discharge_rate);
        if (status == 2)
        {
            printf("\n %s:recieved a fault signal  \n",__func__);
        }
        discharge_rate_in_amps = (float)discharge_rate / 1000.0f;
        average_dod[cell_] = 0.9;
        latest_capacity = rated_capacity * (soh_m2[cell_] / 100.0f);
        sol[cell_] = latest_capacity / ((discharge_rate_in_amps) * (average_dod[cell_]));
    }

    // printf("\n");
    // printf("[SOL]: sol for the cell[0]  is %.5f \n", sol[0]);
    // printf("[SOL]: sol for the cell[1]  is %.5f \n", sol[1]);
    // printf("[SOL]: sol for the cell[2]  is %.5f \n", sol[2]);
    // printf("[SOL]: sol for the cell[15] is %.5f \n", sol[15]);
    // printf("\n");
    return;
}