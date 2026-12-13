/****
 * 
*/
#ifndef GBMS_BQ76952_DRIVER_REGISTER_H_
#define GBMS_BQ76952_DRIVER_REGISTER_H_


#include<stdint.h>
#include<stdio.h>


/* DIRECT COMMANDS */

#define  BQ76952_CMD_CTRL_STATUS       (uint8_t)0x00
#define  BQ76952_CMD_SAFETY_ALERT_A    (uint8_t)0x02
#define  BQ76952_CMD_SAFETY_STATUS_A   (uint8_t)0x03
#define  BQ76952_CMD_SAFETY_ALERT_B    (uint8_t)0x04
#define  BQ76952_CMD_SAFETY_STATUS_B   (uint8_t)0x05
#define  BQ76952_CMD_SAFETY_ALERT_C    (uint8_t)0x06
#define  BQ76952_CMD_SAFETY_STATUS_C   (uint8_t)0x07
#define  BQ76952_CMD_PF_ALERT_A        (uint8_t)0x0A
#define  BQ76952_CMD_PF_STATUS_A       (uint8_t)0x0B
#define  BQ76952_CMD_PF_ALERT_B        (uint8_t)0x0C
#define  BQ76952_CMD_PF_STATUS_B       (uint8_t)0x0D
#define  BQ76952_CMD_PF_ALERT_C        (uint8_t)0x0E
#define  BQ76952_CMD_PF_STATUS_C       (uint8_t)0x0F
#define  BQ76952_CMD_PF_ALERT_D        (uint8_t)0x10
#define  BQ76952_CMD_PF_STATUS_D       (uint8_t)0x11
#define  BQ76952_CMD_BATTERY_STATUS    (uint8_t)0x12
#define  BQ76952_CMD_VOLTAGE_CELL_1    (uint8_t)0x14
#define  BQ76952_CMD_VOLTAGE_CELL_2    (uint8_t)0x16
#define  BQ76952_CMD_VOLTAGE_CELL_3    (uint8_t)0x18
#define  BQ76952_CMD_VOLTAGE_CELL_4    (uint8_t)0x1A
#define  BQ76952_CMD_VOLTAGE_CELL_5    (uint8_t)0x1C
#define  BQ76952_CMD_VOLTAGE_CELL_6    (uint8_t)0x1E
#define  BQ76952_CMD_VOLTAGE_CELL_7    (uint8_t)0x20
#define  BQ76952_CMD_VOLTAGE_CELL_8    (uint8_t)0x22
#define  BQ76952_CMD_VOLTAGE_CELL_9    (uint8_t)0x24
#define  BQ76952_CMD_VOLTAGE_CELL_10   (uint8_t)0x26
#define  BQ76952_CMD_VOLTAGE_CELL_11   (uint8_t)0x28
#define  BQ76952_CMD_VOLTAGE_CELL_12   (uint8_t)0x2A
#define  BQ76952_CMD_VOLTAGE_CELL_13   (uint8_t)0x2C
#define  BQ76952_CMD_VOLTAGE_CELL_14   (uint8_t)0x2E
#define  BQ76952_CMD_VOLTAGE_CELL_15   (uint8_t)0x30
#define  BQ76952_CMD_VOLTAGE_CELL_16   (uint8_t)0x32
#define  BQ76952_CMD_VOLTAGE_STACK     (uint8_t)0x34
#define  BQ76952_CMD_VOLTAGE_PACK      (uint8_t)0x36
#define  BQ76952_CMD_VOLTAGE_LD        (uint8_t)0x38
#define  BQ76952_CMD_CURRENT_CC2       (uint8_t)0x3A
#define  BQ76952_CMD_SUBCMD_LOWER      (uint8_t)0x3E
#define  BQ76952_CMD_SUBCMD_UPPER      (uint8_t)0x3F
#define  BQ76952_SUBCMD_DATA_START     (uint8_t)0x40
#define  BQ76952_SUBCMD_DATA_CHECKSUM  (uint8_t)0x60
#define  BQ76952_SUBCMD_DATA_LENGTH    (uint8_t)0x61
#define  BQ76952_CMD_ALARM_STATUS      (uint8_t)0x62
#define  BQ76952_CMD_ALARM_RAW_STATUS  (uint8_t)0x64
#define  BQ76952_CMD_ALARM_ENABLE      (uint8_t)0x66
#define  BQ76952_CMD_TEMP_INT          (uint8_t)0x68
#define  BQ76952_CMD_TEMP_CFETOFF      (uint8_t)0x6A
#define  BQ76952_CMD_TEMP_DFETOFF      (uint8_t)0x6C
#define  BQ76952_CMD_TEMP_ALERT        (uint8_t)0x6E
#define  BQ76952_CMD_TEMP_TS1          (uint8_t)0x70
#define  BQ76952_CMD_TEMP_TS2          (uint8_t)0x72
#define  BQ76952_CMD_TEMP_TS3          (uint8_t)0x74
#define  BQ76952_CMD_TEMP_HDQ          (uint8_t)0x76
#define  BQ76952_CMD_TEMP_DCHG         (uint8_t)0x78
#define  BQ76952_CMD_TEMP_DDSG         (uint8_t)0x7A
#define  BQ76952_CMD_FET_STATUS        (uint8_t)0x7F



