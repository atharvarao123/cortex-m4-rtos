#include "uart.h"

int main(void)
{
    uart_init();
    uart_puts("Hello from my RTOS!\n");

    for (;;) {
        __asm volatile ("wfi");   /* sleep until an interrupt */
    }
}
