#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* Здесь определяются основные параметры FreeRTOS */
#define configUSE_PREEMPTION                    1
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configCPU_CLOCK_HZ                      (168000000UL)
#define configTICK_RATE_HZ                      (1000)
#define configMAX_PRIORITIES                    (5)
#define configMINIMAL_STACK_SIZE                ((unsigned short)128)
#define configTOTAL_HEAP_SIZE                   ((size_t)(4096))
#define configMAX_TASK_NAME_LEN                 (16)
#define configUSE_16_BIT_TICKS                  0
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             0
#define configUSE_COUNTING_SEMAPHORES           0
#define configQUEUE_REGISTRY_SIZE               0

/* Приоритеты прерываний для FreeRTOS (для Cortex-M4) */
#define configKERNEL_INTERRUPT_PRIORITY         0x0F    /* низкий приоритет */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY    0x0F    /* такой же, как ядро */

/* Включение необходимых функций */
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_xTaskGetCurrentTaskHandle       0
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_uxTaskPriorityGet               0

/* Используем стандартный порт */
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0

#endif /* FREERTOS_CONFIG_H */