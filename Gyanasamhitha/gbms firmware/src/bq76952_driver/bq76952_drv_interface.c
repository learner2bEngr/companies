#include <zephyr/kernel.h>
#include <string.h>

#include "../../zephyr/include/zephyr/drivers/i2c.h"
#include "bq76952_drv_utility.h"
#include "bq76952_drv_interface.h"
#include "bq76952_register.h"

/******** Private #define */
#define BQ76952_NODE DT_NODELABEL(i2c2)
#define BQ76952_ALERTPIN_NODE DT_ALIAS(alertpin)

#define BQ76952_MAX_CELLS               (uint8_t)16

#define BQ76952_ALRAM_DEFAULT_MASK      (uint16_t)0xF800
#define BQ76952_INITCMP_EN_MASK         (uint16_t)0x0200
#define BQ76952_FULLSCAN_EN_MASK        (uint16_t)0x0080
#define BQ76952_ADCSCAN_EN_MASK         (uint16_t)0x0002

#define BQ76952_INITCOMPLETE_SHIFT      (uint8_t)9
#define BQ76952_FULLSCAN_SHIFT          (uint8_t)7
#define BQ76952_DASTATUS_READBYTES      (uint8_t)32

#define AQUISITION_THREAD_PRIORITY  5
#define AQUISITION_THR_PERIOD_MS    10
#define AQUISITION_DATA_READY       (uint32_t)0x80000000
#define AQUISITION_CLEAR_DATAREADY  (uint32_t)0x7FFFFFFF
#define AQUISITION_DATA_BITS        (uint16_t)0xFFFF

// #define AQUISITION_THR_STACK_SIZE 1024
// K_THREAD_STACK_DEFINE(aquisition_thread_stack, AQUISITION_THR_STACK_SIZE);

/******** END Private #define */


/******** Private global var */
const struct device *i2c2_dev; 
const uint8_t slaveAddress = 0x08;

#ifdef BQ76952_ALERT_PIN_CONFIG_INTERRUPT
static const struct gpio_dt_spec bq_alert = GPIO_DT_SPEC_GET_OR(BQ76952_ALERTPIN_NODE, gpios, {0});
static struct gpio_callback alert_cb_data;
#endif

uint16_t cellsEnabled = 0;
static bool isFullScanComplete = 0;
static uint8_t cc3_samples = 0;
static uint16_t avgcurr_read_period = 0;
static st_BasicConfig_t basicConfig;
st_bq76952_Status_t batteryStatus;
st_bq76952_Temp_t batteryTemperature;
st_bq76952_Alarm_t bq_alarm;
st_VI_adcCounts_t adcCounts_vi[16];
bool anyFaultTriggered = 0;
//static bool cellVoltagesReady = 0;

/******** END Private global var */

/******** Kernal varibales */
struct k_mutex aquisition_mutex;
/******** END Kernal varibales */

/************** BQ76952 Driver Private APIs ********/

