/*****************
 * 
*/

#ifndef GBMS_BQ76952_DRIVER_API_H_ 
#define GBMS_BQ76952_DRIVER_API_H_

#include <stdint.h>
#include <stdbool.h>

/********* App Enums */

typedef enum
{
    CELL_1 = 0,
    CELL_2,
    CELL_3,
    CELL_4,
    CELL_5,
    CELL_6,
    CELL_7,
    CELL_8,
    CELL_9,
    CELL_10,
    CELL_11,
    CELL_12,
    CELL_13,
    CELL_14,
    CELL_15,
    CELL_16
}en_CellNumber_t;

typedef enum
{
    DRV_SUCCESS = 0,
    DRV_INIT_FAIL,
    DRV_FAULT,
    DRV_INVALID_DATA,
    DRV_INVALID_CELL,
    DRV_COMM_ERROR,
    DRV_CONFIG_FAIL,
    DRV_ACTIVATE_CBAL_FAIL,
    DRV_DEACTIVATE_CBAL_FAIL,
    DRV_INVALID_CC3_SAMPLES,
    DRV_I2CDEV_NOTREADY
}en_bq76952_retStatus_t;

typedef enum
{
    CFETOFF_Pin = 0,
    DFETOFF_Pin,
    TS1_Pin = 3,
    TS2_Pin,
    TS3_Pin,
    HDQ_Pin,
    DCHG_Pin,
    DDSG_Pin
}en_bq76952_Pin_t;

/********* End App Enums*/

/********* App structures */
typedef struct
{
    uint16_t Cell_1:1;
    uint16_t Cell_2:1;
    uint16_t Cell_3:1;
    uint16_t Cell_4:1;
    uint16_t Cell_5:1;
    uint16_t Cell_6:1;
    uint16_t Cell_7:1;
    uint16_t Cell_8:1;
    uint16_t Cell_9:1;
    uint16_t Cell_10:1;
    uint16_t Cell_11:1;
    uint16_t Cell_12:1;
    uint16_t Cell_13:1;
    uint16_t Cell_14:1;
    uint16_t Cell_15:1;
    uint16_t Cell_16:1;
}st_CellEnabled_t;


typedef struct
{
    uint16_t CCConvSpeed_Slp:2;
    uint16_t ADCScanLoopSpeed_Normal:2;
    uint16_t ADCScanLoopSpeed_CBal:2;
    uint16_t ADCConvSpeed:1;
    uint16_t enterShutDn_OT:1;
    uint16_t enable_SlpMode:1;
    uint16_t enableLFO_DeepSlp:1;
    uint16_t regEn_DeepSlp:1;
    uint16_t exitDeepSlp:1;
    uint16_t shut_TS2:1;
    uint16_t dslpToShtDn_En:1;
}st_bq76952_PowerConfig_t;

typedef struct
{
    /****************************************************************
     * 0 = Decimilliamp (0.1 mA) units are selected for user-amps.
     * 1 = Milliamp (1 mA) units are selected for user-amps.
     * 2 = Centiamp (10 mA) units are selected for user-amps.
     * 3 = Deciamp (100 mA) units are selected for user-amps.
    *****************************************************************/
    uint8_t UserAmps:2;
    uint8_t UserVolts:1;

    /**** Below 2 bits are used to configure the internal
     * temperature used as either cell temp or FET temp 
     * 0 - Neither used as Cell temp nor used as FET temp
     * 1 - Used as Cell temp
     * 2 - this condition not allowed
     * 3 - Used as FET temp
    *************************************************/

    uint8_t Cell_FET_Temp:2;             
    uint8_t RSVD:3;
    uint8_t num_CellsUsed;
    uint8_t num_cc3_samples;
    int16_t cell_interconnect_res[16];
    st_CellEnabled_t CellEnabled;
}st_BasicConfig_t;

typedef struct
{
    int16_t min_blow_fuse_voltage;
    uint8_t fuse_blow_timeout; 
}st_bq76952_FuseConfig_t;