/* command-only subcommands */

#define  BQ76952_SUBCMD_EXIT_DEEPSLEEP      (uint16_t)0x000E
#define  BQ76952_SUBCMD_DEEPSLEEP           (uint16_t)0x000F
#define  BQ76952_SUBCMD_SHUTDOWN            (uint16_t)0x0010
#define  BQ76952_SUBCMD_RESET               (uint16_t)0x0012
#define  BQ76952_SUBCMD_PDSGTEST            (uint16_t)0x001C
#define  BQ76952_SUBCMD_FUSE_TOGGLE         (uint16_t)0x001D
#define  BQ76952_SUBCMD_PCHGTEST            (uint16_t)0x001E
#define  BQ76952_SUBCMD_CHGTEST             (uint16_t)0x001F
#define  BQ76952_SUBCMD_DSGTEST             (uint16_t)0x0020
#define  BQ76952_SUBCMD_FET_ENABLE          (uint16_t)0x0022
#define  BQ76952_SUBCMD_PF_ENABLE           (uint16_t)0x0024
#define  BQ76952_SUBCMD_SEAL                (uint16_t)0x0030
#define  BQ76952_SUBCMD_RESET_PASSQ         (uint16_t)0x0082
#define  BQ76952_SUBCMD_PTO_RECOVER         (uint16_t)0x008A
#define  BQ76952_SUBCMD_SET_CFGUPDATE       (uint16_t)0x0090
#define  BQ76952_SUBCMD_EXIT_CFGUPDATE      (uint16_t)0x0092
#define  BQ76952_SUBCMD_DSG_PDSG_OFF        (uint16_t)0x0093
#define  BQ76952_SUBCMD_CHG_PCHG_OFF        (uint16_t)0x0094
#define  BQ76952_SUBCMD_ALL_FETS_OFF        (uint16_t)0x0095
#define  BQ76952_SUBCMD_ALL_FETS_ON         (uint16_t)0x0096
#define  BQ76952_SUBCMD_SLEEP_ENABLE        (uint16_t)0x0099
#define  BQ76952_SUBCMD_SLEEP_DISABLE       (uint16_t)0x009A
#define  BQ76952_SUBCMD_OCDL_RECOVER        (uint16_t)0x009B
#define  BQ76952_SUBCMD_SCDL_RECOVER        (uint16_t)0x009C
#define  BQ76952_SUBCMD_LOAD_DETECT_RESTART (uint16_t)0x009D
#define  BQ76952_SUBCMD_LOAD_DETECT_ON      (uint16_t)0x009E
#define  BQ76952_SUBCMD_LOAD_DETECT_OFF     (uint16_t)0x009F
#define  BQ76952_SUBCMD_CFETOFF_LO          (uint16_t)0x2800
#define  BQ76952_SUBCMD_DFETOFF_LO          (uint16_t)0x2801
#define  BQ76952_SUBCMD_ALERT_LO            (uint16_t)0x2802
#define  BQ76952_SUBCMD_HDQ_LO              (uint16_t)0x2806
#define  BQ76952_SUBCMD_DCHG_LO             (uint16_t)0x2807
#define  BQ76952_SUBCMD_DDSG_LO             (uint16_t)0x2808
#define  BQ76952_SUBCMD_CFETOFF_HI          (uint16_t)0x2810
#define  BQ76952_SUBCMD_DFETOFF_HI          (uint16_t)0x2811
#define  BQ76952_SUBCMD_ALERT_HI            (uint16_t)0x2812
#define  BQ76952_SUBCMD_HDQ_HI              (uint16_t)0x2816
#define  BQ76952_SUBCMD_DCHG_HI             (uint16_t)0x2817
#define  BQ76952_SUBCMD_DDSG_HI             (uint16_t)0x2818
#define  BQ76952_SUBCMD_PF_FORCE_A          (uint16_t)0x2857
#define  BQ76952_SUBCMD_PF_FORCE_B          (uint16_t)0x29A3
#define  BQ76952_SUBCMD_SWAP_COMM_MODE      (uint16_t)0x29BC
#define  BQ76952_SUBCMD_SWAP_TO_I2C         (uint16_t)0x29E7
#define  BQ76952_SUBCMD_SWAP_TO_SPI         (uint16_t)0x7C35
#define  BQ76952_SUBCMD_SWAP_TO_HDQ         (uint16_t)0x7C40


/* Subcommands with data */