en_bq76952_retStatus_t bq76952_Driver_Init(uint16_t *p_dev_num)
{
    int ret;
    // struct k_thread aquisition_thread_data;
    // k_tid_t aquisition_thread_id;
    en_bq76952_retStatus_t retval= DRV_SUCCESS;
    // uint8_t reg12_config = 0x0D;
    // uint8_t reg0_config = 1;
    uint16_t powerConfig = 0x0802;
    uint16_t devNumber = 0;

    memset(&batteryStatus, 0, sizeof(st_bq76952_Status_t));
    memset(&basicConfig, 0, sizeof(st_BasicConfig_t));
    memset(&batteryTemperature, 0, sizeof(st_bq76952_Temp_t));
    memset(&bq_alarm, 0, sizeof(st_bq76952_Alarm_t));

    i2c2_dev = DEVICE_DT_GET(BQ76952_NODE);
	if (!device_is_ready(i2c2_dev)) {
        printk("I2C device not ready");
        return DRV_I2CDEV_NOTREADY;
    }

	if (i2c_configure(i2c2_dev, I2C_SPEED_FAST)) {
        printk("Failed to configure I2C.\n");
        return DRV_I2CDEV_NOTREADY;
    }
    
    k_mutex_init(&aquisition_mutex);

#ifdef BQ76952_ALERT_PIN_CONFIG_INTERRUPT

    if (!gpio_is_ready_dt(&bq_alert)) {
		printk("Error: alert device %s is not ready\n",
		       bq_alert.port->name);
		return 0;
	}
    else{
        printf("device %s is not ready\n", bq_alert.port->name);
    }

	ret = gpio_pin_configure_dt(&bq_alert, GPIO_INPUT);
	if (ret != 0) {
		printk("Error %d: failed to configure %s pin %d\n",
		       ret, bq_alert.port->name, bq_alert.pin);
		return 0;
	}
    else{
        printf("configure %s pin %d success\n", bq_alert.port->name, bq_alert.pin);
    }

	ret = gpio_pin_interrupt_configure_dt(&bq_alert, GPIO_INT_EDGE_TO_ACTIVE);
	if (ret != 0) {
		printk("Error %d: failed to configure interrupt on %s pin %d\n",
			ret, bq_alert.port->name, bq_alert.pin);
		return 0;
	}

	gpio_init_callback(&alert_cb_data, bq76952_Alert_CallBack, BIT(bq_alert.pin));
	gpio_add_callback(bq_alert.port, &alert_cb_data);
	printk("Set up button at %s pin %d\n", bq_alert.port->name, bq_alert.pin);
#endif

    ret = bq76952_subcmd_cmd_only(BQ76952_SUBCMD_RESET);
    if(ret)
    {
        printk("BQ76952 device reset fail ...\n");
        return DRV_INIT_FAIL;
    }

    k_msleep(1000);

    ret = bq76952_subcmd_read_u2(BQ76952_SUBCMD_DEVICE_NUMBER, &devNumber);
    if(ret)
    {
        printk("bq76952 device number read fail ...\n");
        return DRV_INIT_FAIL;
    }
    else{
        printk("bq76952 device found. Device number: %X\n", devNumber);
        *p_dev_num = devNumber;
    }

    retval = bq76952_Enter_ConfigUpdateMode();
    if(retval)
    {
        return DRV_CONFIG_FAIL;
    }

    k_msleep(20);
    bq76952_datamem_write_u2(BQ76952_SET_CONF_POWER_ADDR, powerConfig);
    bq76952_datamem_write_u2(BQ76952_SET_MFG_STATUS_INIT_ADDR, 0x0010);
    k_msleep(50);
    retval = bq76952_Exit_ConfigUpdateMode();
    if(retval)
    {
        return DRV_CONFIG_FAIL;
    }

    bq_alarm.AlarmEnable = BQ76952_ALRAM_DEFAULT_MASK | BQ76952_FULLSCAN_EN_MASK;
    ret = bq76952_write_bytes(BQ76952_CMD_ALARM_ENABLE, (uint8_t *)&bq_alarm.AlarmEnable, 2);
    if(ret)
    {
        return DRV_CONFIG_FAIL;
    }

    return retval;
}

