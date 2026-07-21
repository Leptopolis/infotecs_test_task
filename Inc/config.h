#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#define BLOCK_SIZE          (10 * 1024)      // 10 КБ
#define CHUNK_SIZE          64               // размер чанка SPI
#define CHUNK_COUNT         ((BLOCK_SIZE + CHUNK_SIZE - 1) / CHUNK_SIZE)

#define MASTER_FREQ_HZ      5
#define SLAVE_FREQ_HZ       3
#define MASTER_PERIOD_MS    (1000 / MASTER_FREQ_HZ)
#define SLAVE_PERIOD_MS     (1000 / SLAVE_FREQ_HZ)

#define SPI_TIMEOUT_MS      100

// Выбор роли: MASTER или SLAVE (определяется при компиляции)
#ifndef ROLE
#define ROLE MASTER
#endif

#endif