#define  BQ76952_SUBCMD_DEVICE_NUMBER   (uint16_t)0x0001
#define  BQ76952_SUBCMD_FW_VERSION      (uint16_t)0x0002
#define  BQ76952_SUBCMD_HW_VERSION      (uint16_t)0x0003
#define  BQ76952_SUBCMD_IROM_SIG        (uint16_t)0x0004
#define  BQ76952_SUBCMD_STATIC_CFG_SIG  (uint16_t)0x0005
#define  BQ76952_SUBCMD_PREV_MACWRITE   (uint16_t)0x0007
#define  BQ76952_SUBCMD_DROM_SIG        (uint16_t)0x0009
#define  BQ76952_SUBCMD_SECURITY_KEYS   (uint16_t)0x0035
#define  BQ76952_SUBCMD_SAVED_PF_STATUS (uint16_t)0x0053
#define  BQ76952_SUBCMD_MFG_STATUS      (uint16_t)0x0057
#define  BQ76952_SUBCMD_MANU_DATA       (uint16_t)0x0070
#define  BQ76952_SUBCMD_DASTATUS1       (uint16_t)0x0071
#define  BQ76952_SUBCMD_DASTATUS2       (uint16_t)0x0072
#define  BQ76952_SUBCMD_DASTATUS3       (uint16_t)0x0073
#define  BQ76952_SUBCMD_DASTATUS4       (uint16_t)0x0074
#define  BQ76952_SUBCMD_DASTATUS5       (uint16_t)0x0075
#define  BQ76952_SUBCMD_DASTATUS6       (uint16_t)0x0076
#define  BQ76952_SUBCMD_DASTATUS7       (uint16_t)0x0077
#define  BQ76952_SUBCMD_CUV_SNAPSHOT    (uint16_t)0x0080
#define  BQ76952_SUBCMD_COV_SNAPSHOT    (uint16_t)0x0081
#define  BQ76952_SUBCMD_CB_ACTIVE_CELLS (uint16_t)0x0083
#define  BQ76952_SUBCMD_CB_SET_LVL      (uint16_t)0x0084
#define  BQ76952_SUBCMD_CBSTATUS1       (uint16_t)0x0085
#define  BQ76952_SUBCMD_CBSTATUS2       (uint16_t)0x0086
#define  BQ76952_SUBCMD_CBSTATUS3       (uint16_t)0x0087
#define  BQ76952_SUBCMD_FET_CONTROL     (uint16_t)0x0097
#define  BQ76952_SUBCMD_REG12_CONTROL   (uint16_t)0x0098
#define  BQ76952_SUBCMD_OTP_WR_CHECK    (uint16_t)0x00a0
#define  BQ76952_SUBCMD_OTP_WRITE       (uint16_t)0x00a1
#define  BQ76952_SUBCMD_READ_CAL1       (uint16_t)0xf081
#define  BQ76952_SUBCMD_CAL_CUV         (uint16_t)0xf090
#define  BQ76952_SUBCMD_CAL_COV         (uint16_t)0xf091

                /* DATA MEMORY */

/* calibration */