typedef struct
{
    uint8_t REG1_EN:1;          // 1 - REG1 Enable, 0 - REG1 Disable
    uint8_t REG1_Volt:3;        // Voltage level on REG1. 0–3 = 1.8 V, 4 = 2.5 V, 5 = 3 V, 6 = 3.3 V, 7 = 5 V
    uint8_t REG2_EN:1;          // 1 - REG2 Enable, 0 - REG2 Disable
    uint8_t REG2_Volt:3;        // Voltage level on REG2. 0–3 = 1.8 V, 4 = 2.5 V, 5 = 3 V, 6 = 3.3 V, 7 = 5 V
    uint8_t ToggleTime:4;
    uint8_t ToggleOptions:2;
    uint8_t Reserved:2;
}st_bq76952_RegulatorConfig_t;

typedef struct
{
    uint8_t Pin_Function:2;
    uint8_t Pin_Options:6;
}st_bq76952_pin_t;

typedef struct
{
    st_bq76952_pin_t *p_pin_cfetoff;
    st_bq76952_pin_t *p_pin_dfetoff;
    st_bq76952_pin_t *p_pin_ts1;
    st_bq76952_pin_t *p_pin_ts2;
    st_bq76952_pin_t *p_pin_ts3;
    st_bq76952_pin_t *p_pin_hdq;
    st_bq76952_pin_t *p_pin_dchg;
    st_bq76952_pin_t *p_pin_ddsg;
}st_bq76952_PinConfig_t;

typedef struct {
 
    uint8_t RSVD_1:2;
    uint8_t CUV:1;   // Cell UnderVoltage protection    
    uint8_t COV:1;   // Cell OverVoltage protection
    uint8_t OCC:1;   // Overcurrent in charge protevtion
    uint8_t OCD1:1;  // Overcurrent Discharge protectin 1st tier
    uint8_t OCD2:1;  // Overcurrent Discharge protectin 2st tier
    uint8_t SCD:1;   // Short Circuit in Discharge Protection
 
    uint8_t UTC:1;   // Undertemperature in Charge
    uint8_t UTD:1;   // Undertemperature in Discharge
    uint8_t UTINT:1; // Internal Undertemperature
    uint8_t RSVD_2:1;
    uint8_t OTC:1;   // Overtemperature in Charge
    uint8_t OTD:1;   // Overtemperature in Discharge
    uint8_t OTINT:1; // Internal Overtemperature
    uint8_t OTF:1;   // FET Overtemperature
 
    uint8_t RSVD_3:1;
    uint8_t HWDF:1;  // Host Watchdog Fault
    uint8_t PTO:1;   // Precharge Timeout
    uint8_t RSVD_4:1;
    uint8_t COVL:1;  // Cell Overvoltage Latch
    uint8_t OCDL:1;  // Overcurrent in Discharge Latch
    uint8_t SCDL:1;  // Short Circuit in Discharge Latch
    uint8_t OCD3:1;  // Overcurrent in Discharge 3rd Tier Protection
    
}st_bq76952_protections_enable_t;

typedef struct {
    
    uint8_t RSVD_1:3;
    uint8_t COV:1;   // Cell OverVoltage protection
    uint8_t OCC:1;   // Overcurrent in charge protevtion
    uint8_t RSVD_2:2;
    uint8_t SCD:1;   // Short Circuit in Discharge Protection
 
    uint8_t UTC:1;   // Undertemperature in Charge
    uint8_t RSVD_3:1;
    uint8_t UTINT:1; // Internal Undertemperature
    uint8_t RSVD_4:1;
    uint8_t OTC:1;   // Overtemperature in Charge
    uint8_t RSVD_5:1;
    uint8_t OTINT:1; // Internal Overtemperature
    uint8_t OTF:1;   // FET Overtemperature
 
    uint8_t RSVD_6:1;
    uint8_t HWDF:1;  // Host Watchdog Fault
    uint8_t PTO:1;   // Precharge Timeout
    uint8_t RSVD_7:1;
    uint8_t COVL:1;  // Cell Overvoltage Latch
    uint8_t RSVD_8:1;
    uint8_t SCDL:1;  // Short Circuit in Discharge Latch
    uint8_t RSVD_9:1;
 
}st_bq76952_protections_CHGFET_t;

