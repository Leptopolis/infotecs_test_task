#ifndef DATA_BUFFER_H
#define DATA_BUFFER_H

#include <stdint.h>
#include "config.h"

void init_data_buffers(void);
uint8_t* get_master_tx_buffer(void);
uint8_t* get_master_rx_buffer(void);
uint8_t* get_slave_tx_buffer(void);
uint8_t* get_slave_rx_buffer(void);

uint16_t get_master_crc_tx(void);
uint16_t get_slave_crc_tx(void);
void set_master_crc_rx(uint16_t crc);
void set_slave_crc_rx(uint16_t crc);

#endif