#define  BQ76952_CAL_VOLT_CELL1_GAIN_ADDR      (uint16_t)0x9180
#define  BQ76952_CAL_VOLT_CELL2_GAIN_ADDR      (uint16_t)0x9182
#define  BQ76952_CAL_VOLT_CELL3_GAIN_ADDR      (uint16_t)0x9184
#define  BQ76952_CAL_VOLT_CELL4_GAIN_ADDR      (uint16_t)0x9186
#define  BQ76952_CAL_VOLT_CELL5_GAIN_ADDR      (uint16_t)0x9188
#define  BQ76952_CAL_VOLT_CELL6_GAIN_ADDR      (uint16_t)0x918A
#define  BQ76952_CAL_VOLT_CELL7_GAIN_ADDR      (uint16_t)0x918C
#define  BQ76952_CAL_VOLT_CELL8_GAIN_ADDR      (uint16_t)0x918E
#define  BQ76952_CAL_VOLT_CELL9_GAIN_ADDR      (uint16_t)0x9190
#define  BQ76952_CAL_VOLT_CELL10_GAIN_ADDR     (uint16_t)0x9192
#define  BQ76952_CAL_VOLT_CELL11_GAIN_ADDR     (uint16_t)0x9194
#define  BQ76952_CAL_VOLT_CELL12_GAIN_ADDR     (uint16_t)0x9196
#define  BQ76952_CAL_VOLT_CELL13_GAIN_ADDR     (uint16_t)0x9198
#define  BQ76952_CAL_VOLT_CELL14_GAIN_ADDR     (uint16_t)0x919A
#define  BQ76952_CAL_VOLT_CELL15_GAIN_ADDR     (uint16_t)0x919C
#define  BQ76952_CAL_VOLT_CELL16_GAIN_ADDR     (uint16_t)0x919E
#define  BQ76952_CAL_VOLT_PACK_GAINADDR        (uint16_t)0x91A0
#define  BQ76952_CAL_VOLT_TOS_GAIN_ADDR        (uint16_t)0x91A2
#define  BQ76952_CAL_VOLT_LD_GAIN_ADDR         (uint16_t)0x91A4
#define  BQ76952_CAL_VOLT_ADC_GAIN_ADDR        (uint16_t)0x91A6
#define  BQ76952_CAL_CURR_CC_GAIN_ADDR         (uint16_t)0x91A8
#define  BQ76952_CAL_CURR_CAP_GAIN_ADDR        (uint16_t)0x91AC
#define  BQ76952_CAL_VCELL_OFFSET_ADDR         (uint16_t)0x91B0
#define  BQ76952_CAL_VDIV_OFFSET_ADDR          (uint16_t)0x91B2
#define  BQ76952_CAL_CURR_OFFSET_CC_ADDR       (uint16_t)0x91C6
#define  BQ76952_CAL_CURR_OFFSET_BOARD_ADDR    (uint16_t)0x91C8
#define  BQ76952_CAL_TEMP_INT_OFFSET_ADDR      (uint16_t)0x91CA
#define  BQ76952_CAL_TEMP_CFETOFF_OFFSET_ADDR  (uint16_t)0x91CB
#define  BQ76952_CAL_TEMP_DFETOFF_OFFSET_ADDR  (uint16_t)0x91CC
#define  BQ76952_CAL_TEMP_ALERT_OFFSET_ADDR    (uint16_t)0x91CD
#define  BQ76952_CAL_TEMP_TS1_OFFSET_ADDR      (uint16_t)0x91CE
#define  BQ76952_CAL_TEMP_TS2_OFFSET_ADDR      (uint16_t)0x91CF
#define  BQ76952_CAL_TEMP_TS3_OFFSET_ADDR      (uint16_t)0x91D0
#define  BQ76952_CAL_TEMP_HDQ_OFFSET_ADDR      (uint16_t)0x91D1
#define  BQ76952_CAL_TEMP_DCHG_OFFSET_ADDR     (uint16_t)0x91D2
#define  BQ76952_CAL_TEMP_DDSG_OFFSET_ADDR     (uint16_t)0x91D3
#define  BQ76952_CAL_INT_TEMP_GAIN_ADDR        (uint16_t)0x91E2
#define  BQ76952_CAL_INT_TEMP_BASE_OFFSET_ADDR (uint16_t)0x91E4
#define  BQ76952_CAL_INT_TEMP_MAX_AD_ADDR      (uint16_t)0x91E6
#define  BQ76952_CAL_INT_TEMP_MAX_TEMP_ADDR    (uint16_t)0x91E8
#define  BQ76952_CAL_18K_TEMP_COEFF_A1_ADDR    (uint16_t)0x91EA
#define  BQ76952_CAL_18K_TEMP_COEFF_A2_ADDR    (uint16_t)0x91EC
#define  BQ76952_CAL_18K_TEMP_COEFF_A3_ADDR    (uint16_t)0x91EE
#define  BQ76952_CAL_18K_TEMP_COEFF_A4_ADDR    (uint16_t)0x91F0
#define  BQ76952_CAL_18K_TEMP_COEFF_A5_ADDR    (uint16_t)0x91F2
#define  BQ76952_CAL_18K_TEMP_COEFF_B1_ADDR    (uint16_t)0x91F4
#define  BQ76952_CAL_18K_TEMP_COEFF_B2_ADDR    (uint16_t)0x91F6
#define  BQ76952_CAL_18K_TEMP_COEFF_B3_ADDR    (uint16_t)0x91F8
#define  BQ76952_CAL_18K_TEMP_COEFF_B4_ADDR    (uint16_t)0x91FA
#define  BQ76952_CAL_18K_TEMP_COEFF_ADC0_ADDR  (uint16_t)0x91FE
#define  BQ76952_CAL_180K_TEMP_COEFF_A1_ADDR   (uint16_t)0x9200
#define  BQ76952_CAL_180K_TEMP_COEFF_A2_ADDR   (uint16_t)0x9202
#define  BQ76952_CAL_180K_TEMP_COEFF_A3_ADDR   (uint16_t)0x9204
#define  BQ76952_CAL_180K_TEMP_COEFF_A4_ADDR   (uint16_t)0x9206
#define  BQ76952_CAL_180K_TEMP_COEFF_A5_ADDR   (uint16_t)0x9208
#define  BQ76952_CAL_180K_TEMP_COEFF_B1_ADDR   (uint16_t)0x920A
#define  BQ76952_CAL_180K_TEMP_COEFF_B2_ADDR   (uint16_t)0x920C
#define  BQ76952_CAL_180K_TEMP_COEFF_B3_ADDR   (uint16_t)0x920E
#define  BQ76952_CAL_180K_TEMP_COEFF_B4_ADDR   (uint16_t)0x9210
#define  BQ76952_CAL_180K_TEMP_COEFF_ADC0_ADDR (uint16_t)0x9214
#define  BQ76952_CAL_CUST_TEMP_COEFF_A1_ADDR   (uint16_t)0x9216
#define  BQ76952_CAL_CUST_TEMP_COEFF_A2_ADDR   (uint16_t)0x9218
#define  BQ76952_CAL_CUST_TEMP_COEFF_A3_ADDR   (uint16_t)0x921A
#define  BQ76952_CAL_CUST_TEMP_COEFF_A4_ADDR   (uint16_t)0x921C
#define  BQ76952_CAL_CUST_TEMP_COEFF_A5_ADDR   (uint16_t)0x921E
#define  BQ76952_CAL_CUST_TEMP_COEFF_B1_ADDR   (uint16_t)0x9220
#define  BQ76952_CAL_CUST_TEMP_COEFF_B2_ADDR   (uint16_t)0x9222
#define  BQ76952_CAL_CUST_TEMP_COEFF_B3_ADDR   (uint16_t)0x9224
#define  BQ76952_CAL_CUST_TEMP_COEFF_B4_ADDR   (uint16_t)0x9226
#define  BQ76952_CAL_CUST_TEMP_COEFF_RC0_ADDR  (uint16_t)0x9228
#define  BQ76952_CAL_CUST_TEMP_COEFF_ADC0_ADDR (uint16_t)0x922A
#define  BQ76952_CAL_CURR_CC_DEADBAND_ADDR     (uint16_t)0x922D
#define  BQ76952_CAL_CUV_TH_OVERRIDE_ADDR      (uint16_t)0x91D4
#define  BQ76952_CAL_COV_TH_OVERRIDE_ADDR      (uint16_t)0x91D6


