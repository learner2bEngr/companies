#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/ring_buffer.h>
#include <app_version.h>

#include <gbms_log.h>
#include <protocol.h>

#define TX_COMM_SIZE (128)
#define RX_COMM_SIZE (128)

RING_BUF_DECLARE(tx_comm_pkt,TX_COMM_SIZE);
RING_BUF_DECLARE(rx_comm_pkt,RX_COMM_SIZE);


uint32_t checksum(uint8_t *data, size_t length) {
    uint32_t sum = 0;
    for (size_t i = 0; i < length; i++) {
        sum += data[i];
    }
    return sum;
}

uint32_t crc32(uint8_t *data, size_t length) {
    uint32_t crc = 0xFFFFFFFF;  // Initial value
    for (size_t i = 0; i < length; i++) {
        crc ^= (uint32_t)data[i];  // XOR byte into least sig. byte of crc

        for (int j = 0; j < 8; j++) {  // Loop over each bit
            if (crc & 1) {
                // 0x04C11DB7 Polynomial used in most implementations
                crc = (crc >> 1) ^ 0x04C11DB7;  
            } else {
                crc >>= 1;
            }
        }
    }
    return ~crc;  // Final negation
}

void* memmem_embedded(const void* haystack, size_t haystack_len, 
                      const void* needle, size_t needle_len) {
    // Input validation: check for NULL pointers.
    if (!haystack || !needle) return NULL;
    
    // Handle the empty needle case.
    if (needle_len == 0) {
        return (void*)haystack; // Consistent with standard library behavior.
    }

    // If haystack is shorter than needle, return NULL.
    if (haystack_len < needle_len) {
        return NULL;
    }

    // Cast the void pointers to uint8_t pointers for byte-by-byte comparison.
    const uint8_t* h = (const uint8_t*)haystack;
    const uint8_t* n = (const uint8_t*)needle;

    // Loop through the haystack.
    for (size_t i = 0; i <= haystack_len - needle_len; i++) {
        size_t j;
        // Check for the needle in the haystack.
        for (j = 0; j < needle_len; j++) {
            if (h[i + j] != n[j]) {
                break; // If bytes don't match, break out of the inner loop.
            }
        }
        // If the whole needle was found, return the start position.
        if (j == needle_len) {
            return (void*)&h[i];
        }
    }

    // Return NULL if the needle was not found.
    return NULL;
}