typedef struct {
 
    uint8_t RSVD_1:2;
    uint8_t CUV:1;   // Cell UnderVoltage protection
    uint8_t RSVD_2:2;
    uint8_t OCD1:1;  // Overcurrent Discharge protectin 1st tier
    uint8_t OCD2:1;  // Overcurrent Discharge protectin 2st tier
    uint8_t SCD:1;   // Short Circuit in Discharge Protection
 
    uint8_t RSVD_3:1;
    uint8_t UTD:1;   // Undertemperature in Discharge
    uint8_t UTINT:1; // Internal Undertemperature
    uint8_t RSVD_4:2;
    uint8_t OTD:1;   // Overtemperature in Discharge
    uint8_t OTINT:1; // Internal Overtemperature
    uint8_t OTF:1;   // FET Overtemperature
 
    uint8_t RSVD_5:1;
    uint8_t HWDF:1;  // Host Watchdog Fault
    uint8_t RSVD_6:3;
    uint8_t OCDL:1;  // Overcurrent in Discharge Latch
    uint8_t SCDL:1;  // Short Circuit in Discharge Latch
    uint8_t OCD3:1;  // Overcurrent in Discharge 3rd Tier Protection
 
}st_bq76952_protections_DSGFET_t;

typedef struct{

    uint8_t threshold;
    uint16_t delay;
    uint8_t recvry_hystrsis;

}st_bq76952_prot_OVUV_t;

typedef struct{

    uint8_t latch_limit;
    uint8_t counter_dec_delay;
    uint8_t recvry_time;
    
}st_bq76952_prot_COVL_t;

typedef struct{

    uint8_t threshold;
    uint8_t delay;
    int16_t recvry_threshold;
    int16_t PACK_TOS_delta;
    
}st_bq76952_prot_OCC_t;

typedef struct{

    uint8_t threshold;
    uint8_t delay;

}st_bq76952_prot_OCD12_t;

typedef struct {

    int16_t threshold;
    uint8_t delay;
    
}st_bq76952_prot_OCD3_t;

typedef struct {

    uint8_t threshold;
    uint8_t delay;
    uint8_t recvry_time;
    
}st_bq76952_prot_SCD_t;

typedef struct{

    uint8_t latch_limit;
    uint8_t counter_dec_delay;
    uint8_t recvry_time;
    int16_t recvry_threshold;

}st_bq76952_prot_SCDLOCDL_t;

typedef struct {

    int8_t threshold;
    uint8_t delay;
    int8_t recvry;

}st_bq7652_prot_OTUT_t;

typedef struct{

    uint8_t active_time;
    uint8_t retry_delay;
    uint16_t timeout;

}st_bq76952_prot_load_detect_t;

typedef struct{

    int16_t charge_threshold;
    uint16_t delay;
    int16_t reset;

}st_bq76952_prot_PTO_t;

typedef struct {

    st_bq76952_prot_OVUV_t   CUV;
    st_bq76952_prot_OVUV_t   COV;
    st_bq76952_prot_COVL_t   COVL;
    st_bq76952_prot_OCC_t    OCC;
    st_bq76952_prot_OCD12_t  OCD1;
    st_bq76952_prot_OCD12_t  OCD2;
    st_bq76952_prot_OCD3_t   OCD3;
    st_bq76952_prot_SCD_t    SCD;
    int16_t prot_OCD_recvry_thrshld;
    st_bq76952_prot_SCDLOCDL_t  OCDL;
    st_bq76952_prot_SCDLOCDL_t  SCDL;
    st_bq7652_prot_OTUT_t    OTC;
    st_bq7652_prot_OTUT_t    OTD;
    st_bq7652_prot_OTUT_t    OTF;
    st_bq7652_prot_OTUT_t    OTINT;
    st_bq7652_prot_OTUT_t    UTC;
    st_bq7652_prot_OTUT_t    UTD;
    st_bq7652_prot_OTUT_t    UTINT;
    uint8_t  prot_recvry_time;
    uint16_t prot_HWD_delay;
    st_bq76952_prot_load_detect_t load_detect;
    st_bq76952_prot_PTO_t       PTO;

}st_bq76952_prot_thresholds_t;