/* Settings */

#define BQ76952_SET_FUSE_BLOW_VOLTAGE_ADDR     (uint16_t)0x9231
#define BQ76952_SET_FUSE_BLOW_TIMEOUT_ADDR     (uint16_t)0x9233
#define BQ76952_SET_CONF_POWER_ADDR            (uint16_t)0x9234
#define BQ76952_SET_CONF_REG12_ADDR            (uint16_t)0x9236
#define BQ76952_SET_CONF_REG0_ADDR             (uint16_t)0x9237
#define BQ76952_SET_CONF_HWD_REG_OPT_ADDR      (uint16_t)0x9238
#define BQ76952_SET_CONF_COMM_TYPE_ADDR        (uint16_t)0x9239
#define BQ76952_SET_CONF_I2C_ADDR_ADDR         (uint16_t)0x923A
#define BQ76952_SET_CONF_SPI_ADDR              (uint16_t)0x923C
#define BQ76952_SET_CONF_COMM_IDLE_ADDR        (uint16_t)0x923D
#define BQ76952_SET_CONF_CFETOFF_ADDR          (uint16_t)0x92FA
#define BQ76952_SET_CONF_DFETOFF_ADDR          (uint16_t)0x92FB
#define BQ76952_SET_CONF_ALERT_ADDR            (uint16_t)0x92FC
#define BQ76952_SET_CONF_TS1_ADDR              (uint16_t)0x92FD
#define BQ76952_SET_CONF_TS2_ADDR              (uint16_t)0x92FE
#define BQ76952_SET_CONF_TS3_ADDR              (uint16_t)0x92FF
#define BQ76952_SET_CONF_HDQ_ADDR              (uint16_t)0x9300
#define BQ76952_SET_CONF_DCHG_ADDR             (uint16_t)0x9301
#define BQ76952_SET_CONF_DDSG_ADDR             (uint16_t)0x9302
#define BQ76952_SET_CONF_DA_ADDR               (uint16_t)0x9303
#define BQ76952_SET_CONF_VCELL_MODE_ADDR       (uint16_t)0x9304
#define BQ76952_SET_CONF_CC3_SAMPLES_ADDR      (uint16_t)0x9307
#define BQ76952_SET_PROT_CONF_ADDR             (uint16_t)0x925F
#define BQ76952_SET_PROT_ENABLED_A_ADDR        (uint16_t)0x9261
#define BQ76952_SET_PROT_ENABLED_B_ADDR        (uint16_t)0x9262
#define BQ76952_SET_PROT_ENABLED_C_ADDR        (uint16_t)0x9263
#define BQ76952_SET_PROT_CHG_FET_A_ADDR        (uint16_t)0x9265
#define BQ76952_SET_PROT_CHG_FET_B_ADDR        (uint16_t)0x9266
#define BQ76952_SET_PROT_CHG_FET_C_ADDR        (uint16_t)0x9267
#define BQ76952_SET_PROT_DSG_FET_A_ADDR        (uint16_t)0x9269
#define BQ76952_SET_PROT_DSG_FET_B_ADDR        (uint16_t)0x926A
#define BQ76952_SET_PROT_DSG_FET_C_ADDR        (uint16_t)0x926B
#define BQ76952_SET_PROT_BODY_DIODE_TH_ADDR    (uint16_t)0x9273
#define BQ76952_SET_ALARM_DEFAULT_MASK_ADDR    (uint16_t)0x926D
#define BQ76952_SET_ALARM_SF_ALERT_MASK_A_ADDR (uint16_t)0x926F
#define BQ76952_SET_ALARM_SF_ALERT_MASK_B_ADDR (uint16_t)0x9270
#define BQ76952_SET_ALARM_SF_ALERT_MASK_C_ADDR (uint16_t)0x9271
#define BQ76952_SET_ALARM_PF_ALERT_MASK_A_ADDR (uint16_t)0x92C4
#define BQ76952_SET_ALARM_PF_ALERT_MASK_B_ADDR (uint16_t)0x92C5
#define BQ76952_SET_ALARM_PF_ALERT_MASK_C_ADDR (uint16_t)0x92C6
#define BQ76952_SET_ALARM_PF_ALERT_MASK_D_ADDR (uint16_t)0x92C7
#define BQ76952_SET_PF_ENABLED_A_ADDR          (uint16_t)0x92C0
#define BQ76952_SET_PF_ENABLED_B_ADDR          (uint16_t)0x92C1
#define BQ76952_SET_PF_ENABLED_C_ADDR          (uint16_t)0x92C2
#define BQ76952_SET_PF_ENABLED_D_ADDR          (uint16_t)0x92C3
#define BQ76952_SET_FET_OPTIONS_ADDR           (uint16_t)0x9308
#define BQ76952_SET_FET_CHG_PUMP_ADDR          (uint16_t)0x9309
#define BQ76952_SET_FET_PCHG_START_V_ADDR      (uint16_t)0x930A // mV
#define BQ76952_SET_FET_PCHG_STOP_V_ADDR       (uint16_t)0x930C // mV
#define BQ76952_SET_FET_PDSG_TIMEOUT_ADDR      (uint16_t)0x930E // 10 ms
#define BQ76952_SET_FET_PDSG_STOP_DV_ADDR      (uint16_t)0x930F // 10 mV
#define BQ76952_SET_DSG_CURR_TH_ADDR           (uint16_t)0x9310 // userA
#define BQ76952_SET_CHG_CURR_TH_ADDR           (uint16_t)0x9312 // userA
#define BQ76952_SET_OPEN_WIRE_CHECK_TIME_ADDR  (uint16_t)0x9314 // s
#define BQ76952_SET_INTERCONN_RES_1_ADDR       (uint16_t)0x9315 // mOhm
#define BQ76952_SET_INTERCONN_RES_2_ADDR       (uint16_t)0x9317 // mOhm
#define BQ76952_SET_INTERCONN_RES_3_ADDR       (uint16_t)0x9319 // mOhm
#define BQ76952_SET_INTERCONN_RES_4_ADDR       (uint16_t)0x931B // mOhm
#define BQ76952_SET_INTERCONN_RES_5_ADDR       (uint16_t)0x931D // mOhm
#define BQ76952_SET_INTERCONN_RES_6_ADDR       (uint16_t)0x931F // mOhm
#define BQ76952_SET_INTERCONN_RES_7_ADDR       (uint16_t)0x9321 // mOhm
#define BQ76952_SET_INTERCONN_RES_8_ADDR       (uint16_t)0x9323 // mOhm
#define BQ76952_SET_INTERCONN_RES_9_ADDR       (uint16_t)0x9325 // mOhm
#define BQ76952_SET_INTERCONN_RES_10_ADDR      (uint16_t)0x9327 // mOhm
#define BQ76952_SET_INTERCONN_RES_11_ADDR      (uint16_t)0x9329 // mOhm
#define BQ76952_SET_INTERCONN_RES_12_ADDR      (uint16_t)0x932B // mOhm
#define BQ76952_SET_INTERCONN_RES_13_ADDR      (uint16_t)0x932D // mOhm
#define BQ76952_SET_INTERCONN_RES_14_ADDR      (uint16_t)0x932F // mOhm
#define BQ76952_SET_INTERCONN_RES_15_ADDR      (uint16_t)0x9331 // mOhm
#define BQ76952_SET_INTERCONN_RES_16_ADDR      (uint16_t)0x9333 // mOhm
#define BQ76952_SET_MFG_STATUS_INIT_ADDR       (uint16_t)0x9343
#define BQ76952_SET_CBAL_CONF_ADDR             (uint16_t)0x9335
#define BQ76952_SET_CBAL_MIN_CELL_TEMP_ADDR    (uint16_t)0x9336 // °C
#define BQ76952_SET_CBAL_MAX_CELL_TEMP_ADDR    (uint16_t)0x9337 // °C
#define BQ76952_SET_CBAL_MAX_INT_TEMP_ADDR     (uint16_t)0x9338 // °C
#define BQ76952_SET_CBAL_INTERVAL_ADDR         (uint16_t)0x9339 // s
#define BQ76952_SET_CBAL_MAX_CELLS_ADDR        (uint16_t)0x933A
#define BQ76952_SET_CBAL_CHG_MIN_CELL_V_ADDR   (uint16_t)0x933B // mV
#define BQ76952_SET_CBAL_CHG_MIN_DELTA_ADDR    (uint16_t)0x933D // mV
#define BQ76952_SET_CBAL_CHG_STOP_DELTA_ADDR   (uint16_t)0x933E // mV
#define BQ76952_SET_CBAL_RLX_MIN_CELL_V_ADDR   (uint16_t)0x933F // mV
#define BQ76952_SET_CBAL_RLX_MIN_DELTA_ADDR    (uint16_t)0x9341 // mV
#define BQ76952_SET_CBAL_RLX_STOP_DELTA_ADDR   (uint16_t)0x9342 // mV