// New function to handle repetitive byte processing
void process_packet_component(comm_pkt_t *pkt, pkt_extract_t *ext, uint32_t *bytes_left, uint8_t *data) {
    uint32_t bytes_processed = 0;

    while (*bytes_left > 0) {
        switch (ext->extract_state) {
            case WAIT_FOR_HEADER:
                // Process header bytes
                while (ext->hdr_len < COMM_HEADER_SIZE && *bytes_left > 0) {
                    pkt->hdr = (pkt->hdr << 8) | data[bytes_processed++];
                    ext->hdr_len++;
                    (*bytes_left)--;
                }
                // Check if the header is correct
                if (ext->hdr_len == COMM_HEADER_SIZE && pkt->hdr == COMM_HEADER) {
                    ext->extract_state = WAIT_FOR_LENGTH; // Move to next state
                    ext->in_process = 1;
                } else {
                    // Reset if header is incorrect
                    pkt->hdr = 0;
                    ext->hdr_len = 0;
                    ext->in_process = 0;
                }
                break;

            case WAIT_FOR_LENGTH:
                // Process length bytes
                while (ext->len_len < LEN_LENGTH && *bytes_left > 0) {
                    pkt->pkt_len = (pkt->pkt_len << 8) | data[bytes_processed++];
                    ext->len_len++;
                    (*bytes_left)--;
                }
                // Check if the length is correct
                if (ext->len_len == LEN_LENGTH && pkt->pkt_len <= MAX_RX_PKT_SIZE) {
                    ext->extract_state = WAIT_FOR_SRC_ID; // Move to next state
                } else {
                    // Reset if header is incorrect
                    pkt->hdr = 0;
                    ext->hdr_len = 0;
                    ext->in_process = 0;
                }
                break;

            case WAIT_FOR_SRC_ID:
                // Process source ID bytes
                while (ext->src_id_len < SRC_ID_LENGTH && *bytes_left > 0) {
                    pkt->src_id = (pkt->src_id << 8) | data[bytes_processed++];
                    ext->src_id_len++;
                    (*bytes_left)--;
                }
                // Check if the sourceid is correct
                if (ext->src_id_len == SRC_ID_LENGTH && pkt->src_id == 0x0000) {
                    ext->extract_state = WAIT_FOR_DST_ID; // Move to next state
                } else {
                    // Reset if header is incorrect
                    pkt->hdr = 0;
                    ext->hdr_len = 0;
                    ext->in_process = 0;
                }
                break;

            case WAIT_FOR_DST_ID:
                // Process destination ID bytes
                while (ext->dst_id_len < DST_ID_LENGTH && *bytes_left > 0) {
                    pkt->dst_id = (pkt->dst_id << 8) | data[bytes_processed++];
                    ext->dst_id_len++;
                    (*bytes_left)--;
                }
                // Check if the dst_id is correct
                if (ext->dst_id_len == DST_ID_LENGTH && pkt->dst_id >= 0x0000) {
                    ext->extract_state = WAIT_FOR_CMD_ID; // Move to next state
                } else {
                    // Reset if header is incorrect
                    pkt->hdr = 0;
                    ext->hdr_len = 0;
                    ext->in_process = 0;
                }
                break;

            case WAIT_FOR_CMD_ID:
                // Process command ID bytes
                while (ext->cmd_id_len < CMD_ID_LENGTH && *bytes_left > 0) {
                    pkt->cmd_id = (pkt->cmd_id << 8) | data[bytes_processed++];
                    ext->cmd_id_len++;
                    (*bytes_left)--;
                }
                // Check if the cmd is correct
                if (ext->cmd_id_len == CMD_ID_LENGTH && pkt->cmd_id < MAX_CMD_ID) {
                    ext->extract_state = WAIT_FOR_DATA; // Move to next state
                    ext->data_len = (pkt->pkt_len
                                            - ext->src_id_len
                                            - ext->dst_id_len
                                            - ext->cmd_id_len
                                            - CHK_SUM_LENGTH);
                    ext->data_recv_len = 0;                    
                } else {
                    // Reset if header is incorrect
                    pkt->hdr = 0;
                    ext->hdr_len = 0;
                    ext->in_process = 0;
                }
                break;

            case WAIT_FOR_DATA:
                // Process data bytes
                while (ext->data_recv_len < ext->data_len && *bytes_left > 0) {
                    pkt->data[ext->data_recv_len++] = data[bytes_processed++];
                    (*bytes_left)--;
                }
                // Check if the header is correct
                if (ext->data_recv_len == ext->data_len) {
                    ext->extract_state = WAIT_FOR_CHECKSUM; // Move to next state
                } else {
                    // Reset if header is incorrect
                    pkt->hdr = 0;
                    ext->hdr_len = 0;
                    ext->in_process = 0;
                }
                break;

            case WAIT_FOR_CHECKSUM:
                // Process checksum bytes
                while (ext->chksum_len < CHK_SUM_LENGTH && *bytes_left > 0) {
                    pkt->chk_sum = (pkt->chk_sum << 8) | data[bytes_processed++];
                    ext->chksum_len++;
                    (*bytes_left)--;
                }
                // Check if the checksum is correct
                if (ext->chksum_len == CHK_SUM_LENGTH && 
                    pkt->chk_sum == checksum((uint8_t*)&pkt->src_id, (pkt->pkt_len - CHK_SUM_LENGTH))) {
                    ext->hdr_len = 0;
                    ext->extract_state = WAIT_FOR_HEADER; // Move to next state
                } else {
                    // Reset if header is incorrect
                    pkt->hdr = 0;
                    ext->hdr_len = 0;
                    ext->in_process = 0;
                }
                break;

            default:
                ext->extract_state = WAIT_FOR_HEADER; // Reset state on undefined behavior
                break;
        }

        // If the packet processing is complete or an error occurred, break the loop
        if (ext->in_process == 0 || ext->extract_state == WAIT_FOR_HEADER) {
            break;
        }
    }
}

void packet_extraction(uint8_t *raw_data, uint32_t raw_data_len)
{
    static comm_pkt_t local_pkt = {0};
    static pkt_extract_t pkt_extract = {
        .extract_state = WAIT_FOR_HEADER,
        .in_process = 0,
        .hdr_len = 0,
        .src_id_len = 0,
        .dst_id_len = 0,
        .len_len = 0,
        .cmd_id_len = 0,
        .data_len = 0,
        .data_recv_len = 0,
        .chksum_len = 0
    };

    uint32_t num_bytes_recv = raw_data_len;

    while(num_bytes_recv) {
        // Process header and other components in a separate function to reduce duplication
        process_packet_component(&local_pkt, &pkt_extract, &num_bytes_recv, raw_data);

        // Early exit if the packet is fully processed or an error occurred
        if (pkt_extract.in_process == 0) {
            break;
        }
    }
    return;
}



