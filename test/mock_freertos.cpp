#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

// Заглушки для функций FreeRTOS, используемых в коде

BaseType_t xSemaphoreTake(SemaphoreHandle_t xSemaphore, TickType_t xTicksToWait) {
    // В тестах мы не ждём реально, просто проверяем, что вызов произошёл
    // Можно эмулировать тайм-аут или успех
    return pdTRUE; // всегда успех
}

BaseType_t xSemaphoreGive(SemaphoreHandle_t xSemaphore) {
    return pdTRUE;
}

BaseType_t xSemaphoreGiveFromISR(SemaphoreHandle_t xSemaphore, BaseType_t *pxHigherPriorityTaskWoken) {
    return pdTRUE;
}

SemaphoreHandle_t xSemaphoreCreateBinary(void) {
    return (SemaphoreHandle_t)1; // не NULL
}

TickType_t xTaskGetTickCount(void) {
    return 0;
}

void vTaskDelayUntil(TickType_t *pxPreviousWakeTime, TickType_t xTimeIncrement) {
    // В тестах не задерживаемся
}

void vTaskDelay(TickType_t xTicksToDelay) {
    // Игнорируем
}