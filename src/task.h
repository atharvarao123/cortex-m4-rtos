#ifndef TASK_H

#define TASK_H
#define ENTRIES 256
#define MAX_TASKS 2
#include "stdint.h"




typedef struct{
    uint32_t *stackPointer;
    uint32_t stackMemory[ENTRIES]; //1 KB per task
    void (*entry)(void* pvParameters);
}TCB;


void create(void(*fpointer)(void*));

void start();
void yield();
uint32_t *getsp(void);
void setsp(uint32_t *sp);
TCB *getcurrent(void);
void pick_next();

#endif