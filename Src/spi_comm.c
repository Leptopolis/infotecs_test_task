#include "spi_comm.h"
#include "main.h"
#include "config.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include <string.h>

extern SPI_HandleTypeDef hspi1;
static SemaphoreHandle_t spi_sem = NULL;

void spi_comm_init(void) {
    spi_sem = xSemaphoreCreateBinary();
}

SemaphoreHandle_t get_spi_semaphore(void) {
    return spi_sem;
}

void spi_send_chunk(uint8_t *tx, uint8_t *rx, uint32_t size) {
    HAL_StatusTypeDef status = HAL_SPI_TransmitReceive_DMA(&hspi1, tx, rx, size);
    if (status != HAL_OK) {
        xSemaphoreGive(spi_sem);
    }
}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi) {
    if (hspi->Instance == SPI1) {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreGiveFromISR(spi_sem, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

void HAL_SPI_TxRxErrorCallback(SPI_HandleTypeDef *hspi) {
    if (hspi->Instance == SPI1) {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreGiveFromISR(spi_sem, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}