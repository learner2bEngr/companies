//#include <zephyr.h>
#include <zephyr/kernel.h>
#include <stdbool.h>
#include <string.h>

#include "../../include/bq76952_drv_api.h"
#include "bq76952_drv_interface.h"
#include "bq76952_drv_utility.h"
#include "bq76952_register.h"


#define BQ76952_CELLBAL_STATUS_BYTES            (uint8_t)32
#define BQ76952_CELLTEMP_STATUS_BYTES           (uint8_t)32
#define BQ76952_CMD_THERMISTOR_TEMP_BASE   BQ76952_CMD_TEMP_CFETOFF

/********** Public APIs */


en_bq76952_retStatus_t gbms_bq76952_setconfig(st_bq76952_config_t *p_bq_config)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;

    retval  = bq76952_Enter_ConfigUpdateMode();
    if(retval)
    {
        return DRV_CONFIG_FAIL;
    }

    if(p_bq_config->p_basic_config != NULL)
    {
        retval = bq76952_setconfig_basic(p_bq_config->p_basic_config);
        if(retval)
        {
            printk("bq76952 basic config fail ...\n");
            bq76952_Exit_ConfigUpdateMode();
            return retval;
        }
    }

    if(p_bq_config->p_pin_config != NULL)
    {
        if(DRV_SUCCESS != bq76952_setconfig_pins(p_bq_config->p_pin_config))
        {
            printk("bq76952 pins config fail ...\n");
            bq76952_Exit_ConfigUpdateMode();
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_bq_config->p_protect_config != NULL)
    {
        if(DRV_SUCCESS != bq76952_setconfig_protections(p_bq_config->p_protect_config))
        {
            printk("bq76952 protections config fail ...\n");
            bq76952_Exit_ConfigUpdateMode();
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_bq_config->p_current_threshold != NULL)
    {
        if(DRV_SUCCESS != bq76952_setconfig_current_threshold(p_bq_config->p_current_threshold))
        {
            printk("bq76952 current thrs config fail ...\n");
            bq76952_Exit_ConfigUpdateMode();
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_bq_config->p_cellbal_config != NULL)
    {
        memcpy(&p_bq_config->p_cellbal_config->activeCells , &p_bq_config->p_basic_config->CellEnabled, 2);

        if(DRV_SUCCESS != bq76952_setconfig_cellbal(p_bq_config->p_cellbal_config))
        {
            printk("bq76952 cell bal config fail ...\n");
            bq76952_Exit_ConfigUpdateMode();
            return DRV_CONFIG_FAIL;
        }
    }

    retval = bq76952_Exit_ConfigUpdateMode();
    if(retval)
    {
        return DRV_CONFIG_FAIL;
    }

    retval = bq76952_write_bytes(BQ76952_CMD_ALARM_ENABLE, (uint8_t *)&bq_alarm.AlarmEnable, 2);
    if(retval)
    {
        return DRV_CONFIG_FAIL;
    }

    return DRV_SUCCESS;
}

en_bq76952_retStatus_t gbms_bq76952_getvoltage_cell(en_CellNumber_t cell_number, int16_t *p_cellvoltage)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;

    if(cell_number < CELL_1 || cell_number > CELL_16)
    {
        return DRV_INVALID_CELL;
    }

    if(!anyFaultTriggered)
    {
        k_mutex_lock(&aquisition_mutex, K_FOREVER);
        *p_cellvoltage = batteryStatus.cell_voltage[cell_number]; 
        k_mutex_unlock(&aquisition_mutex);
    }
    else{
        retval = DRV_FAULT;
    }
    
    return retval;
}

en_bq76952_retStatus_t gbms_bq76952_getvoltage_pack(int16_t *p_packvoltage)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;

    if(!anyFaultTriggered)
    {
        k_mutex_lock(&aquisition_mutex, K_MSEC(100));
        *p_packvoltage = batteryStatus.packpin_voltage; 
        k_mutex_unlock(&aquisition_mutex);
    }
    else{
        retval = DRV_FAULT;
    }
    
    return retval;
}

en_bq76952_retStatus_t gbms_bq76952_getvoltage_stack(int16_t *p_stackvoltage)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;

    if(!anyFaultTriggered)
    {
        k_mutex_lock(&aquisition_mutex, K_MSEC(100));
        *p_stackvoltage = batteryStatus.stack_voltage; 
        k_mutex_unlock(&aquisition_mutex);
    }
    else{
        retval = DRV_FAULT;
    }
    
    return retval;
}

