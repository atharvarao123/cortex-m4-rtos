#include "uart.h"
#include "tick.h"
#include "kprintf.h"
void print_hello();

int main(void)
{
    uart_init();
    tick_init();
    
    kernal_printf("%s","hello from RTOS");

    for (;;) {
        
        __asm volatile ("wfi");   /* sleep until an interrupt */
    }
}


