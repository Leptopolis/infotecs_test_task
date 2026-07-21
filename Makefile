# ----------------------------------------------------------------
# Toolchain
# ----------------------------------------------------------------
PREFIX    = arm-none-eabi-
CC        = $(PREFIX)gcc
OBJCOPY   = $(PREFIX)objcopy
SIZE      = $(PREFIX)size
LD        = $(PREFIX)gcc

# ----------------------------------------------------------------
# Project directories
# ----------------------------------------------------------------
PROJECT_ROOT = .
BUILD_DIR    = build
SRC_DIR      = Src
INC_DIR      = Inc
LINKER_SCRIPT = STM32F407VGTx_FLASH.ld   # должен лежать в корне проекта

# ----------------------------------------------------------------
# STM32CubeF4 submodule paths
# ----------------------------------------------------------------
STM32_CUBE_PATH = Middlewares/STM32CubeF4

HAL_DRIVER    = $(STM32_CUBE_PATH)/Drivers/STM32F4xx_HAL_Driver
CMSIS_CORE    = $(STM32_CUBE_PATH)/Drivers/CMSIS/Include
CMSIS_DEVICE  = $(STM32_CUBE_PATH)/Drivers/CMSIS/Device/ST/STM32F4xx/Include
FREERTOS_SRC  = $(STM32_CUBE_PATH)/Middlewares/Third_Party/FreeRTOS/Source
FREERTOS_PORT = $(FREERTOS_SRC)/portable/GCC/ARM_CM4F
FREERTOS_HEAP = $(FREERTOS_SRC)/portable/MemMang

# ----------------------------------------------------------------
# Compiler flags
# ----------------------------------------------------------------
CPU_FLAGS = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
DEFS      = -DUSE_HAL_DRIVER -DSTM32F407xx -DROLE=MASTER
INCLUDES  = -I$(INC_DIR) \
            -I$(HAL_DRIVER)/Inc \
            -I$(CMSIS_CORE) \
            -I$(CMSIS_DEVICE) \
            -I$(FREERTOS_SRC)/include \
            -I$(FREERTOS_PORT)

CFLAGS    = $(CPU_FLAGS) -Wall -Os -ffunction-sections -fdata-sections $(DEFS) $(INCLUDES)
LDFLAGS   = $(CPU_FLAGS) -Wl,-T,$(LINKER_SCRIPT) -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map

# ----------------------------------------------------------------
# Source files
# ----------------------------------------------------------------
APP_SRCS = $(SRC_DIR)/main.c \
           $(SRC_DIR)/crc.c \
           $(SRC_DIR)/data_buffer.c \
           $(SRC_DIR)/spi_comm.c \
           $(SRC_DIR)/protocol.c \
           $(SRC_DIR)/tasks.c \
		   $(SRC_DIR)/startup.c 

HAL_SRCS = $(HAL_DRIVER)/Src/stm32f4xx_hal.c \
           $(HAL_DRIVER)/Src/stm32f4xx_hal_spi.c \
           $(HAL_DRIVER)/Src/stm32f4xx_hal_dma.c \
           $(HAL_DRIVER)/Src/stm32f4xx_hal_gpio.c \
           $(HAL_DRIVER)/Src/stm32f4xx_hal_rcc.c \
           $(HAL_DRIVER)/Src/stm32f4xx_hal_flash.c \
           $(HAL_DRIVER)/Src/stm32f4xx_hal_flash_ex.c \
           $(HAL_DRIVER)/Src/stm32f4xx_hal_pwr.c \
           $(HAL_DRIVER)/Src/stm32f4xx_hal_cortex.c

CMSIS_SRCS = $(STM32_CUBE_PATH)/Drivers/CMSIS/Device/ST/STM32F4xx/Source/Templates/system_stm32f4xx.c

FREERTOS_SRCS = $(FREERTOS_SRC)/tasks.c \
                $(FREERTOS_SRC)/queue.c \
                $(FREERTOS_SRC)/timers.c \
                $(FREERTOS_SRC)/event_groups.c \
                $(FREERTOS_SRC)/list.c \
                $(FREERTOS_PORT)/port.c \
                $(FREERTOS_HEAP)/heap_4.c

SRCS = $(APP_SRCS) $(HAL_SRCS) $(CMSIS_SRCS) $(FREERTOS_SRCS)

OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

# ----------------------------------------------------------------
# Targets
# ----------------------------------------------------------------
TARGET = firmware

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).bin

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(CFLAGS)

$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD_DIR)

flash: $(BUILD_DIR)/$(TARGET).elf
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $< verify reset exit"

.PHONY: all clean flash