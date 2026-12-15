#include "fault.h"

//cpu exceptions
//dump registers to help with diagnosis


//when stm32 runs an exception the hardware dumps 8 registers onto the main or process stack
//loads a value into EXEC_RETURN register
// need to inspect that register in assembly to figure out where in stack it is 


__attribute__((naked)) void HardFault_Handler(void) {
    __asm volatile (
        "TST LR, #4          \n"  // Test bit 2 of EXC_RETURN in LR
        "ITE EQ              \n"  // If-Then-Else 
        "MRSEQ R0, MSP       \n"  // If bit 2 == 0, load MSP into R0
        "MRSNE R0, PSP       \n"  // If bit 2 == 1, load PSP into R0
        "B HandleError \n" // Jump to C handler, and R0 contains stack pointeri.e in the function
    );
}



//According to ARMv7-M Architecture Reference Manual
//SP + 0x18 is PC
void HandleError(unsigned* s_pointer){

    kernal_printf("PC: 0x%x ",*(s_pointer+6));
    kernal_printf("Return Address: 0x%x ",*(s_pointer+5));
    
    __asm volatile ("cpsid i"); //disable all interrupts
    for(;;){

    }
}   