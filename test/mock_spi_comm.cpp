#include "spi_comm.h"
#include <cstdint>
#include <cstring>

// Статические данные для эмуляции SPI
static uint8_t *mock_tx_buf = nullptr;
static uint8_t *mock_rx_buf = nullptr;
static uint32_t mock_size = 0;
static bool mock_spi_complete = false;

void spi_comm_init(void) {
    // Ничего не делаем
}

void spi_send_chunk(uint8_t *tx, uint8_t *rx, uint32_t size) {
    // Сохраняем указатели и размер для проверки в тестах
    mock_tx_buf = tx;
    mock_rx_buf = rx;
    mock_size = size;

    // Эмулируем передачу: просто копируем данные из tx в rx (полный дуплекс)
    // Для тестов можно симулировать, что на приём приходят данные от слейва
    // По умолчанию копируем tx (эхо), но тесты могут переопределить поведение
    memcpy(rx, tx, size);

    // Устанавливаем флаг завершения (семафор дадим позже)
    mock_spi_complete = true;
}

SemaphoreHandle_t get_spi_semaphore(void) {
    // Возвращаем заглушку, но семафор мы не используем, а просто проверяем флаги
    return (SemaphoreHandle_t)1; // не NULL
}