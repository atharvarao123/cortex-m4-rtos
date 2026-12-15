#include "uart.h"
#include "tick.h"
#include "kprintf.h"
#include "assert.h"

void print_hello();

int main(void)
{
    uart_init();

    __asm volatile ("udf #0");
    //writing to null, should trigger hard fault

    for (;;) {

        __asm volatile ("wfi");   /* sleep until an interrupt */

    }
}


