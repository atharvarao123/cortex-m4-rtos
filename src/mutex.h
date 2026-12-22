#ifndef MUTEX_H

#define MUTEX_H
#include "task.h"
#include <stddef.h>

typedef struct{
    TCB* owner;
    uint32_t wait_bitmap;
}os_mutex;

void os_mutex_lock(os_mutex* m);
void os_mutex_init(os_mutex* m);
void os_mutex_unlock(os_mutex* m);
void inherit(os_mutex *m, uint8_t priority);

#endif