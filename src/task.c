#include "task.h"
#include "assert.h"
#include "tick.h"
#include "kprintf.h"
#include "port.h"
#define SCB_ICSR (*(volatile uint32_t *)0xE000ED04)


//psp is at the top of the current tasks i.e stack pointer

static TCB tasks[MAX_TASKS];
static TCB *current_tcb = 0; // this is the current task which is currently set to NULL
static uint32_t num_tasks = 0;
static TCB *tasks_by_priority[32];
static TCB *tasks_by_base_priority[32];
static uint32_t task_bitmap = 0;





//stack pointer should point at R4  
//hardware frame handled by silicon for interrupts
//software frame must be backed up software when context switches 


void create(void(*fpointer)(void*),uint8_t priority){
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

    //set the task to be ready
    tasks[num_tasks].state = STATE_READY;
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].base_priority = priority;
    task_bitmap |= 1U<<priority;

    tasks_by_priority[priority] = &tasks[num_tasks];
    tasks_by_base_priority[priority] = &tasks[num_tasks];

    num_tasks++;

}


//set bit 28 in ICSR

void yield(){
    SCB_ICSR =  (1U<<28); //atomic write 
}

void pick_next(){

    //O(1) bitmap implementation to pick the next task based on priority
    OS_ASSERT(task_bitmap != 0);
    uint32_t highestPriority = 31 - __builtin_clz(task_bitmap);

    if(tasks_by_priority[highestPriority]->state == STATE_READY){
            current_tcb = tasks_by_priority[highestPriority];
    }
    else{
        //this should not happen
        OS_ASSERT(tasks_by_priority[highestPriority]->state == STATE_READY);
    }

}


void sleep(uint32_t tickcount){

    uint32_t saved = os_enter_critical();
    current_tcb->wake_tick = tick_get() + tickcount;
    current_tcb->state = STATE_SLEEPING;
    task_bitmap &= ~(1U<<current_tcb->priority); //set to 0 
    os_exit_critical(saved);

    yield(); //go to some other task
}

//O(n) task search to check for tick count 
void checkTaskTickCount(uint32_t tick){
    for(uint32_t i = 0; i<num_tasks;i++){
        if(tasks[i].state == STATE_READY || tasks[i].state == STATE_BLOCKED){
            continue;
        }
        //check if ready to switch to READY state
        //the conditional is to fix sleep(0) and overflow case
        if((int32_t)(tick - tasks[i].wake_tick) >= 0){
            tasks[i].state = STATE_READY;
            tasks_by_priority[tasks[i].priority] = &tasks[i]; //update with new priority, if there is one
            task_bitmap |= 1U<<tasks[i].priority;
        }
    }
}



void start(){
    // there always needs to be a task present when all other tasks are sleeping
    // so that the bitmap is never zero
    create(idle_task,0);
    pick_next();
    __asm volatile("svc #0");

    //should not get to here
    for(;;){

    }

}

uint32_t* getsp(){
    return current_tcb->stackPointer;
}


TCB* getcurrent(){
    return current_tcb;
}

TCB** gettaskbypriority(){
    return tasks_by_priority;
}

TCB** gettaskbybase(){
    return tasks_by_base_priority;
}

void setsp(uint32_t *sp)
{
    current_tcb->stackPointer = sp;
}

uint32_t* gettaskbitmap(){
    return &task_bitmap;
}

void idle_task(void *){
    for(;;){
        __asm volatile ("wfi");   /* sleep until an interrupt */
    }
}