en_bq76952_retStatus_t gbms_bq76952_getvoltage_ld(int16_t *p_LDvoltage)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;

    if(!anyFaultTriggered)
    {
        k_mutex_lock(&aquisition_mutex, K_MSEC(100));
        *p_LDvoltage = batteryStatus.LDpin_voltage; 
        k_mutex_unlock(&aquisition_mutex);
    }
    else{
        retval = DRV_FAULT;
    }
    
    return retval;
}

en_bq76952_retStatus_t gbms_bq76952_getcurrent(int16_t *p_current)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    if(!anyFaultTriggered)
    {
        k_mutex_lock(&aquisition_mutex, K_FOREVER);
        *p_current = batteryStatus.CC2_current; 
        k_mutex_unlock(&aquisition_mutex);
    }
    else{
        retval = DRV_FAULT;
    }
    
    return retval;
}

en_bq76952_retStatus_t gbms_bq76952_getcurrent_avg(int16_t *p_avg_currnet)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    if(!anyFaultTriggered)
    {
        k_mutex_lock(&aquisition_mutex, K_FOREVER);
        *p_avg_currnet = batteryStatus.CC3_current; 
        k_mutex_unlock(&aquisition_mutex);
    }
    else{
        retval = DRV_FAULT;
    }
    
    return retval;
}

en_bq76952_retStatus_t gbms_bq76952_gettemperature_internal(float *p_temperature)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    if(!anyFaultTriggered)
    {
        k_mutex_lock(&aquisition_mutex, K_FOREVER);
        *p_temperature = ((int16_t)batteryTemperature.Int_Temp * 0.1 ) - 273.15 ;
        k_mutex_unlock(&aquisition_mutex);
    }
    else{
        retval = DRV_FAULT;
    }
    
    return retval;
}

en_bq76952_retStatus_t gbms_bq76952_get_adccounts_cell_vi(en_CellNumber_t cell_number, st_VI_adcCounts_t *p_adcCounts_vi)
{
    //en_bq76952_retStatus_t retval = DRV_SUCCESS;

    k_mutex_lock(&aquisition_mutex, K_MSEC(100));
    p_adcCounts_vi->adcConts_volt = adcCounts_vi[cell_number].adcConts_volt;
    p_adcCounts_vi->adcCounts_current = adcCounts_vi[cell_number].adcCounts_current;
    k_mutex_unlock(&aquisition_mutex);

    return DRV_SUCCESS;
}

/***************** Cell Balancing APIs */



en_bq76952_retStatus_t gbms_bq76952_activate_cellbal(int16_t cellbal_volt_thr)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;

    retval = bq76952_subcmd_write_i2(BQ76952_SUBCMD_CB_SET_LVL, cellbal_volt_thr);
    if(retval)
    {
        return DRV_ACTIVATE_CBAL_FAIL;
    }

    // k_msleep(1);
    return DRV_SUCCESS;
}

/*********************************************************
 * If this api is called by application, then application
 * should call gbms_bq76952_SetConfig_CellBal() before calling 
 * gbms_bq76952_ActivateCellBal() api.
***********************************************************/
en_bq76952_retStatus_t gbms_bq76952_deactivate_cellbal(void)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    uint16_t activeCells = 0;

    retval = bq76952_subcmd_write_u2(BQ76952_SUBCMD_CB_ACTIVE_CELLS, activeCells);
    if(retval)
    {
        return DRV_DEACTIVATE_CBAL_FAIL;
    }
    return DRV_SUCCESS;
}


en_bq76952_retStatus_t gbms_getstatus_cellbal(st_bq76952_CellBalStatus_t *p_cellBalStatus)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    uint16_t cellBalDuration = 0;
    uint8_t cellBalSts[32] = {0};
    uint16_t activeCells = 0;
    uint16_t *ptr16bit;
    uint32_t temp32bit = 0;

    retval = bq76952_subcmd_read_u2(BQ76952_SUBCMD_CBSTATUS1, &cellBalDuration);
    if(retval)
    {
        return DRV_INVALID_DATA;
    }
    else{
        p_cellBalStatus->ContinuousCBal_Time = cellBalDuration;
    }

    retval = bq76952_subcmd_read_bytes(BQ76952_SUBCMD_CBSTATUS2, cellBalSts, BQ76952_CELLBAL_STATUS_BYTES);
    if(retval)
    {
        return DRV_INVALID_DATA;
    }
    else{
        for(uint8_t i=0; i<8; i++)
        {
            temp32bit = 0;
            for(uint8_t j = i*4; j < (i*4 + 4); j++)
            {
                temp32bit += cellBalSts[j] << 8;
            }
            p_cellBalStatus->Cell_Bal_AccumTime[i] = temp32bit;
        }
    }

    retval = bq76952_subcmd_read_bytes(BQ76952_SUBCMD_CBSTATUS3, cellBalSts, BQ76952_CELLBAL_STATUS_BYTES);
    if(retval)
    {
        return DRV_INVALID_DATA;
    }
    else{
        for(uint8_t i=0; i<8; i++)
        {
            temp32bit = 0;
            for(uint8_t j = i*4; j < (i*4 + 4); j++)
            {
                temp32bit += cellBalSts[j] << 8;
            }
            p_cellBalStatus->Cell_Bal_AccumTime[i+8] = temp32bit;
        }
    }

    retval = bq76952_subcmd_read_u2(BQ76952_SUBCMD_CB_ACTIVE_CELLS, &activeCells);
    if(retval)
    {
        return DRV_INVALID_DATA;
    }
    else{
        ptr16bit = (uint16_t *)&p_cellBalStatus->activeCells;
        *ptr16bit = activeCells;
    }

    return DRV_SUCCESS;
}

