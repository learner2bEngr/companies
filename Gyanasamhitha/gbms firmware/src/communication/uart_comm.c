#include <stdio.h>
#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <app_version.h>
#include <gbms_log.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <errno.h>
#include <zephyr/sys/ring_buffer.h>

#include <uart_comm.h>
#define UART_DEVICE_NODE DT_CHOSEN(host_interface)

const struct device * const uart_dev = DEVICE_DT_GET(UART_DEVICE_NODE);

extern void packet_extraction(uint8_t *raw_data, uint32_t raw_data_len);
extern struct ring_buf rx_comm_pkt;



#define TX_BUFF_SIZE (256)
#define RX_BUFF_SIZE (96)




UART_BUF_DECLARE(uart_pkt, TX_BUFF_SIZE, RX_BUFF_SIZE);

// Function to send data asynchronously
static int uart_send(const uint8_t *data, size_t len) 
{
    int err = uart_tx(uart_dev, data, len, 100000U);
    // SYS_FOREVER_MS
    if (err) {
        printk("UART TX error\n");
    }
    return err;
}

/* Callback function for UART events */
static void uart_event_handler(const struct device *dev, struct uart_event *evt,
                                     void *user_data) 
{
    switch (evt->type) {
        case UART_TX_DONE:
            /*  Transmission completed 
                Occurs when the entire TX buffer has been transmitted. 
                Useful for freeing up or reusing the TX buffer.
            */
            break;

        case UART_TX_ABORTED:
            /* Transmission aborted 
                Transmission could be aborted due to timeout or a call 
                to uart_tx_abort(). 
                You might want to reset or reallocate your TX buffer here.
            */
            printk("Transmission aborted\n");
            break;

        case UART_RX_RDY:
            /* Data received 
                Triggered when data is ready for processing. 
                This event can occur multiple times for the same buffer, 
                especially when receiving continuous data.
            */
            packet_extraction(&evt->data.rx.buf[evt->data.rx.offset],
                                evt->data.rx.len);


            break;

        case UART_RX_BUF_REQUEST:
            /* Driver requests next buffer for continuous reception */
            /* Provide next buffer using uart_rx_buf_rsp() if available */
            /* The driver requests the next buffer for continuous reception. 
                Respond to this by providing the next buffer using 
                uart_rx_buf_rsp()
            */


            int status = 0xff;  

            status = uart_rx_buf_rsp(dev, uart_pkt.next_rx_idx, 
                                        (uart_pkt.rxsize>>1));

            uint8_t*  temp_addr =  uart_pkt.next_rx_idx;
            uart_pkt.next_rx_idx = uart_pkt.curr_rx_idx;
            uart_pkt.curr_rx_idx = temp_addr;


            
            break;

        case UART_RX_BUF_RELEASED:
            /* Buffer is no longer used by UART driver 
                Indicates the buffer is no longer used by the UART driver 
                and can be reused or freed.
            */
            printk("\nBuffer released\n");
            break;

        case UART_RX_DISABLED:
            /* RX has been disabled and can be reenabled 
                This event is useful for resetting the RX state 
                or reallocating resources.
            */
            printk("\nRX disabled\n");
            break;

        case UART_RX_STOPPED:
            /* RX has stopped due to an external event 
                RX has stopped due to an external event, like a line break 
                or buffer overflow. 
                It's often followed by UART_RX_DISABLED
            */
            printk("\nRX stopped\n");
            break;

        default:
            printk("Unknown UART event\n");
            break;
    }
    return;
}

/* Function to initialize UART device and set the callback */
void uart_init(void) 
{
    int err = 0;
    if (!device_is_ready(uart_dev)) 
    {
        printk("UART device not ready\n");
        return;
    }

    err = uart_callback_set(uart_dev, uart_event_handler, NULL);
    if (err) 
    {
        printk("Failed to set UART callback\n");
    }

    err = uart_rx_enable(uart_dev, uart_pkt.curr_rx_idx, (uart_pkt.rxsize >> 1)
                            , 50000U);
    if (err) 
    {
        printk("Error: Cannot enable RX.\n\r");
        printk("err = %d",err);
        printk("---------------\r\n");
    }   

    return;
}



void uart_transmit(void)
{
        // Example data to send

        
    const char *msg = "Hello Zephyr! prasanna \r\n";
    uart_send(msg, strlen(msg));
    return;
}

