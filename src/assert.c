#include "assert.h"
#include "kprintf.h"

//print out file, line, expression and halt execution

void assert_failed(const char* file, int line, const char* expression){

    kernal_printf(" %s  %d  %s",file, line, expression);
    __asm volatile ("cpsid i"); //disable all interrupts
    
    //HALT
    for(;;){
    
    }

}