typedef struct
{
    uint8_t prot_config_RSV:1;
    uint8_t prot_config_PF_FETs:1;
    uint8_t prot_config_PF_REGS:1;
    uint8_t prot_config_PF_DPSLP:1;
    uint8_t prot_config_PF_FUSE:1;
    uint8_t prot_config_PF_OTP:1;
    uint8_t prot_config_RSVD:1;
    uint8_t prot_config_PACK_FUSE:1;
    uint8_t prot_config_FETF_FUSE:1;
    uint8_t prot_config_OCDL_CURR_RECOV:1;
    uint8_t prot_config_SCDL_CURR_RECOV:1;
    uint8_t prot_config_RSVD_5:5;
 
    st_bq76952_protections_enable_t protection_en;
    st_bq76952_protections_CHGFET_t protection_en_CHGFET;
    st_bq76952_protections_DSGFET_t protection_en_DSGFET;
    st_bq76952_prot_thresholds_t protection_thresholds;
 
    int16_t body_diode_threshold;
}st_bq76952_protection_config_t;

typedef struct
{
    int16_t chg_Current_Thr;
    int16_t dsg_Current_Thr;
}st_bq76952_Current_Thr_t;

/* 0 - Cbal inactive on cell_n, 1 - Cbal avtive on cell_n */
typedef struct 
{
    uint16_t Cell_1:1;
    uint16_t Cell_2:1;
    uint16_t Cell_3:1;
    uint16_t Cell_4:1;
    uint16_t Cell_5:1;
    uint16_t Cell_6:1;
    uint16_t Cell_7:1;
    uint16_t Cell_8:1;
    uint16_t Cell_9:1;
    uint16_t Cell_10:1;
    uint16_t Cell_11:1;
    uint16_t Cell_12:1;
    uint16_t Cell_13:1;
    uint16_t Cell_14:1;
    uint16_t Cell_15:1;
    uint16_t Cell_16:1;
}st_CellBal_Active_t;

/**************************************************
 * Configure ADC scan loop speed while cell balancing 
 * in power config in basic configuration along with 
 * below configuration
***************************************************/
typedef struct
{
    /* Below 2 bits shall be configure if a autonomous cell balancing is used, otherwise should be 0s */
    uint8_t CellBal_CB_CHG:1;                // CB in charging: 1 - allowed, 0 - not allowed
    uint8_t CellBal_CB_RLX:1;                // CB in relax condition: 1 - allowed, 0 - not allowed

    /* 0 - Cell bal not allowed in Sleep mode
       1 - Cell bal allowed in Sleep mode
       2 - Do not use this setting
       3 - Wake device from sleep and begin Cell bal */            
    uint8_t CellBal_SleepMode:2;            
    //uint8_t CellBal_CB_NOSLEEP:1;
    //uint8_t CellBal_CB_NOCMD:1;

    /*  0 - Host controlled cell balancing
        1 - Autonomous cell balancing */
    uint8_t CellBal_Host_Auto:1;
    uint8_t CellBal_CB_RSVD:3;

    st_CellBal_Active_t activeCells;

    int8_t CellBal_MinCellTemp;
    int8_t CellBal_MaxCellTemp;
    int8_t CellBal_MaxIntrTemp;

    uint8_t CellBal_Interval;
    uint8_t CellBal_MaxCells;
    
    int16_t CellBal_MinCell_V_Ch;           // Not considered this value in case of host controlled cell balancing
    uint8_t CellBal_MinDelta_Ch;            // Not considered this value in case of host controlled cell balancing
    uint8_t CellBal_StopDelta_Ch;           // Not considered this value in case of host controlled cell balancing

    int16_t CellBal_MinCell_V_Rx;           // Not considered this value in case of host controlled cell balancing
    uint8_t CellBal_MinDelta_Rx;            // Not considered this value in case of host controlled cell balancing
    uint8_t CellBal_StopDelta_Rx;           // Not considered this value in case of host controlled cell balancing
}st_bq76952_CellBalancing_t;

