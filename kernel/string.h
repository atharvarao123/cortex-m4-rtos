#ifndef STRING_H



#define STRING_H

#include <stddef.h> //not part of libc

void *os_memcpy(void* dst, const void* src, size_t size);
void *os_memset(void *dst, int val, size_t size);

#endif