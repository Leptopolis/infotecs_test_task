#ifndef STM32F4xx_HAL_CONF_H
#define STM32F4xx_HAL_CONF_H

/* Включение модулей HAL */
#define HAL_MODULE_ENABLED
#define HAL_SPI_MODULE_ENABLED
#define HAL_DMA_MODULE_ENABLED
#define HAL_GPIO_MODULE_ENABLED
#define HAL_RCC_MODULE_ENABLED
#define HAL_FLASH_MODULE_ENABLED
#define HAL_PWR_MODULE_ENABLED
#define HAL_CORTEX_MODULE_ENABLED

/* Частоты */
#define HSE_VALUE          8000000U
#define HSI_VALUE          16000000U

/* Таймауты для запуска HSE и LSE */
#define HSE_STARTUP_TIMEOUT ((uint32_t)100)   /* 100 мс */
#define LSE_STARTUP_TIMEOUT ((uint32_t)5000)  /* 5 с */

/* Приоритет системного тика (HAL_Delay) */
#define TICK_INT_PRIORITY  0x0F

/* RTOS – используем FreeRTOS отдельно, HAL не управляет */
#define USE_RTOS           0

/* Определение assert_param (отключаем проверки) */
#define assert_param(expr) ((void)0U)

/* Правильный порядок включения заголовков HAL */
#include "stm32f4xx_hal_rcc.h"
#include "stm32f4xx_hal_gpio.h"
#include "stm32f4xx_hal_dma.h"
#include "stm32f4xx_hal_spi.h"
#include "stm32f4xx_hal_flash.h"
#include "stm32f4xx_hal_pwr.h"
#include "stm32f4xx_hal_cortex.h"

#endif /* STM32F4xx_HAL_CONF_H */