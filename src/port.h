#ifndef PORT_H

#define PORT_H

#include "stdint.h"

//Mask interrupts with priority >= 0x80 (SysTick=0x80, PendSV=0xFF).
//Urgent ISR's will still runs
#define OS_MAX_SYSCALL_PRIO 0x80u

uint32_t os_enter_critical(void);
void os_exit_critical(uint32_t saved);

#endif