typedef struct {
    /* Safety alert A */
    uint8_t sf_RSVD_A1  :2;
    uint8_t sf_CUV   :1;
    uint8_t sf_COV   :1;
    uint8_t sf_OCC   :1;
    uint8_t sf_OCD1  :1;
    uint8_t sf_OCD2  :1;
    uint8_t sf_SCD   :1;

    /* Safety alert B */	
    uint8_t sf_UTC   :1;
    uint8_t sf_UTD   :1;
    uint8_t sf_UTINT :1;
    uint8_t sf_RSVD_B1  :1;
    uint8_t sf_OTC   :1;
    uint8_t sf_OTD   :1;
    uint8_t sf_OTINT :1;
    uint8_t sf_OTF   :1;
	
    /* Safety alert C */
    uint8_t sf_RSVD_C1 :2;
    uint8_t sf_PTO  :1;
    uint8_t sf_RSVD_C2 :1;
    uint8_t sf_COVL :1;
    uint8_t sf_OCDL :1;
    uint8_t sf_SCDL :1;
    uint8_t sf_OCD3 :1;
}st_bq76952_safety_alert_enable_t;

typedef struct {
    /* Safety alert A */
    uint8_t sf_RSVD_A1  :2;
    uint8_t sf_CUV   :1;
    uint8_t sf_COV   :1;
    uint8_t sf_OCC   :1;
    uint8_t sf_OCD1  :1;
    uint8_t sf_OCD2  :1;
    uint8_t sf_SCD   :1;
	
    /* Safety alert B */
    uint8_t sf_UTC   :1;
    uint8_t sf_UTD   :1;
    uint8_t sf_UTINT :1;
    uint8_t sf_RSVD_B1  :1;
    uint8_t sf_OTC   :1;
    uint8_t sf_OTD   :1;
    uint8_t sf_OTINT :1;
    uint8_t sf_OTF   :1;

    /* Safety alert C */		
    uint8_t sf_RSVD_C1 :3;
    uint8_t sf_PTOS  :1;
    uint8_t sf_COVL :1;
    uint8_t sf_OCDL :1;
    uint8_t sf_SCDL :1;
    uint8_t sf_OCD3 :1;
}st_bq76952_safety_alert_t;

typedef struct {
    /* Safety status A */
    uint8_t sf_RSVD_A1  :2;
    uint8_t sf_CUV   :1;
    uint8_t sf_COV   :1;
    uint8_t sf_OCC   :1;
    uint8_t sf_OCD1  :1;
    uint8_t sf_OCD2  :1;
    uint8_t sf_SCD   :1;

    /* Safety status B */		
    uint8_t sf_UTC   :1;
    uint8_t sf_UTD   :1;
    uint8_t sf_UTINT :1;
    uint8_t sf_RSVD_B1  :1;
    uint8_t sf_OTC   :1;
    uint8_t sf_OTD   :1;
    uint8_t sf_OTINT :1;
    uint8_t sf_OTF   :1;

    /* Safety status C */		
    uint8_t sf_RSVD_C1 :1;
    uint8_t sf_HWDF:1;
    uint8_t sf_PTO  :1;
    uint8_t sf_RSVD_C2 :1;
    uint8_t sf_COVL :1;
    uint8_t sf_OCDL :1;
    uint8_t sf_SCDL :1;
    uint8_t sf_OCD3 :1;
}st_bq76952_safety_status_t;

typedef struct {
    /* PF Alert A */
	uint8_t pf_SUV   :1;
    uint8_t pf_SOV   :1;
    uint8_t pf_SOCC  :1;
    uint8_t pf_SOCD  :1;
    uint8_t pf_SOT   :1;
    uint8_t pf_RSVD_A1  :1;
    uint8_t pf_SOTF  :1;
    uint8_t pf_CUDEP :1;

    /* PF Alert B */		
    uint8_t pf_CFETF :1;
    uint8_t pf_DFETF :1;
    uint8_t pf_2LVL  :1;
    uint8_t pf_VIMR  :1;
    uint8_t pf_VIMA  :1;
    uint8_t pf_RSVD_B1  :2;
    uint8_t pf_SCDL  :1;

    /* PF Alert C */		
    uint8_t pf_OTPF   :1;
    uint8_t pf_DRMF   :1;
    uint8_t pf_IRMF   :1;
    uint8_t pf_LFOF   :1;
    uint8_t pf_VREF   :1;
    uint8_t pf_VSSF   :1;
    uint8_t pf_HWMX   :1;
    uint8_t pf_CMDF   :1;
    
    /* PF Alert D */
    uint8_t pf_TOSF   :1;
    uint8_t pf_RSVD_D1 :7;

}st_bq76952_pfail_alert_enable_t;