/* Power */

#define BQ76952_PWR_SHUTDOWN_CELL_V_ADDR         (uint16_t)0x923F // mV
#define BQ76952_PWR_SHUTDOWN_STACK_V_ADDR        (uint16_t)0x9241 // 10 mV
#define BQ76952_PWR_SHUTDOWN_LOW_V_DELAY_ADDR    (uint16_t)0x9243 // s
#define BQ76952_PWR_SHUTDOWN_TEMP_ADDR           (uint16_t)0x9244 // °C
#define BQ76952_PWR_SHUTDOWN_TEMP_DELAY_ADDR     (uint16_t)0x9245 // s
#define BQ76952_PWR_SHUTDOWN_FET_OFF_DELAY_ADDR  (uint16_t)0x9252 // 0.25 s
#define BQ76952_PWR_SHUTDOWN_CMD_DELAY_ADDR      (uint16_t)0x9253 // 0.25 s
#define BQ76952_PWR_SHUTDOWN_AUTO_TIME_ADDR      (uint16_t)0x9254 // min
#define BQ76952_PWR_SHUTDOWN_RAM_FAIL_TIME_ADDR  (uint16_t)0x9255 // s
#define BQ76952_PWR_SLEEP_CURRENT_ADDR           (uint16_t)0x9248 // mA
#define BQ76952_PWR_SLEEP_VOLTAGE_TIME_ADDR      (uint16_t)0x924A // s
#define BQ76952_PWR_SLEEP_WAKE_COMP_CURRENT_ADDR (uint16_t)0x924B // mA
#define BQ76952_PWR_SLEEP_HYST_TIME_ADDR         (uint16_t)0x924D // s
#define BQ76952_PWR_SLEEP_CHG_V_TH_ADDR          (uint16_t)0x924E // 10 mV
#define BQ76952_PWR_SLEEP_PACK_TOS_DELTA_ADDR    (uint16_t)0x9250 // 10 mV


