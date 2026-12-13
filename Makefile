# Toolchain Tanımları
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

# Hedef ve Dizinler
TARGET  = build/freertos_qemu
BUILD_DIR = build

# Kaynak Dosyalar
SRCS = \
    src/main.c \
    src/startup.c \
    FreeRTOS/tasks.c \
    FreeRTOS/list.c \
    FreeRTOS/queue.c \
    FreeRTOS/portable/GCC/ARM_CM4F/port.c \
    FreeRTOS/portable/MemMang/heap_4.c \
    learn-rtos/src/multitasking_test.c \
    learn-rtos/src/mps2-an386.c \
    learn-rtos/src/queue_test.c \
    learn-rtos/src/semaphore_test.c

# Dahil Edilecek Dizinler (Include Paths)
INCLUDES = \
    -I. \
    -IFreeRTOS/include \
    -IFreeRTOS/portable/GCC/ARM_CM4F \
    -Ilearn-rtos/inc

# Derleyici Bayrakları (Cortex-M4)
# CFLAGS  = -mcpu=cortex-m4 -mthumb -mfloat-abi=soft
CFLAGS  = -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16
CFLAGS += -Wall -Wextra -O0 -g3
CFLAGS += $(INCLUDES)

# Bağlayıcı (Linker) Bayrakları
LDFLAGS = -T linker.ld -nostartfiles --specs=nano.specs -Wl,-Map=$(TARGET).map

# Nesne (Object) Dosyaları
OBJS = $(addprefix $(BUILD_DIR)/, $(SRCS:.c=.o))

# Varsayılan Hedef
all: $(TARGET).elf

$(TARGET).elf: $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

# QEMU Simülasyonunu Çalıştırma
run: $(TARGET).elf
# 	qemu-system-arm -M mps2-an386 -cpu cortex-m4 -nographic -kernel $(TARGET).elf
# 	qemu-system-arm -M mps2-an386 -cpu cortex-m4 -nographic -serial stdio -kernel build/freertos_qemu.elf
	qemu-system-arm -M mps2-an386 -cpu cortex-m4 -nographic -serial mon:stdio -kernel build/freertos_qemu.elf
# 	qemu-system-arm -M mps2-an386 -cpu cortex-m4 -nographic -serial tcp:127.0.0.1:1234,server,nowait -kernel build/freertos_qemu.elf

.PHONY: all clean run