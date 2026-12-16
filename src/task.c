#include "task.h"



//psp is at the top of the current tasks i.e stack pointer

static TCB tasks[MAX_TASKS];
static TCB *current_tcb = 0; // this is the current task which is currently set to NULL
static uint32_t num_tasks = 0;





//stack pointer should point at R4  
//hardware frame handled by silicon for interrupts
//software frame must be backed up software when context switches 


void create(void(*fpointer)(void*)){
    tasks[num_tasks].entry = fpointer;
    tasks[num_tasks].stackPointer = &(tasks[num_tasks].stackMemory[ENTRIES]); // go to the boundary of the array created
    tasks[num_tasks].stackPointer = (uint32_t*)((uint32_t)(tasks[num_tasks].stackPointer) & (~7U));

    tasks[num_tasks].stackPointer--;
    *(tasks[num_tasks].stackPointer) = 0x01000000;

    tasks[num_tasks].stackPointer--; 
    *(tasks[num_tasks].stackPointer) =  (uint32_t)tasks[num_tasks].entry  | 1;                     //program counter aka the start of the function 


    for(int i = 0; i<14; i++){
        tasks[num_tasks].stackPointer--; 
        *(tasks[num_tasks].stackPointer) = 0; //set the rest of the registers to 0

    }
    num_tasks++;
}


void start(){

    current_tcb = &tasks[0];
    __asm volatile("svc #0");

    //should not get to here
    for(;;){

    }

}

uint32_t* getsp(){
    return tasks[0].stackPointer;
}