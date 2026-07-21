#include <stdint.h>

/* Прототипы внешних функций */
extern int main(void);

/* Прототип Reset_Handler (объявлен до использования в векторе) */
void Reset_Handler(void);

/* Слабые обработчики прерываний (будут переопределены при необходимости) */
void Default_Handler(void) __attribute__((weak));
void Default_Handler(void) { while(1); }

void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));   // для FreeRTOS
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler"))); // для FreeRTOS

/* Векторная таблица (адрес 0x08000000) */
__attribute__((section(".isr_vector"), used))
void (*const g_pfnVectors[])(void) = {
    (void (*)(void))((uint32_t)0x20020000),   // начальное значение SP (верхушка RAM 128K)
    Reset_Handler,                            // Reset
    Default_Handler,                          // NMI
    Default_Handler,                          // HardFault
    Default_Handler,                          // MemManage
    Default_Handler,                          // BusFault
    Default_Handler,                          // UsageFault
    Default_Handler,                          // 7
    Default_Handler,                          // 8
    Default_Handler,                          // 9
    Default_Handler,                          // 10
    SVC_Handler,                              // SVCall (переопределяется FreeRTOS)
    Default_Handler,                          // DebugMon
    Default_Handler,                          // 13
    PendSV_Handler,                           // PendSV (переопределяется FreeRTOS)
    SysTick_Handler,                          // SysTick (переопределяется FreeRTOS)
    // Остальные векторы не определены, будут использовать Default_Handler
};

/* Обработчик сброса */
void Reset_Handler(void) {
    /* (Опционально) копирование данных из Flash в RAM – для простоты пропускаем */
    main();
    while(1);
}