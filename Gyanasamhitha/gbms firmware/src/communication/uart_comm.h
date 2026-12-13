#include <stdio.h>
#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <app_version.h>
#include <gbms_log.h>
#include <zephyr/drivers/uart.h>


#ifndef __UART_COMM_H__  
#define __UART_COMM_H__

void uart_init(void); 

void uart_transmit(void);

/** @cond INTERNAL_HIDDEN */
/* The limit is used by algorithm for distinguishing between empty and full
 * state.
 */
#define UART_BUFF_MAX_SIZE 256U 

#define UART_BUFF_SIZE_ASSERT_MSG \
	"Size too big"


#define TX_BUFF_MAX_SIZE (256)
#define RX_BUFF_MAX_SIZE (256)


typedef struct uart_comm_s{
    uint8_t *tx_buf;
    uint8_t *rx_buf;
	uint8_t *curr_rx_idx;
	uint8_t *next_rx_idx;
    uint32_t txsize;
    uint32_t rxsize;
}uart_comm_t;

#define UART_BUF_DECLARE(name, tx_size8, rx_size8) \
	BUILD_ASSERT(tx_size8 <= TX_BUFF_MAX_SIZE,\
		UART_BUFF_SIZE_ASSERT_MSG); \
	BUILD_ASSERT(rx_size8 <= RX_BUFF_MAX_SIZE,\
		UART_BUFF_SIZE_ASSERT_MSG); \
	static uint8_t __noinit _uart_buf_tx_##name[tx_size8]; \
    static uint8_t __noinit _uart_buf_rx_##name[rx_size8]; \
	uart_comm_t name = { \
		.tx_buf = _uart_buf_tx_##name, \
        .rx_buf = _uart_buf_rx_##name, \
		.txsize = tx_size8, \
        .rxsize = rx_size8, \
		.curr_rx_idx = &_uart_buf_rx_##name[0] , \
		.next_rx_idx = &_uart_buf_rx_##name[rx_size8 >> 1] \
	}

#endif