typedef struct
{
    /* PF Alert A */
    uint8_t pf_SUV   :1;
    uint8_t pf_SOV   :1;
    uint8_t pf_SOCC  :1;
    uint8_t pf_SOCD  :1;
    uint8_t pf_SOT   :1;
    uint8_t pf_RSVD_A1  :1;
    uint8_t pf_SOTF  :1;
    uint8_t pf_CUDEP :1;

    /* PF Alert B */		
    uint8_t pf_CFETF :1;
    uint8_t pf_DFETF :1;
    uint8_t pf_2LVL  :1;
    uint8_t pf_VIMR  :1;
    uint8_t pf_VIMA  :1;
    uint8_t pf_RSVD_B1  :2;
    uint8_t pf_SCDL  :1;

    /* PF Alert C */		
    uint8_t pf_RSVD_C1 :3;
    uint8_t pf_LFOF   :1;
    uint8_t pf_VREF   :1;
    uint8_t pf_VSSF   :1;
    uint8_t pf_HWMX   :1;
    uint8_t pf_RSVD_C2   :1;
    
    /* PF Alert C */
    uint8_t pf_TOSF   :1;
    uint8_t pf_RSVD_D1 :7;
}st_bq76952_pfail_alert_t;

typedef struct
{
    /* PF Status A */
    uint8_t pf_SUV   :1;
    uint8_t pf_SOV   :1;
    uint8_t pf_SOCC  :1;
    uint8_t pf_SOCD  :1;
    uint8_t pf_SOT   :1;
    uint8_t pf_RSVD_A1  :1;
    uint8_t pf_SOTF  :1;
    uint8_t pf_CUDEP :1;

    /* PF Status B */		
    uint8_t pf_CFETF :1;
    uint8_t pf_DFETF :1;
    uint8_t pf_2LVL  :1;
    uint8_t pf_VIMR  :1;
    uint8_t pf_VIMA  :1;
    uint8_t pf_RSVD_B1  :2;
    uint8_t pf_SCDL  :1;

    /* PF Status C */		
    uint8_t pf_OTPF   :1;
    uint8_t pf_DRMF   :1;
    uint8_t pf_IRMF   :1;
    uint8_t pf_LFOF   :1;
    uint8_t pf_VREF   :1;
    uint8_t pf_VSSF   :1;
    uint8_t pf_HWMX   :1;
    uint8_t pf_CMDF   :1;
    
    /* PF Status D */
    uint8_t pf_TOSF   :1;
    uint8_t pf_RSVD_D1 :7;
}st_bq76952_pfail_status_t;

typedef struct{
	st_bq76952_safety_alert_enable_t sf_alert_en;
	st_bq76952_pfail_alert_enable_t pf_alert_en;
}st_bq76952_AlarmConfig_t;

typedef struct
{
    /* Enabled PF A */
    uint8_t pf_SUV   :1;
    uint8_t pf_SOV   :1;
    uint8_t pf_SOCC  :1;
    uint8_t pf_SOCD  :1;
    uint8_t pf_SOT   :1;
    uint8_t pf_RSVD_A1  :1;
    uint8_t pf_SOTF  :1;
    uint8_t pf_CUDEP :1;

    /* Enabled PF B */		
    uint8_t pf_CFETF :1;
    uint8_t pf_DFETF :1;
    uint8_t pf_2LVL  :1;
    uint8_t pf_VIMR  :1;
    uint8_t pf_VIMA  :1;
    uint8_t pf_RSVD_B1  :2;
    uint8_t pf_SCDL  :1;

    /* Enabled PF C */		
    uint8_t pf_OTPF   :1;
    uint8_t pf_DRMF   :1;
    uint8_t pf_IRMF   :1;
    uint8_t pf_LFOF   :1;
    uint8_t pf_VREF   :1;
    uint8_t pf_VSSF   :1;
    uint8_t pf_HWMX   :1;
    uint8_t pf_CMDF   :1;
    
    /* Enabled PF D */
    uint8_t pf_TOSF   :1;
    uint8_t pf_RSVD_D1 :7;
}st_bq76952_permanent_fail_enable_t;

