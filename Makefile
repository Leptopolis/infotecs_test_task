# Toolchain
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
SIZE = $(PREFIX)size

# Пути к библиотекам (изменить под свою систему)
STM32_CUBE_PATH = /path/to/STM32Cube_FW_F4_V1.27.1
HAL_DRIVER = $(STM32_CUBE_PATH)/Drivers/STM32F4xx_HAL_Driver
CMSIS = $(STM32_CUBE_PATH)/Drivers/CMSIS
FREERTOS = $(STM32_CUBE_PATH)/Middlewares/Third_Party/FreeRTOS/Source

# Флаги компилятора
CPU = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
DEFS = -DUSE_HAL_DRIVER -DSTM32F407xx -DROLE=MASTER   # или SLAVE
INCLUDES = -IInc -I$(HAL_DRIVER)/Inc -I$(CMSIS)/Include -I$(CMSIS)/Device/ST/STM32F4xx/Include -I$(FREERTOS)/include -I$(FREERTOS)/portable/GCC/ARM_CM4F
CFLAGS = $(CPU) -Wall -Os $(DEFS) $(INCLUDES) -ffunction-sections -fdata-sections

# Исходники
SRCS = Src/main.c Src/crc.c Src/data_buffer.c Src/spi_comm.c Src/protocol.c Src/tasks.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal_spi.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal_dma.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal_gpio.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal_rcc.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal_flash.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal_flash_ex.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal_pwr.c \
       $(HAL_DRIVER)/Src/stm32f4xx_hal_cortex.c \
       $(CMSIS)/Device/ST/STM32F4xx/Source/Templates/system_stm32f4xx.c \
       $(FREERTOS)/portable/GCC/ARM_CM4F/port.c \
       $(FREERTOS)/portable/MemMang/heap_4.c \
       $(FREERTOS)/tasks.c $(FREERTOS)/queue.c $(FREERTOS)/timers.c $(FREERTOS)/event_groups.c \
       $(FREERTOS)/list.c

OBJS = $(SRCS:.c=.o)

TARGET = firmware

all: $(TARGET).elf $(TARGET).bin

%.o: %.c
	$(CC) -c $< -o $@ $(CFLAGS)

$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(CFLAGS) -Wl,-T,STM32F407VGTx_FLASH.ld -Wl,--gc-sections -o $@
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).bin

flash:
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $(TARGET).elf verify reset exit"

.PHONY: all clean flash