/* Thread entry function */
void bq76952_DataAquisition(void *arg1, void *arg2, void *arg3) 
{
    int retVal = 0;
    uint8_t index = CELL_1;
    uint8_t cellCount = 0;
    
    int16_t cellVoltage = 0;
    int16_t CC2_current = 0;
    int16_t stackVoltage = 0;
    int16_t packPinVoltage = 0;
    int16_t LDPinVoltage = 0;
    int16_t intTemp = 0;
    uint16_t alarmStatus = 0;
    uint8_t alarmStatusWR[2] = {0};

    while(1)
    {
        alarmStatus = 0;
        //ticksBefore = sys_clock_tick_get();
        //printk("bq76952_DataAquisition() -------\n");

        bq76952_direct_read_u2(0x62, &alarmStatus);
        if((alarmStatus >> 7) & 0x01)
        {
            //printk("bq76952 full scan completed ....\n");
            isFullScanComplete = 1;
            alarmStatusWR[0] = 0x80;
            bq76952_write_bytes(BQ76952_CMD_ALARM_STATUS, alarmStatusWR, 2);
        }

        if(isFullScanComplete && basicConfig.num_CellsUsed)
        {
            index = 0;
            for(cellCount = 1; (cellCount <= basicConfig.num_CellsUsed); index++)
            {
                if((cellsEnabled >> index) & 0x01)
                {
                    retVal = bq76952_direct_read_i2(BQ76952_CMD_VOLTAGE_CELL_1 + index * 2, &cellVoltage);
                    if(!retVal) // tbd
                    {
                        k_mutex_lock(&aquisition_mutex, K_FOREVER);
                        batteryStatus.cell_voltage[index] = cellVoltage; 
                        k_mutex_unlock(&aquisition_mutex);
                    }

                    cellCount++;
                }   
            }

            retVal = bq76952_direct_read_i2(BQ76952_CMD_VOLTAGE_STACK, &stackVoltage);
            if(!retVal) // tbd
            {
                k_mutex_lock(&aquisition_mutex, K_FOREVER);
                batteryStatus.stack_voltage = stackVoltage; 
                k_mutex_unlock(&aquisition_mutex);
            }

            retVal = bq76952_direct_read_i2(BQ76952_CMD_VOLTAGE_PACK, &packPinVoltage);
            if(!retVal) // tbd
            {
                k_mutex_lock(&aquisition_mutex, K_FOREVER);
                batteryStatus.packpin_voltage = packPinVoltage;
                k_mutex_unlock(&aquisition_mutex);
            }

            retVal = bq76952_direct_read_i2(BQ76952_CMD_VOLTAGE_LD, &LDPinVoltage);
            if(!retVal) // tbd
            {
                k_mutex_lock(&aquisition_mutex, K_FOREVER);
                batteryStatus.LDpin_voltage = LDPinVoltage;
                k_mutex_unlock(&aquisition_mutex);
            }  

            retVal = bq76952_direct_read_i2(BQ76952_CMD_TEMP_INT, &intTemp);    
            if(!retVal) // tbd
            {
                k_mutex_lock(&aquisition_mutex, K_FOREVER);
                batteryTemperature.Int_Temp = intTemp;
                k_mutex_unlock(&aquisition_mutex);
            }

            // if(++count10mS == 10)
            // {
            //     retVal = bq76952_VoltCurrent_ADCCounts();
            //     if(!retVal)  //tbd
            //     {
            //         //
            //     }
            //     count10mS = 0;
            // }
            isFullScanComplete = 0;
        }

        retVal = bq76952_direct_read_i2(BQ76952_CMD_CURRENT_CC2, &CC2_current);             
        if(!retVal) // tbd
        {
            k_mutex_lock(&aquisition_mutex, K_FOREVER);
            batteryStatus.CC2_current = CC2_current;
            k_mutex_unlock(&aquisition_mutex);
        }

        //ticksAfter = sys_clock_tick_get();

        //k_msleep(AQUISITION_THR_PERIOD_MS - (ticksAfter - ticksBefore));
        k_msleep(10);
    }
}

en_bq76952_retStatus_t bq76952_VoltCurrent_ADCCounts(void)
{
    en_bq76952_retStatus_t retVal;
    uint8_t index = 0;
    uint8_t rawADCCounts[32] = {0};
    uint32_t tempV = 0, tempC = 0;

    for(;index < 4; index++)
    {
        retVal = bq76952_subcmd_read_bytes(BQ76952_SUBCMD_DASTATUS1 + index, rawADCCounts, BQ76952_DASTATUS_READBYTES);
        if(retVal)
        {
            return DRV_COMM_ERROR;
        }
        else
        {
            for(uint8_t i=0; i<4; i++)
            {
                for(uint8_t j = i*8; j < (i*8 + 4); j++)
                {
                    tempV += rawADCCounts[j] << 8;
                    tempC += rawADCCounts[j+4] << 8;
                }
                adcCounts_vi[index*4 + i].adcConts_volt = tempV;
                adcCounts_vi[index*4 + i].adcCounts_current = tempC;
            }
        }
    }
    return DRV_SUCCESS;
}

