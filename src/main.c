#include "uart.h"
#include "tick.h"
#include "kprintf.h"
#include "assert.h"
#include "task.h"
#define SCB_SHPR3 (*(volatile uint32_t *)0xE000ED20)

void print_hello(void* pvParameters){
    for(;;){
        yield();
    }

}

int main(void)
{
    uart_init();
    SCB_SHPR3 |= (0xFFu << 16); //set priority for pendsv
    create(print_hello);
    start(); //svc handler
    //writing to null, should trigger hard fault

    for (;;) {

        __asm volatile ("wfi");   /* sleep until an interrupt */

    }
}


