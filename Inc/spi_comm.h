#ifndef SPI_COMM_H
#define SPI_COMM_H

#include <stdint.h>
#include "FreeRTOS.h"
#include "semphr.h"

void spi_comm_init(void);
void spi_send_chunk(uint8_t *tx, uint8_t *rx, uint32_t size);
SemaphoreHandle_t get_spi_semaphore(void);

#endif