en_bq76952_retStatus_t bq76952_get_dastatus5(void)
{
    //en_bq76952_retStatus_t retVal = DRV_SUCCESS;
    //uint8_t index = 0;
    uint8_t dastatus_data[32] = {0};
    //int16_t avgCurrent = 0;
    //int16_t *ptr_16bit;

    printk("bq76952_get_dastatus5() -----\n");
    bq76952_subcmd_read_bytes(BQ76952_SUBCMD_DASTATUS5, dastatus_data, BQ76952_DASTATUS_READBYTES);
    for(int i = 0; i<32; i++)
    {
        printk("dastatus5[%d]: %d\n",i, dastatus_data[i]);
    }
    // ptr_16bit = (int16_t *)&dastatus_data[20];
    // avgCurrent = *ptr_16bit;
    // printk("aqu avg current: %d\n", avgCurrent);
    // k_mutex_lock(&aquisition_mutex, K_FOREVER);
    // batteryStatus.CC3_current = *ptr_16bit;   
    // k_mutex_unlock(&aquisition_mutex);

    return DRV_SUCCESS;
}

en_bq76952_retStatus_t bq76952_Enter_ConfigUpdateMode(void)
{
    en_bq76952_retStatus_t retVal = DRV_SUCCESS;
    uint16_t batterySts = 0;

    retVal = bq76952_subcmd_cmd_only(BQ76952_SUBCMD_SET_CFGUPDATE);
    if(retVal)
    {
        return DRV_COMM_ERROR;
    }

    do{
        retVal = bq76952_direct_read_u2(BQ76952_CMD_BATTERY_STATUS, &batterySts);
        if(retVal)
        {
            return DRV_COMM_ERROR;
        }
    }while(!(batterySts & 0x01));

    printk("bq76952 entered Config update mode......\n");
    
    //k_msleep(50);

    return DRV_SUCCESS;
}

en_bq76952_retStatus_t bq76952_Exit_ConfigUpdateMode(void)
{
    en_bq76952_retStatus_t retVal = DRV_SUCCESS;
    uint16_t batterySts = 0;

    retVal = bq76952_subcmd_cmd_only(BQ76952_SUBCMD_EXIT_CFGUPDATE);
    if(retVal)
    {
        return DRV_COMM_ERROR;
    }

    do{
        bq76952_direct_read_u2(BQ76952_CMD_BATTERY_STATUS, &batterySts);
    }while(batterySts & 0x01);
    
    printk("bq76952 exited config update mode......\n");
    //k_msleep(20);

    return DRV_SUCCESS;
}

/***************** BQ76952 Configuration */
en_bq76952_retStatus_t bq76952_setconfig_basic(st_BasicConfig_t *p_basicconfig)
{
    //en_bq76952_retStatus_t retval = DRV_SUCCESS;
    uint8_t cellcount = 0;
    uint8_t da_config = 0;
    uint8_t ret = 0;
    uint8_t index = 0;
    uint8_t *ptr_8bit = (uint8_t *)p_basicconfig;

    memcpy(&basicConfig, p_basicconfig, sizeof(st_BasicConfig_t));
    memcpy(&cellsEnabled, &basicConfig.CellEnabled, sizeof(basicConfig.CellEnabled));

    if(basicConfig.num_CellsUsed > BQ76952_MAX_CELLS)
    {
        return DRV_INVALID_CELL;
    }

    for(index = 0; index < 16; index++)
    {
        if(((cellsEnabled >> index) & 1) == 1)
        {
            cellcount++;
        }
    }

    if(cellcount != basicConfig.num_CellsUsed)
    {
       return DRV_INVALID_CELL;
    }
    else
    {   
        ret = bq76952_datamem_write_u2(BQ76952_SET_CONF_VCELL_MODE_ADDR,cellsEnabled);
        if(ret != 0){
            return DRV_CONFIG_FAIL;
        }

        da_config = *ptr_8bit;
        ret = bq76952_datamem_write_u1(BQ76952_SET_CONF_DA_ADDR, da_config);
        if(ret != 0){
            return DRV_CONFIG_FAIL;
        }

        if((basicConfig.num_cc3_samples) < 2 && (basicConfig.num_cc3_samples > 255))
        {
            return DRV_INVALID_CC3_SAMPLES;
        }
        else{
            cc3_samples = basicConfig.num_cc3_samples;
            avgcurr_read_period = cc3_samples/3;
            ret = bq76952_datamem_write_u1(BQ76952_SET_CONF_CC3_SAMPLES_ADDR, basicConfig.num_cc3_samples);
            if(ret != 0)
            {
                return DRV_CONFIG_FAIL;
            }
        }

        for(index = 0; index < 16; index++)
        {
            ret = bq76952_datamem_write_i2(BQ76952_SET_INTERCONN_RES_1_ADDR + 2, p_basicconfig->cell_interconnect_res[index]);
            if(ret != 0)
            {
                return DRV_CONFIG_FAIL;
            }
        }
    }

    //k_msleep(5);
    return DRV_SUCCESS;
}

