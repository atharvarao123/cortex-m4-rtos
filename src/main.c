#include "uart.h"
#include "tick.h"

void print_hello();

int main(void)
{
    uart_init();
    tick_init();
    uart_puts("Hello from my RTOS!\n");

    for (;;) {
        print_hello();
        __asm volatile ("wfi");   /* sleep until an interrupt */
    }
}


void print_hello(){
    volatile uint32_t tick_count = tick_get();
    if((tick_count - 1000) % 1000 == 0){
        uart_puts("Hello from my RTOS\n");
    }
}