CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CFLAGS  = -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -O0 -g3 \
          -Wall -Wextra -ffreestanding -fno-builtin
LDFLAGS = -T linker.ld -nostdlib -nostartfiles -Wl,-Map=build/kernel.map -Wl,--gc-sections

SRCS = $(wildcard src/*.c)
OBJS = $(SRCS:src/%.c=build/%.o)

all: build/kernel.elf
	$(SIZE) $<

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build/kernel.elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -lgcc -o $@

build:
	mkdir -p build

run: all
	qemu-system-arm -M netduinoplus2 -kernel build/kernel.elf -nographic

debug: all
	qemu-system-arm -M netduinoplus2 -kernel build/kernel.elf -nographic -S -gdb tcp::1234

clean:
	rm -rf build

.PHONY: all run debug clean