en_bq76952_retStatus_t bq76952_setconfig_pins(st_bq76952_PinConfig_t *p_pinconfig)
{
    uint8_t pindata = 0;
    uint8_t *ptr_8bit;

    if(p_pinconfig->p_pin_cfetoff != NULL)
    {
        ptr_8bit = (uint8_t *)p_pinconfig->p_pin_cfetoff;
        pindata = *ptr_8bit;
        if(DRV_SUCCESS != bq76952_datamem_write_u1(BQ76952_SET_CONF_CFETOFF_ADDR, pindata))
        {
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_pinconfig->p_pin_dfetoff != NULL)
    {
        ptr_8bit = (uint8_t *)p_pinconfig->p_pin_dfetoff;
        pindata = *ptr_8bit;
        if(DRV_SUCCESS != bq76952_datamem_write_u1(BQ76952_SET_CONF_DFETOFF_ADDR, pindata))
        {
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_pinconfig->p_pin_ts1 != NULL)
    {
        ptr_8bit = (uint8_t *)p_pinconfig->p_pin_ts1;
        pindata = *ptr_8bit;
        if(DRV_SUCCESS != bq76952_datamem_write_u1(BQ76952_SET_CONF_TS1_ADDR, pindata))
        {
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_pinconfig->p_pin_ts2 != NULL)
    {
        ptr_8bit = (uint8_t *)p_pinconfig->p_pin_ts2;
        pindata = *ptr_8bit;
        if(DRV_SUCCESS != bq76952_datamem_write_u1(BQ76952_SET_CONF_TS2_ADDR, pindata))
        {
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_pinconfig->p_pin_ts3 != NULL)
    {
        ptr_8bit = (uint8_t *)p_pinconfig->p_pin_ts3;
        pindata = *ptr_8bit;
        if(DRV_SUCCESS != bq76952_datamem_write_u1(BQ76952_SET_CONF_TS3_ADDR, pindata))
        {
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_pinconfig->p_pin_hdq != NULL)
    {
        ptr_8bit = (uint8_t *)p_pinconfig->p_pin_hdq;
        pindata = *ptr_8bit;
        if(DRV_SUCCESS != bq76952_datamem_write_u1(BQ76952_SET_CONF_HDQ_ADDR, pindata))
        {
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_pinconfig->p_pin_dchg != NULL)
    {
        ptr_8bit = (uint8_t *)p_pinconfig->p_pin_dchg;
        pindata = *ptr_8bit;
        if(DRV_SUCCESS != bq76952_datamem_write_u1(BQ76952_SET_CONF_DCHG_ADDR, pindata))
        {
            return DRV_CONFIG_FAIL;
        }
    }

    if(p_pinconfig->p_pin_ddsg != NULL)
    {
        ptr_8bit = (uint8_t *)p_pinconfig->p_pin_ddsg;
        pindata = *ptr_8bit;
        if(DRV_SUCCESS != bq76952_datamem_write_u1(BQ76952_SET_CONF_DDSG_ADDR, pindata))
        {
            return DRV_CONFIG_FAIL;
        }
    }

    return DRV_SUCCESS;
}

en_bq76952_retStatus_t bq76952_setconfig_protections(st_bq76952_protection_config_t *config_params)
{
 
    uint16_t *dblbytepter = (uint16_t *)config_params;
    uint8_t  *byteptr = (uint8_t *)&config_params->protection_en;
 
    uint8_t ret = bq76952_subcmd_write_u2(BQ76952_SET_PROT_CONF_ADDR,dblbytepter[0]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_ENABLED_A_ADDR,byteptr[0]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_ENABLED_B_ADDR,byteptr[1]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_ENABLED_C_ADDR,byteptr[2]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    byteptr = (uint8_t *)&config_params->protection_en_CHGFET;
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_CHG_FET_A_ADDR,byteptr[0]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_CHG_FET_B_ADDR,byteptr[1]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_CHG_FET_C_ADDR,byteptr[2]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    byteptr = (uint8_t *)&config_params->protection_en_DSGFET;
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_DSG_FET_A_ADDR,byteptr[0]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_DSG_FET_B_ADDR,byteptr[1]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    ret = bq76952_subcmd_write_u1(BQ76952_SET_PROT_DSG_FET_C_ADDR,byteptr[2]);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    ret = bq76952_subcmd_write_i2(BQ76952_SET_PROT_BODY_DIODE_TH_ADDR,config_params->body_diode_threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_setconfig_protections_threshold_values(&config_params->protection_thresholds);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    return DRV_SUCCESS;
}

en_bq76952_retStatus_t bq76952_setconfig_protections_threshold_values(st_bq76952_prot_thresholds_t *config_values)
{

    uint8_t ret = 0;

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_CUV_THRESHOLD_ADDR,config_values->CUV.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u2(BQ76952_PROT_CUV_DELAY_ADDR,config_values->CUV.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_CUV_RECOV_HYST_ADDR,config_values->CUV.recvry_hystrsis);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_COV_THRESHOLD_ADDR,config_values->COV.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u2(BQ76952_PROT_COV_DELAY_ADDR,config_values->COV.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_COV_RECOV_HYST_ADDR,config_values->COV.recvry_hystrsis);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_COVL_LATCH_LIMIT_ADDR,config_values->COVL.latch_limit);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_COVL_COUNTER_DEC_DELAY_ADDR,config_values->COVL.counter_dec_delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_COVL_RECOV_TIME_ADDR,config_values->COVL.recvry_time);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCC_THRESHOLD_ADDR,config_values->OCC.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCC_DELAY_ADDR,config_values->OCC.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i2(BQ76952_PROT_OCC_RECOVERY_ADDR,config_values->OCC.recvry_threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i2(BQ76952_PROT_OCC_PACK_TOS_DELTA_ADDR,config_values->OCC.PACK_TOS_delta);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCD1_THRESHOLD_ADDR,config_values->OCD1.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCD1_DELAY_ADDR,config_values->OCD1.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCD2_THRESHOLD_ADDR,config_values->OCD2.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCD2_DELAY_ADDR,config_values->OCD2.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_SCD_THRESHOLD_ADDR,config_values->SCD.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_SCD_DELAY_ADDR,config_values->SCD.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_SCD_RECOV_TIME_ADDR,config_values->SCD.recvry_time);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i2(BQ76952_PROT_OCD3_THRESHOLD_ADDR,config_values->OCD3.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCD3_DELAY_ADDR,config_values->OCD3.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i2(BQ76952_PROT_OCD_RECOV_THRESHOLD_ADDR,config_values->prot_OCD_recvry_thrshld);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCDL_LATCH_LIMIT_ADDR,config_values->OCDL.latch_limit);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCDL_COUNTER_DEC_DELAY_ADDR,config_values->OCDL.counter_dec_delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OCDL_RECOV_TIME_ADDR,config_values->OCDL.recvry_time);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i2(BQ76952_PROT_OCDL_RECOV_THRESHOLD_ADDR,config_values->OCDL.recvry_threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_SCDL_LATCH_LIMIT_ADDR,config_values->SCDL.latch_limit);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_SCDL_COUNTER_DEC_DELAY_ADDR,config_values->SCDL.counter_dec_delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_SCDL_RECOV_TIME_ADDR,config_values->SCDL.recvry_time);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i2(BQ76952_PROT_SCDL_RECOV_THRESHOLD_ADDR,config_values->SCDL.recvry_threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_OTC_THRESHOLD_ADDR,config_values->OTC.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OTC_DELAY_ADDR,config_values->OTC.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_OTC_RECOVERY_ADDR,config_values->OTC.recvry);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_OTD_THRESHOLD_ADDR,config_values->OTD.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OTD_DELAY_ADDR,config_values->OTD.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_OTD_RECOVERY_ADDR,config_values->OTD.recvry);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OTF_THRESHOLD_ADDR,((uint8_t)config_values->OTF.threshold));
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OTF_DELAY_ADDR,config_values->OTF.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OTF_RECOVERY_ADDR,((uint8_t)config_values->OTF.recvry));
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_OTINT_THRESHOLD_ADDR,config_values->OTINT.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_OTINT_DELAY_ADDR,config_values->OTINT.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_OTINT_RECOVERY_ADDR,config_values->OTINT.recvry);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_UTC_THRESHOLD_ADDR,config_values->UTC.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_UTC_DELAY_ADDR,config_values->UTC.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_UTC_RECOVERY_ADDR,config_values->UTC.recvry);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_UTD_THRESHOLD_ADDR,config_values->UTD.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_UTD_DELAY_ADDR,config_values->UTD.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_UTD_RECOVERY_ADDR,config_values->UTD.recvry);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }


    ret = bq76952_subcmd_write_i1(BQ76952_PROT_UTINT_THRESHOLD_ADDR,config_values->UTINT.threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_UTINT_DELAY_ADDR,config_values->UTINT.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i1(BQ76952_PROT_UTINT_RECOVERY_ADDR,config_values->UTINT.recvry);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_RECOVERY_TIME_ADDR,config_values->prot_recvry_time);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u2(BQ76952_PROT_HWD_DELAY_ADDR,config_values->prot_HWD_delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_LOAD_DET_ACTIVE_TIME_ADDR,config_values->load_detect.active_time);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u1(BQ76952_PROT_LOAD_DET_RETRY_DELAY_ADDR,config_values->load_detect.retry_delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u2(BQ76952_PROT_LOAD_DET_TIMEOUT_ADDR,config_values->load_detect.timeout);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i2(BQ76952_PROT_PTO_CHG_THRESHOLD_ADDR,config_values->PTO.charge_threshold);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_u2(BQ76952_PROT_PTO_DELAY_ADDR,config_values->PTO.delay);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }

    ret = bq76952_subcmd_write_i2(BQ76952_PROT_PTO_RESET_ADDR,config_values->PTO.reset);
    if(ret != 0){
        return DRV_COMM_ERROR;
    }
 
    return DRV_SUCCESS;
}

