CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

BOARD   ?= qemu-netduinoplus2
BSP_DIR = bsp/$(BOARD)

INCLUDES = -Ikernel -Iport/cortex-m4 -I$(BSP_DIR)

CFLAGS  = -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -O0 -g3 \
          -Wall -Wextra -Werror -ffreestanding -fno-builtin $(INCLUDES)
LDFLAGS = -T $(BSP_DIR)/linker.ld -nostdlib -nostartfiles -Wl,-Map=build/kernel.map -Wl,--gc-sections

SRCS = $(wildcard kernel/*.c) \
       $(wildcard port/cortex-m4/*.c) \
       $(wildcard $(BSP_DIR)/*.c) \
       $(wildcard app/*.c)
OBJS = $(patsubst %.c,build/%.o,$(SRCS))

all: build/kernel.elf
	$(SIZE) $<

build/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/kernel.elf: $(OBJS) $(BSP_DIR)/linker.ld
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -lgcc -o $@

run: all
	qemu-system-arm -M netduinoplus2 -kernel build/kernel.elf -nographic

debug: all
	qemu-system-arm -M netduinoplus2 -kernel build/kernel.elf -nographic -S -gdb tcp::1234

clean:
	rm -rf build

.PHONY: all run debug clean
