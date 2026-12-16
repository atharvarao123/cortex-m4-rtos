#include "uart.h"
#include "tick.h"
#include "kprintf.h"
#include "assert.h"
#include "task.h"

void print_hello(void* pvParameters){

    for(;;){

    }

}

int main(void)
{
    uart_init();

    create(print_hello);
    start(); //svc handler
    //writing to null, should trigger hard fault

    for (;;) {

        __asm volatile ("wfi");   /* sleep until an interrupt */

    }
}


