#include "uart.h"
#include "tick.h"
#include "kprintf.h"
#include "sem.h"
#include "assert.h"
#include "task.h"
#define SCB_SHPR3 (*(volatile uint32_t *)0xE000ED20)

os_sem sem;
void print_hello(void*){
    for(;;){
        os_sem_wait(&sem);
        kernal_printf("hello from A\n");
    }

}

void print_hellob(void*){
    for(;;){
        sleep(30);
        kernal_printf("hello from B\n");
        os_sem_post(&sem);
    }
}

int main(void)
{
    sem = os_sem_init(0);

    uart_init();
    SCB_SHPR3 |= (0x80u << 24) | (0xFFu << 16); //set priority for pendsv & systick
    tick_init();
    create(print_hello,10);
    create(print_hellob,2);
    start(); //svc handler

    for (;;) {

        __asm volatile ("wfi");   /* sleep until an interrupt */

    }


    
}


