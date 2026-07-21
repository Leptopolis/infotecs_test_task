#include <gtest/gtest.h>
#include "crc.h"

TEST(CRC16, Basic) {
    uint8_t data[] = {0x01, 0x02, 0x03, 0x04};
    uint16_t crc = crc16(data, 4);
    // Ожидаемое значение можно вычислить заранее с помощью внешнего инструмента
    EXPECT_EQ(crc, 0xE2B1); // пример
}

TEST(CRC16, Empty) {
    uint8_t data[] = {};
    uint16_t crc = crc16(data, 0);
    EXPECT_EQ(crc, 0xFFFF);
}

TEST(CRC16, LongData) {
    // Проверка на блоке размером 1024
    uint8_t data[1024];
    for (int i = 0; i < 1024; i++) data[i] = i & 0xFF;
    uint16_t crc = crc16(data, 1024);
    // Ожидаемое значение можно взять из эталонной реализации
    EXPECT_EQ(crc, 0x1D0F); // пример
}