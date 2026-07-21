#include "tasks.h"
#include "config.h"
#include "protocol.h"
#include "FreeRTOS.h"
#include "task.h"

void vMasterTask(void *pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(MASTER_PERIOD_MS));
#if (ROLE == MASTER)
        protocol_master_exchange();
#endif
    }
}

void vSlaveTask(void *pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(SLAVE_PERIOD_MS));
#if (ROLE == SLAVE)
        protocol_slave_update();
#endif
    }
}