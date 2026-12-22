#ifndef SEM_H

#define SEM_H
#include "stdint.h"

typedef struct{
    uint32_t count; //greater than 0
    uint32_t wait_bitmap; //holds priority of tasks waiting, O(1) with CLZ
}os_sem;

os_sem os_sem_init(uint32_t count);
void os_sem_wait(os_sem *sem);
void os_sem_post(os_sem *sem);


#endif 

