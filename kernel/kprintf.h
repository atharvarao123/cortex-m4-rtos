

#ifndef KPRINTF_H

#define KPRINTF_H

#include <stdarg.h>

void kernal_printf(const char* value, ...);
void print_integer(unsigned number, unsigned base);
void kernal_vprintf(const char* value, va_list arguments);

#endif