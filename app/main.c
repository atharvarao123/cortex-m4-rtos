#include "uart.h"
#include "tick.h"
#include "kprintf.h"
#include "sem.h"
#include "assert.h"
#include "mutex.h"
#include "task.h"
#include "queue.h"
#define SCB_SHPR3 (*(volatile uint32_t *)0xE000ED20)

os_sem sem;
os_mutex m;

uint32_t queue[3];
os_queue q;

void task_producer(void *arg) {
    (void)arg;
    int val = 0;
    for (;;) {
        kernal_printf("[%u] P: sending %d\n", tick_get(), val);
        os_queue_send(&q, &val);
        val++;
    }
}

void task_consumer(void *arg) {
    (void)arg;
    int val = 0;
    for (;;) {
        os_queue_receive(&q, &val);
        kernal_printf("[%u] C: got %d\n", tick_get(), val);
        sleep(500);
    }
}

static void busy_wait(uint32_t ms)
{
    uint32_t start = tick_get();
    while ((int32_t)(tick_get() - start) < (int32_t)ms) {
        /* spin — do NOT sleep, we want to actually hold the CPU */
    }
}

void task_low(void *arg)
{
    (void)arg;
    for (;;) {
        os_mutex_lock(&m);
        kernal_printf("[%u] L: got lock\n", tick_get());
        busy_wait(500);
        kernal_printf("[%u] L: unlocking\n", tick_get());
        os_mutex_unlock(&m);
        sleep(2000);
    }
}

void task_med(void *arg)
{
    (void)arg;
    sleep(100);   /* let L grab the lock first */
    for (;;) {
        kernal_printf("[%u] M: hogging CPU\n", tick_get());
        busy_wait(1000);
        kernal_printf("[%u] M: done\n", tick_get());
        sleep(2000);
    }
}

void task_high(void *arg)
{
    (void)arg;
    sleep(200);   
    for (;;) {
        kernal_printf("[%u] H: trying lock\n", tick_get());
        os_mutex_lock(&m);
        kernal_printf("[%u] H: got lock!\n", tick_get());
        os_mutex_unlock(&m);
        sleep(2000);
    }
}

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

    uart_init();
    SCB_SHPR3 |= (0x80u << 24) | (0xFFu << 16); //set priority for pendsv & systick
    tick_init();

    os_queue_init(&q, 3, sizeof(int), (uint8_t *)queue);
    create(task_producer, 2);
    create(task_consumer, 5);
    

    start(); //svc handler

    for (;;) {

        __asm volatile ("wfi");   /* sleep until an interrupt */

    }


    
}


