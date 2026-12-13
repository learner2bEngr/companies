#include <stdio.h>
#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <app_version.h>
#include <gbms_log.h>

#ifndef __PROTOCOL_H__  
#define __PROTOCOL_H__

#define COMM_HEADER (0xAACC3355U)
#define COMM_HEADER_SIZE sizeof(COMM_HEADER)
#define LEN_LENGTH (4U)
#define SRC_ID_LENGTH (2U)
#define DST_ID_LENGTH (2U)
#define CMD_ID_LENGTH (4U)
#define CHK_SUM_LENGTH (4U)
#define MAX_RX_PKT_SIZE (48U)

typedef enum
{
    WAIT_FOR_HEADER,
    WAIT_FOR_SRC_ID,
    WAIT_FOR_DST_ID,
    WAIT_FOR_LENGTH,
    WAIT_FOR_CMD_ID,
    WAIT_FOR_DATA,
    WAIT_FOR_CHECKSUM
}parse_state;

typedef enum 
{
    H_BEAT,          // heart_beat
    GET_MEAS,        // get_measurement
    BAL_CTRL,        // balancing_control
    PWR_ON_PKT,      // power_on_packet
    CNFG,            // configuration
    DIAG_PKT,        // diagnostic_packet
    SET_TIME,        // set_time
    SOFT_RST,        // soft_reset
    SP_REG_VALUE,    // specific_reg_value
    DATA_PKT,         // data_packet
    MAX_CMD_ID
} cmds_id_t;

typedef struct comm_pkt_s
{
    uint32_t    hdr;
    uint32_t    pkt_len;
    uint16_t    src_id;
    uint16_t    dst_id;
    cmds_id_t   cmd_id;
    uint8_t     data[MAX_RX_PKT_SIZE];
    uint32_t    chk_sum;
}comm_pkt_t;

typedef struct pkt_extract_s
{
    parse_state extract_state;
    uint32_t in_process;
    uint32_t hdr_len;
    uint32_t len_len;
    uint32_t src_id_len;
    uint32_t dst_id_len;
    uint32_t cmd_id_len;
    uint32_t data_len;
    uint32_t data_recv_len;
    uint32_t chksum_len;

}pkt_extract_t;

uint32_t checksum(uint8_t *data, size_t length);
uint32_t crc32(uint8_t *data, size_t length);
void packet_extraction(uint8_t *raw_data, uint32_t raw_data_len);


#endif