typedef struct{
 
    int16_t threshold;
    uint8_t delay;
 
}st_bq76952_pfail_threshold_t;
 
typedef struct{
 
    int16_t check_voltage;
    int16_t max_rlx_current;
    int16_t threshold;
    uint8_t delay;
    uint16_t rlx_min_duration;
 
}st_bq76952_pfail_VIMR_t;
 
typedef struct{
    
    int16_t check_voltage;
    int16_t min_active_curent;
    int16_t threshold;
    uint8_t delay;
 
}st_bq76952_pfail_VIMA_t;
 
typedef struct{
    
    int16_t OFF_threshold;
    uint8_t OFF_delay;
 
}st_bq76952_pfail_CFETF_DFETF_t;
 
typedef struct{
 
    int16_t fail_threshold;
    uint8_t delay;
 
}st_bq76952_pfail_VSSF_t;
 
typedef struct{
 
    st_bq76952_permanent_fail_enable_t pfail_enable;
 
    st_bq76952_pfail_threshold_t CUDEP;
    st_bq76952_pfail_threshold_t SUV;
    st_bq76952_pfail_threshold_t SOV;
    st_bq76952_pfail_threshold_t TOS;
    st_bq76952_pfail_threshold_t SOCC;
    st_bq76952_pfail_threshold_t SOCD;
    st_bq76952_pfail_threshold_t SOT;
    st_bq76952_pfail_threshold_t SOTF;
    st_bq76952_pfail_VIMR_t VIMR;
    st_bq76952_pfail_VIMA_t VIMA;
    st_bq76952_pfail_CFETF_DFETF_t CFETF;
    st_bq76952_pfail_CFETF_DFETF_t DFETF;
    st_bq76952_pfail_VSSF_t VSSF;
    uint8_t pfail_2LVL_delay;
    uint8_t pfail_LFOF_delay;
    uint8_t pfail_HWMX_delay;
 
}st_bq76952_pfail_config_t;

typedef struct {

    uint8_t FETOptions_SFET        :1; // 0 = Parallel FET mode, 1  Series FET mode:
    uint8_t FETOptions_SLEEPCHG    :1; // 0 = CHG FET is turned off in SLEEP mode,1 = CHG FET may be enabled in SLEEP mode
    uint8_t FETOptions_HOST_FET_EN :1; // clear this bit for Autonomous mode,set this for Partial Autonous or Manual mode.
    uint8_t FETOptions_FET_CTRL_EN :1; // 0 = FETs will not be turned on,1 = FETs are controlled by the device
    uint8_t FETOptions_PDSG_EN     :1; // 0 = PDSG FET is not used,1 = PDSG FET is turned on before DSG
    uint8_t FETOptions_FET_INIT_OFF:1; // 0 = Default host FET control state allows FETs to be on,1 = Default host FET control state forces FETs off
    uint8_t FETOptions_RSVD        :2;

    uint8_t CHG_PMP_CTRL_CPEN      :1; // 0 = Charge pumps for FET drivers are disabled,1 = Charge pumps for FET drivers are enabled
    uint8_t CHG_PMP_CTRL_LVEN      :1; // 0 = Charge pump high overdrive level (11 V) is selected,1 = Charge pump low overdrive level (5.5 V) is selected
    uint8_t CHG_PMP_CTRL_SFMODE_SLP:1; // 0 = Source-follower mode is not enabled on the DSG FET driver,1 = Source-follower mode is enabled on the DSG FET driver while in SLEEP mode
    uint8_t CHG_PMP_CTRL_RSVD      :5;

    int16_t PRECHG_start_vltg;
    int16_t PRECHG_stop_vltg;

    uint8_t PREDSG_timeout;
    uint8_t PREDSG_stop_delta;

    //en_FETOperated_Mode_t Mode;

}st_bq76952_fetconfig_t;

