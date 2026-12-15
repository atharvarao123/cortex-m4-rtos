#include "uart.h"
#include "tick.h"
#include "kprintf.h"
#include "assert.h"

void print_hello();

int main(void)
{
    uart_init();
    tick_init();
    
    OS_ASSERT(1==2);

    for (;;) {
        
        __asm volatile ("wfi");   /* sleep until an interrupt */
    }
}


