#include "data_buffer.h"
#include "crc.h"
#include <string.h>

static uint8_t master_tx[BLOCK_SIZE];
static uint8_t master_rx[BLOCK_SIZE];
static uint8_t slave_tx[BLOCK_SIZE];
static uint8_t slave_rx[BLOCK_SIZE];

static uint16_t master_crc_tx = 0;
static uint16_t slave_crc_tx = 0;
static uint16_t master_crc_rx = 0;
static uint16_t slave_crc_rx = 0;

void init_data_buffers(void) {
    for (uint32_t i = 0; i < BLOCK_SIZE; i++) {
        master_tx[i] = (uint8_t)(i & 0xFF);
        slave_tx[i]  = (uint8_t)((i + 0x55) & 0xFF);
    }
    master_crc_tx = crc16(master_tx, BLOCK_SIZE);
    slave_crc_tx  = crc16(slave_tx, BLOCK_SIZE);
}

uint8_t* get_master_tx_buffer(void) { return master_tx; }
uint8_t* get_master_rx_buffer(void) { return master_rx; }
uint8_t* get_slave_tx_buffer(void) { return slave_tx; }
uint8_t* get_slave_rx_buffer(void) { return slave_rx; }

uint16_t get_master_crc_tx(void) { return master_crc_tx; }
uint16_t get_slave_crc_tx(void) { return slave_crc_tx; }
void set_master_crc_rx(uint16_t crc) { master_crc_rx = crc; }
void set_slave_crc_rx(uint16_t crc) { slave_crc_rx = crc; }