typedef struct
{
    st_BasicConfig_t *p_basic_config;
    st_bq76952_FuseConfig_t *p_fuse_config;
    st_bq76952_PinConfig_t *p_pin_config;
    st_bq76952_protection_config_t *p_protect_config;
    st_bq76952_Current_Thr_t *p_current_threshold;
    st_bq76952_CellBalancing_t *p_cellbal_config;
    st_bq76952_AlarmConfig_t *p_alarm_config;
    st_bq76952_pfail_config_t *p_pfail_config;
    st_bq76952_fetconfig_t *p_fet_config;
}st_bq76952_config_t;

typedef struct
{
    int16_t CellTemp;
    int16_t FETTemp;
    int16_t CellTemp_Max;
    int16_t CellTemp_Min;
    int16_t CellTemp_Avg;
}st_bq76952_CellFETTemp_t;

typedef struct
{
    int32_t adcCounts_CFETOFF;
    int32_t adcCounts_DFETOFF;
    int32_t adcCounts_TS1;
    int32_t adcCounts_TS2;
    int32_t adcCounts_TS3;
    int32_t adcCounts_HDQ;
    int32_t adcCounts_DCHG;
    int32_t adcCounts_DDSG;
}st_bq76952_ADCCounts_Thermistor_t;


typedef struct
{
    uint32_t adcConts_volt;
    uint32_t adcCounts_current;
}st_VI_adcCounts_t;

typedef struct 
{
    uint16_t ContinuousCBal_Time;
    uint32_t Cell_Bal_AccumTime[16];
    st_CellBal_Active_t activeCells;
}st_bq76952_CellBalStatus_t;

/********* End App structures*/

en_bq76952_retStatus_t gbms_bq76952_setconfig(st_bq76952_config_t *p_bq_config);
en_bq76952_retStatus_t gbms_bq76952_getvoltage_cell(en_CellNumber_t cell_number, int16_t *p_cellvoltage);
en_bq76952_retStatus_t gbms_bq76952_getvoltage_pack(int16_t *p_packvoltage);
en_bq76952_retStatus_t gbms_bq76952_getvoltage_stack(int16_t *p_stackvoltage);
en_bq76952_retStatus_t gbms_bq76952_getvoltage_ld(int16_t *p_LDvoltage);
en_bq76952_retStatus_t gbms_bq76952_getcurrent(int16_t *p_current);
en_bq76952_retStatus_t gbms_bq76952_getcurrent_avg(int16_t *p_avg_currnet);
en_bq76952_retStatus_t gbms_bq76952_gettemperature_internal(float *p_temperature);
en_bq76952_retStatus_t gbms_bq76952_setconfig_cellbal(st_bq76952_CellBalancing_t *cellBalConfig);
en_bq76952_retStatus_t gbms_bq76952_activate_cellbal(int16_t cellbal_volt_thr);
en_bq76952_retStatus_t gbms_bq76952_deactivate_cellbal(void);
en_bq76952_retStatus_t gbms_getstatus_cellbal(st_bq76952_CellBalStatus_t *p_cellBalStatus);
bool gbms_bq76952_is_cellbal_active(void);

en_bq76952_retStatus_t gbms_bq76952_gettemperature_thermistor(en_bq76952_Pin_t fromPin, float *p_temperature);
en_bq76952_retStatus_t gbms_bq76952_gettemperature_cell_FET(st_bq76952_CellFETTemp_t *p_cellFetTemp);
en_bq76952_retStatus_t gbms_bq76952_gettemp_adccounts_thermistor(st_bq76952_ADCCounts_Thermistor_t *p_adcCountsTherm);

en_bq76952_retStatus_t gbms_bq76952_Get_Volt_RawADCCounts_AllCells();
en_bq76952_retStatus_t gbms_bq76952_Get_Current_RawADCCounts();
en_bq76952_retStatus_t gbms_bq76952_Get_Volt_Current_Sync();
en_bq76952_retStatus_t gbms_bq76952_get_adccounts_cell_vi(en_CellNumber_t cellNumber, st_VI_adcCounts_t *adcCounts_vi);

#endif /* GBMS_BQ76952_DRIVER_API_H_ */