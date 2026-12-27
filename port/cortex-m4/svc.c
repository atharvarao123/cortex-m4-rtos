#include "svc.h"
#include "task.h"

//set PSP
//set control 
//pop R4-R11

__attribute__((naked)) void SVC_Handler(void)
{

    __asm volatile(
        "BL getsp \n"
        "MSR PSP, R0 \n" //make psp store the stack pointer
        "MRS R0, CONTROL \n"
        "ORR R0, R0, #2 \n" // store control bit to 2 to use PSP in thread mode
        "MSR CONTROL, R0 \n" 
        "ISB \n"
        "MRS R0, PSP \n"
        "LDMIA R0!, {R4-R11} \n"
        "MSR PSP, R0 \n"
        "LDR LR, =0xFFFFFFFD \n"
        "BX LR \n" 
    );



}

