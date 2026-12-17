#include "uart.h"
#include "tick.h"
#include "kprintf.h"
#include "assert.h"
#include "task.h"
#define SCB_SHPR3 (*(volatile uint32_t *)0xE000ED20)

void print_hello(void*){
    for(;;){
        kernal_printf("hello from A\n");
    }

}

void print_hellob(void*){
    for(;;){
        kernal_printf("hello from B\n");
    }
}

int main(void)
{
    uart_init();
    SCB_SHPR3 |= (0xFFu << 16); //set priority for pendsv
    tick_init();
    create(print_hello);
    create(print_hellob);
    start(); //svc handler
    //writing to null, should trigger hard fault

    for (;;) {

        __asm volatile ("wfi");   /* sleep until an interrupt */

    }
}


