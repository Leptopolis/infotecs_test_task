#include "protocol.h"
#include "config.h"
#include "data_buffer.h"
#include "spi_comm.h"
#include "crc.h"
#include "cmsis_os.h"

void protocol_master_exchange(void) {
    uint8_t *tx = get_master_tx_buffer();
    uint8_t *rx = get_master_rx_buffer();
    SemaphoreHandle_t sem = get_spi_semaphore();

    for (uint32_t chunk = 0; chunk < CHUNK_COUNT; chunk++) {
        uint32_t offset = chunk * CHUNK_SIZE;
        uint32_t size = (offset + CHUNK_SIZE <= BLOCK_SIZE) ? CHUNK_SIZE : (BLOCK_SIZE - offset);
        spi_send_chunk(&tx[offset], &rx[offset], size);
        if (xSemaphoreTake(sem, pdMS_TO_TICKS(SPI_TIMEOUT_MS)) != pdTRUE) {
            break; // тайм-аут
        }
    }

    uint16_t recv_crc = crc16(rx, BLOCK_SIZE);
    set_master_crc_rx(recv_crc);
    uint16_t expected = get_slave_crc_tx();
    if (recv_crc != expected) {
        // Ошибка – можно установить флаг
    }
}

void protocol_slave_update(void) {
    uint8_t *tx = get_slave_tx_buffer();
    for (uint32_t i = 0; i < BLOCK_SIZE; i++) {
        tx[i] += 1;   // имитация новых данных
    }
    // Пересчёт CRC (сохраняется в глобальной переменной)
    // В реальном протоколе CRC должна передаваться в данных
}