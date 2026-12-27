

#ifndef TICK_H
#define TICK_H

#include <stdint.h>
#define TICK_HZ 1000


void tick_init(void);
uint32_t tick_get(void);

#endif