bool gbms_bq76952_is_cellbal_active(void)
{
    uint16_t activeCells = 0;

    bq76952_subcmd_read_u2(BQ76952_SUBCMD_CB_ACTIVE_CELLS, &activeCells);
    if(activeCells)
    {
        return true;
    }
    else{
        return false;
    }
}

/***************************************/

/*************** Temperatures *********/

en_bq76952_retStatus_t gbms_bq76952_gettemperature_thermistor(en_bq76952_Pin_t fromPin, float *p_temperature)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    uint8_t pinNum = (uint8_t)fromPin;
    uint8_t cmd = BQ76952_CMD_THERMISTOR_TEMP_BASE;
    int16_t temp = 0;

    retval = bq76952_direct_read_i2(cmd + pinNum*2, &temp);
    if(retval)
    {
        return DRV_INVALID_DATA;
    }
    else{
        *p_temperature = ((temp * 0.1) - 273.15);
    }

    return DRV_SUCCESS;
}

en_bq76952_retStatus_t gbms_bq76952_gettemperature_cell_FET(st_bq76952_CellFETTemp_t *p_cellFetTemp)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    int16_t temperature[16] = {0};

    retval = bq76952_subcmd_read_bytes(BQ76952_SUBCMD_DASTATUS5, (uint8_t *)temperature, BQ76952_CELLTEMP_STATUS_BYTES);
    if(retval)
    {
        return DRV_INVALID_DATA;
    }
    else{
        p_cellFetTemp->CellTemp = temperature[5];
        p_cellFetTemp->FETTemp = temperature[6];
        p_cellFetTemp->CellTemp_Max = temperature[6];
        p_cellFetTemp->CellTemp_Min = temperature[7];
        p_cellFetTemp->CellTemp_Avg = temperature[8];

        return DRV_SUCCESS;
    }
}

en_bq76952_retStatus_t gbms_bq76952_gettemp_adccounts_thermistor(st_bq76952_ADCCounts_Thermistor_t *p_adcCountsTherm)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    int32_t adcCountsTemp[8] = {0};

    retval = bq76952_subcmd_read_bytes(BQ76952_SUBCMD_DASTATUS6, (uint8_t *)adcCountsTemp, BQ76952_CELLTEMP_STATUS_BYTES);
    if(retval)
    {
        return DRV_INVALID_DATA;
    }
    else{
        p_adcCountsTherm->adcCounts_CFETOFF = adcCountsTemp[3];
        p_adcCountsTherm->adcCounts_DFETOFF = adcCountsTemp[4];
        p_adcCountsTherm->adcCounts_TS1 = adcCountsTemp[6];
        p_adcCountsTherm->adcCounts_TS2 = adcCountsTemp[7];
    }

    retval = bq76952_subcmd_read_bytes(BQ76952_SUBCMD_DASTATUS7, (uint8_t *)adcCountsTemp, BQ76952_CELLTEMP_STATUS_BYTES);
    if(retval)
    {
        return DRV_INVALID_DATA;
    }
    else{
        p_adcCountsTherm->adcCounts_TS3 = adcCountsTemp[0];
        p_adcCountsTherm->adcCounts_HDQ = adcCountsTemp[1];
        p_adcCountsTherm->adcCounts_DCHG = adcCountsTemp[2];
        p_adcCountsTherm->adcCounts_DDSG = adcCountsTemp[3];
    }

    return DRV_SUCCESS;
}
/***************************************/

/*en_bq76952_retStatus_t gbms_bq76952_Get_Volt_RawADCCounts_AllCells()
{

}

en_bq76952_retStatus_t gbms_bq76952_Get_Current_RawADCCounts()
{

}

en_bq76952_retStatus_t gbms_bq76952_Get_Volt_Current_Sync()
{

}*/

/********* End Public APIs */