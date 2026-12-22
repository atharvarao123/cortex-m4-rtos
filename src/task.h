#ifndef TASK_H

#define TASK_H
#define ENTRIES 256
#define MAX_TASKS 3
#include "stdint.h"

typedef enum{
    STATE_SLEEPING,
    STATE_READY,
    STATE_BLOCKED
}TASK_STATE;


typedef struct{
    uint32_t *stackPointer;
    uint32_t stackMemory[ENTRIES]; //1 KB per task
    void (*entry)(void* pvParameters);
    uint8_t priority; //0-31 31 will be highest priority
    TASK_STATE state; 
    uint32_t wake_tick;
}TCB;

void checkTaskTickCount(uint32_t tick);
void sleep(uint32_t tick_count);
void create(void(*fpointer)(void*),uint8_t priority);
void idle_task(void *);
void start();
void yield();
uint32_t* gettaskbitmap();
TCB** gettaskbypriority();
uint32_t *getsp(void);
void setsp(uint32_t *sp);
TCB *getcurrent(void);
void pick_next();

#endif