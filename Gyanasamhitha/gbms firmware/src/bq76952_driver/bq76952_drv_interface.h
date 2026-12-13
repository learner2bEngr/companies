/*****************
 * 
*/

#ifndef GBMS_BQ76952_DRIVER_INTERFACE_H_ 
#define GBMS_BQ76952_DRIVER_INTERFACE_H_

#include <stdint.h>
#include <stdbool.h>

#include "../../zephyr/include/zephyr/drivers/gpio.h"
#include "../../include/bq76952_drv_api.h"
#include "bq76952_drv_utility.h"

/******** Private #define */
#define BQ76952_ALERTPIN_NODE DT_ALIAS(alertpin)

#define BQ76952_ADDRESS             (uint8_t)0x08
#define BQ76952_MAX_CELLS           (uint8_t)16

//#define AQUISITION_THR_STACK_SIZE   1024
//#define AQUISITION_THREAD_PRIORITY  5
//#define AQUISITION_THR_PERIOD_MS    10
#define AQUISITION_DATA_READY       (uint32_t)0x80000000
#define AQUISITION_CLEAR_DATAREADY  (uint32_t)0x7FFFFFFF
#define AQUISITION_DATA_BITS        (uint16_t)0xFFFF


/********** Driver Interface Enums */
typedef enum
{
    NORMAL = 0,
    SLEEP,
    DEEPSLEEP,
    SHUTDOWN,
    CONFIG_UPDATE
}en_OperatingMode_t;

typedef enum
{
    NOT_INITIALIZED = 0,
    FULLACCESS,
    UNSEALED,
    SEALED
}en_SecurityMode_t;
/*********** End Driver Interface Enums *********/


typedef struct
{
    uint16_t ControlStatus;
    uint16_t BatteryStatus;
    int16_t cell_voltage[16];
    int16_t stack_voltage;
    int16_t packpin_voltage;
    int16_t LDpin_voltage;
    int16_t CC2_current;
    int16_t CC3_current;
    uint8_t FETStatus;
}st_bq76952_Status_t;

typedef struct
{
    int16_t Int_Temp;
    int16_t CFETOFF_Temp;
    int16_t DFETOFF_Temp;
    int16_t TS1_Temp;
    int16_t TS2_Temp;
    int16_t TS3_Temp;
    int16_t HDQ_Temp;
    int16_t DCHG_Temp;
    int16_t DDSG_Temp;
}st_bq76952_Temp_t;

// typedef struct
// {
//     uint32_t rawADCConts_Volt[16];
//     uint32_t rawADCCounts_Current[16];
// }st_VoltCurrent_RawCounts_t;

typedef struct
{
    uint8_t SafetyAlert_A;
    uint8_t Safety_Status_A;
    uint8_t SafetyAlert_B;
    uint8_t Safety_Status_B;
    uint8_t SafetyAlert_C;
    uint8_t Safety_Status_C;
}st_bq76952_Safety_t;

typedef struct 
{
    uint8_t PF_Alert_A;
    uint8_t PF_Status_A;
    uint8_t PF_Alert_B;
    uint8_t PF_Status_B;
    uint8_t PF_Alert_C;
    uint8_t PF_Status_C;
    uint8_t PF_Alert_D;
    uint8_t PF_Status_D;
}st_bq76952_PF_t;

typedef struct 
{
    uint16_t AlarmStatus;
    uint16_t AlarmRawStatus;
    uint16_t AlarmEnable;  
}st_bq76952_Alarm_t;


/********* Extern variable */
extern const struct device *i2c2_dev;
extern const uint8_t slaveAddress;
extern bool anyFaultTriggered;
extern st_VI_adcCounts_t adcCounts_vi[16];
extern struct k_mutex aquisition_mutex;
extern st_bq76952_Status_t batteryStatus;
//extern st_BasicConfig_t basicConfig;
extern st_bq76952_Alarm_t bq_alarm;
extern uint16_t cellsEnabled;
extern st_bq76952_Temp_t batteryTemperature;

/********* End Extern variable */

/****** Function prototypes */

en_bq76952_retStatus_t bq76952_Driver_Init(uint16_t *p_dev_num);
void bq76952_DataAquisition(void *arg1, void *arg2, void *arg3);
void bq76952_Alert_CallBack(const struct device *dev, struct gpio_callback *cb,
		    uint32_t pins);
en_bq76952_retStatus_t bq76952_VoltCurrent_ADCCounts(void);
en_bq76952_retStatus_t bq76952_get_dastatus5(void);
en_bq76952_retStatus_t bq76952_Enter_ConfigUpdateMode(void);
en_bq76952_retStatus_t bq76952_Exit_ConfigUpdateMode(void);

en_bq76952_retStatus_t bq76952_setconfig_current_threshold(st_bq76952_Current_Thr_t *p_current_thr);
en_bq76952_retStatus_t bq76952_setconfig_protections(st_bq76952_protection_config_t *config_params);
en_bq76952_retStatus_t bq76952_setconfig_pins(st_bq76952_PinConfig_t *p_pinconfig);
en_bq76952_retStatus_t bq76952_setconfig_basic(st_BasicConfig_t *p_basicconfig);
en_bq76952_retStatus_t bq76952_setconfig_cellbal(st_bq76952_CellBalancing_t *p_cellBalConfig);
en_bq76952_retStatus_t bq76952_setconfig_protections_threshold_values(st_bq76952_prot_thresholds_t *config_values);

/****** End Function prototypes */

#endif /* GBMS_BQ76952_DRIVER_INTERFACE_H_ */