en_bq76952_retStatus_t bq76952_setconfig_current_threshold(st_bq76952_Current_Thr_t *p_current_thr)
{
    if(DRV_SUCCESS != bq76952_datamem_write_i2(BQ76952_SET_CHG_CURR_TH_ADDR, p_current_thr->chg_Current_Thr))
    {
        return DRV_COMM_ERROR;
    }

    if(DRV_SUCCESS != bq76952_datamem_write_i2(BQ76952_SET_DSG_CURR_TH_ADDR, p_current_thr->dsg_Current_Thr))
    {
        return DRV_COMM_ERROR;
    }

    return DRV_SUCCESS;
}

en_bq76952_retStatus_t bq76952_setconfig_cellbal(st_bq76952_CellBalancing_t *p_cellBalConfig)
{
    en_bq76952_retStatus_t retval = DRV_SUCCESS;
    int8_t *ptr_8bit = (int8_t *)p_cellBalConfig;
    uint16_t *ptr_16bit = (uint16_t *)&p_cellBalConfig->activeCells;

    retval = bq76952_subcmd_write_u2(BQ76952_SUBCMD_CB_ACTIVE_CELLS, *ptr_16bit);
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }

    if(!p_cellBalConfig->CellBal_Host_Auto)
    {
        p_cellBalConfig->CellBal_CB_CHG = 0;
        p_cellBalConfig->CellBal_CB_RLX = 0;
    }

    retval = bq76952_datamem_write_u1(BQ76952_SET_CBAL_CONF_ADDR, *ptr_8bit);
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }

    retval = bq76952_datamem_write_i1(BQ76952_SET_CBAL_MAX_CELL_TEMP_ADDR, p_cellBalConfig->CellBal_MaxCellTemp);
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }
    retval = bq76952_datamem_write_i1(BQ76952_SET_CBAL_MIN_CELL_TEMP_ADDR, p_cellBalConfig->CellBal_MinCellTemp);
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }
    retval = bq76952_datamem_write_i1(BQ76952_SET_CBAL_MAX_INT_TEMP_ADDR, p_cellBalConfig->CellBal_MaxIntrTemp);
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }

    retval = bq76952_datamem_write_u1(BQ76952_SET_CBAL_INTERVAL_ADDR, p_cellBalConfig->CellBal_Interval);  //done
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }

    retval = bq76952_datamem_write_u1(BQ76952_SET_CBAL_MAX_CELLS_ADDR, p_cellBalConfig->CellBal_MaxCells); //done
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }

    retval = bq76952_datamem_write_i2(BQ76952_SET_CBAL_CHG_MIN_CELL_V_ADDR, p_cellBalConfig->CellBal_MinCell_V_Ch);
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }
    
    retval = bq76952_datamem_write_u1(BQ76952_SET_CBAL_CHG_MIN_DELTA_ADDR, p_cellBalConfig->CellBal_MinDelta_Ch); //done
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }
    retval = bq76952_datamem_write_u1(BQ76952_SET_CBAL_CHG_STOP_DELTA_ADDR, p_cellBalConfig->CellBal_StopDelta_Ch); //done
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }

    retval = bq76952_datamem_write_i2(BQ76952_SET_CBAL_RLX_MIN_CELL_V_ADDR, p_cellBalConfig->CellBal_MinCell_V_Rx);
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }
    
    retval = bq76952_datamem_write_u1(BQ76952_SET_CBAL_RLX_MIN_DELTA_ADDR, p_cellBalConfig->CellBal_MinDelta_Rx); //done
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }
    retval = bq76952_datamem_write_u1(BQ76952_SET_CBAL_RLX_STOP_DELTA_ADDR, p_cellBalConfig->CellBal_StopDelta_Rx); //done
    if(retval)
    {
        //bq76952_Exit_ConfigUpdateMode();
        return DRV_CONFIG_FAIL;
    }

    // bq76952_write_bytes(BQ76952_CMD_ALARM_ENABLE, (uint8_t *)&bq_alarm.AlarmEnable, 2);
    // k_msleep(5);
    return retval; 
}

/***************** END BQ76952 Configuration */

#ifdef BQ76952_ALERT_PIN_CONFIG_INTERRUPT
void bq76952_Alert_CallBack(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
	int state = 0;
    int ret;
    uint16_t alertStatus = 0;
    uint8_t clearFlags = 0;

	printk("Got Alert from bq76952");
	state = gpio_pin_get_dt(&bq_alert);
	printk("isr alert state: %d\n", state);

    ret = bq76952_direct_read_u2(BQ76952_CMD_ALARM_STATUS, &alertStatus);
    if(!ret) //tbd
    {
        isFullScanComplete = (uint8_t)((alertStatus >> 7) & 0x01);
        clearFlags = (0x01 << 7);
        bq76952_write_bytes(0x66, (uint8_t *)&clearFlags, 2);
    }
    else
    {
        isFullScanComplete = 0;
    }
}
#endif

/************** END BQ76952 Driver Private APIs *****/