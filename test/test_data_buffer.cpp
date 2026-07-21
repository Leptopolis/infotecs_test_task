#include <gtest/gtest.h>
#include "data_buffer.h"
#include <cstring>

TEST(DataBuffer, Init) {
    init_data_buffers();
    uint8_t *master_tx = get_master_tx_buffer();
    uint8_t *slave_tx = get_slave_tx_buffer();

    // Проверка, что данные заполнены по паттерну
    EXPECT_EQ(master_tx[0], 0);
    EXPECT_EQ(master_tx[255], 255);
    EXPECT_EQ(slave_tx[0], 0x55);
    EXPECT_EQ(slave_tx[255], 0x55 + 255);
}

TEST(DataBuffer, CRC) {
    init_data_buffers();
    uint16_t master_crc = get_master_crc_tx();
    uint16_t slave_crc = get_slave_crc_tx();

    // Пересчитаем CRC и сравним
    uint8_t *master_tx = get_master_tx_buffer();
    uint16_t crc_calc = crc16(master_tx, BLOCK_SIZE);
    EXPECT_EQ(master_crc, crc_calc);
}