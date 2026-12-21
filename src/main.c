#include "uart.h"
#include "tick.h"
#include "kprintf.h"
#include "assert.h"
#include "task.h"
#define SCB_SHPR3 (*(volatile uint32_t *)0xE000ED20)

void print_hello(void*){
    for(;;){
        kernal_printf("hello from A\n");
        sleep(3000);
    }

}

void print_hellob(void*){
    for(;;){
        kernal_printf("hello from B\n");
        sleep(300);
    }
}

int main(void)
{
    uart_init();
    SCB_SHPR3 |= (0x80u << 24) | (0xFFu << 16); //set priority for pendsv & systick
    tick_init();
    create(print_hello,31);
    create(print_hellob,2);
    start(); //svc handler

    for (;;) {

        __asm volatile ("wfi");   /* sleep until an interrupt */

    }


    
}