/* System Data */

#define BQ76952_SYS_CONFIG_RAM_SIGNATURE_ADDR    (uint16_t)0x91E0


/* Protections */

#define BQ76952_PROT_CUV_THRESHOLD_ADDR          (uint16_t)0x9275 // 50.6 mV
#define BQ76952_PROT_CUV_DELAY_ADDR              (uint16_t)0x9276 // 3.3 ms
#define BQ76952_PROT_CUV_RECOV_HYST_ADDR         (uint16_t)0x927B // 50.6 mV
#define BQ76952_PROT_COV_THRESHOLD_ADDR          (uint16_t)0x9278 // 50.6 mV
#define BQ76952_PROT_COV_DELAY_ADDR              (uint16_t)0x9279 // 3.3 ms
#define BQ76952_PROT_COV_RECOV_HYST_ADDR         (uint16_t)0x927C // 50.6 mV
#define BQ76952_PROT_COVL_LATCH_LIMIT_ADDR       (uint16_t)0x927D
#define BQ76952_PROT_COVL_COUNTER_DEC_DELAY_ADDR (uint16_t)0x927E // s
#define BQ76952_PROT_COVL_RECOV_TIME_ADDR        (uint16_t)0x927F // s
#define BQ76952_PROT_OCC_THRESHOLD_ADDR          (uint16_t)0x9280 // 2 mV
#define BQ76952_PROT_OCC_DELAY_ADDR              (uint16_t)0x9281 // 3.3 ms
#define BQ76952_PROT_OCC_RECOVERY_ADDR           (uint16_t)0x9288 // mA
#define BQ76952_PROT_OCC_PACK_TOS_DELTA_ADDR     (uint16_t)0x92B0 // 10 mV
#define BQ76952_PROT_OCD1_THRESHOLD_ADDR         (uint16_t)0x9282 // 2 mV
#define BQ76952_PROT_OCD1_DELAY_ADDR             (uint16_t)0x9283 // 3.3 ms
#define BQ76952_PROT_OCD2_THRESHOLD_ADDR         (uint16_t)0x9284 // 2 mV
#define BQ76952_PROT_OCD2_DELAY_ADDR             (uint16_t)0x9285 // 3.3 ms
#define BQ76952_PROT_SCD_THRESHOLD_ADDR          (uint16_t)0x9286 // see SCD_threshold_setting
#define BQ76952_PROT_SCD_DELAY_ADDR              (uint16_t)0x9287 // 15 us
#define BQ76952_PROT_SCD_RECOV_TIME_ADDR         (uint16_t)0x9294 // s
#define BQ76952_PROT_OCD3_THRESHOLD_ADDR         (uint16_t)0x928A // userA
#define BQ76952_PROT_OCD3_DELAY_ADDR             (uint16_t)0x928C // s
#define BQ76952_PROT_OCD_RECOV_THRESHOLD_ADDR    (uint16_t)0x928D // mA
#define BQ76952_PROT_OCDL_LATCH_LIMIT_ADDR       (uint16_t)0x928F
#define BQ76952_PROT_OCDL_COUNTER_DEC_DELAY_ADDR (uint16_t)0x9290 // s
#define BQ76952_PROT_OCDL_RECOV_TIME_ADDR        (uint16_t)0x9291 // s
#define BQ76952_PROT_OCDL_RECOV_THRESHOLD_ADDR   (uint16_t)0x9292 // mA
#define BQ76952_PROT_SCDL_LATCH_LIMIT_ADDR       (uint16_t)0x9295
#define BQ76952_PROT_SCDL_COUNTER_DEC_DELAY_ADDR (uint16_t)0x9296 // s
#define BQ76952_PROT_SCDL_RECOV_TIME_ADDR        (uint16_t)0x9297 // s
#define BQ76952_PROT_SCDL_RECOV_THRESHOLD_ADDR   (uint16_t)0x9298 // mA
#define BQ76952_PROT_OTC_THRESHOLD_ADDR          (uint16_t)0x929A // °C
#define BQ76952_PROT_OTC_DELAY_ADDR              (uint16_t)0x929B // s
#define BQ76952_PROT_OTC_RECOVERY_ADDR           (uint16_t)0x929C // °C
#define BQ76952_PROT_OTD_THRESHOLD_ADDR          (uint16_t)0x929D // °C
#define BQ76952_PROT_OTD_DELAY_ADDR              (uint16_t)0x929E // s
#define BQ76952_PROT_OTD_RECOVERY_ADDR           (uint16_t)0x929F // °C
#define BQ76952_PROT_OTF_THRESHOLD_ADDR          (uint16_t)0x92A0 // °C
#define BQ76952_PROT_OTF_DELAY_ADDR              (uint16_t)0x92A1 // s
#define BQ76952_PROT_OTF_RECOVERY_ADDR           (uint16_t)0x92A2 // °C
#define BQ76952_PROT_OTINT_THRESHOLD_ADDR        (uint16_t)0x92A3 // °C
#define BQ76952_PROT_OTINT_DELAY_ADDR            (uint16_t)0x92A4 // s
#define BQ76952_PROT_OTINT_RECOVERY_ADDR         (uint16_t)0x92A5 // °C
#define BQ76952_PROT_UTC_THRESHOLD_ADDR          (uint16_t)0x92A6 // °C
#define BQ76952_PROT_UTC_DELAY_ADDR              (uint16_t)0x92A7 // s
#define BQ76952_PROT_UTC_RECOVERY_ADDR           (uint16_t)0x92A8 // °C
#define BQ76952_PROT_UTD_THRESHOLD_ADDR          (uint16_t)0x92A9 // °C
#define BQ76952_PROT_UTD_DELAY_ADDR              (uint16_t)0x92AA // s
#define BQ76952_PROT_UTD_RECOVERY_ADDR           (uint16_t)0x92AB // °C
#define BQ76952_PROT_UTINT_THRESHOLD_ADDR        (uint16_t)0x92AC // °C
#define BQ76952_PROT_UTINT_DELAY_ADDR            (uint16_t)0x92AD // °C
#define BQ76952_PROT_UTINT_RECOVERY_ADDR         (uint16_t)0x92AE // °C
#define BQ76952_PROT_RECOVERY_TIME_ADDR          (uint16_t)0x92AF // s
#define BQ76952_PROT_HWD_DELAY_ADDR              (uint16_t)0x92B2 // s
#define BQ76952_PROT_LOAD_DET_ACTIVE_TIME_ADDR   (uint16_t)0x92B4 // s
#define BQ76952_PROT_LOAD_DET_RETRY_DELAY_ADDR   (uint16_t)0x92B5 // s
#define BQ76952_PROT_LOAD_DET_TIMEOUT_ADDR       (uint16_t)0x92B6 // hrs
#define BQ76952_PROT_PTO_CHG_THRESHOLD_ADDR      (uint16_t)0x92BA // mA
#define BQ76952_PROT_PTO_DELAY_ADDR              (uint16_t)0x92BC // s
#define BQ76952_PROT_PTO_RESET_ADDR              (uint16_t)0x92BE // Ah


#endif /* GBMS_BQ76952_DRIVER_REGISTER_H_ */
