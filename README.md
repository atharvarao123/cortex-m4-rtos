# Cortex-M4 RTOS

Bare-metal, preemptive RTOS written from scratch in C (and some assembly) for ARM Cortex-M4. 

## Features

- **Preemptive priority scheduler:** 32 priority levels with O(1) task selection using a 32-bit ready bitmap
- **1 kHz system tick:** `SysTick` drives tick counting, sleeping task wakeups, and preemption.
- **Nested critical sections:** `BASEPRI`-based masking that saves and restores the previous mask, leaving high-priority interrupts unmasked.
- **Counting semaphores:** O(1) wakeup of the highest-priority blocked task with a wait bitmap.
- **Mutexes with priority inheritance:** Non-recursive ownership with dynamic priority boosting and restoration to prevent priority inversion.
- **Message queues:** Circular ring buffer, blocking send/receive with separate wait bitmaps, and non-blocking ISR-safe variants 

## Context Switch Overview

1. `create()` initializes each task's 1 KB stack with a fake 16-word frame (`xPSR`, `PC | 1`, `LR`, `R12`, `R0-R3`, `R4-R11`) and aligns the stack pointer to 8 bytes.
2. `start()` triggers `svc #0`. `SVC_Handler` loads the first task's PSP, switches Thread mode to PSP via `CONTROL`, pops `R4-R11`, and returns with `0xFFFFFFFD` so hardware unstacks the rest.
3. On `yield()` or a `SysTick` interrupt, `PendSV` is pended. `PendSV_Handler` saves `R4-R11` onto the current task's PSP, stores the updated PSP in the TCB, calls `pick_next()`, loads the next task's PSP, pops its `R4-R11`, and returns via `0xFFFFFFFD`.

## Verification

### Priority Inheritance

Three tasks contend for a mutex: `L` (priority 2) holds the lock for 500 ms, `M` (priority 5) spins for 1000 ms, and `H` (priority 10) tries to lock at tick 200.

With priority inheritance enabled, `L` is temporarily boosted to priority 10 when `H` blocks, preventing `M` from starving `L`:

```text
[0] L: got lock
[100] M: hogging CPU
[200] H: trying lock
[500] L: unlocking
[500] H: got lock!
[1100] M: done
```

![Priority inversion demo](images/priority_inversion.png)

### HardFault Stack Dump

Triggering a fault dumps the stacked `PC` and `LR` over UART, which maps directly back to the faulting source line with `arm-none-eabi-addr2line`:

![HardFault UART output](images/hardfault.png)
![addr2line mapping](images/hardfault_pc_address.png)

## Run It
 
### Requirements

- `arm-none-eabi-gcc` (ARM GNU Toolchain)
- `qemu-system-arm`
- `arm-none-eabi-gdb` (optional, for debugging)

### Commands

```bash
# Build (compiled with -Wall -Wextra -Werror)
make

# Run in QEMU (Ctrl-A then X to exit)
make run

# Debug with GDB
make debug
# In another terminal:
arm-none-eabi-gdb build/kernel.elf -ex "target remote :1234"

# Clean build artifacts
make clean
```

## Planned Work

- STM32F446RE Nucleo BSP (`bsp/nucleo-f446re/` with USART2 and 16 MHz HSI clock)
- Real hardware context-switch and interrupt latency measurements via DWT cycle counter
