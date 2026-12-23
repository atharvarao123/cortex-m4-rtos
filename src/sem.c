#include "sem.h"
#include "task.h"
#include "port.h"



os_sem os_sem_init(uint32_t count){
    os_sem sem;
    sem.count = count;
    sem.wait_bitmap = 0;
    return sem;
}

void os_sem_wait(os_sem *sem){
    uint32_t saved = os_enter_critical();
    if(sem->count > 0){
        sem->count--;
        os_exit_critical(saved);
        return;
    }
    //no tokens available, set the task to wait
    else{
        //set wait bitmap first based on task's priority
        TCB* current_tcb;
        uint32_t* task_bitmap = gettaskbitmap();
        current_tcb = getcurrent();
        sem->wait_bitmap |= 1U<<current_tcb->base_priority;
        current_tcb->state = STATE_BLOCKED;

        //set task bitmap to 0 for that task
        *task_bitmap &= ~(1U << current_tcb->priority);
        os_exit_critical(saved);
        yield();
    }

}

void os_sem_post(os_sem *sem){
    uint32_t saved = os_enter_critical();
    //preempt task that is waiting/ if any
    if(sem->wait_bitmap !=0 ){
        
        uint32_t highestPriority = 31 - __builtin_clz(sem->wait_bitmap);
        uint32_t* task_bitmap = gettaskbitmap();

        //set state, set task bitmap, and clear bit in wait_bitmap
        TCB** tasks_by_base_priority = gettaskbybase();
        TCB** tasks_by_priority = gettaskbypriority();
        TCB* waiter = tasks_by_base_priority[highestPriority];
        
        waiter->state = STATE_READY;

        tasks_by_priority[waiter->priority] = waiter;
        *task_bitmap |= 1U << waiter->priority;
        sem->wait_bitmap &= ~(1U << highestPriority);
        
        os_exit_critical(saved);
        yield();
        return;
    }
    sem->count++;
    os_exit_critical(saved);
    return;
}

