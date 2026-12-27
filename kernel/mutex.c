#include "mutex.h"
#include "port.h"
#include "assert.h"

void os_mutex_init(os_mutex *m){
    m->owner = NULL;
    m->wait_bitmap = 0;
}

void os_mutex_lock(os_mutex* m){
    uint32_t saved = os_enter_critical();
    TCB* current_tcb = getcurrent();
    if(m->owner == NULL){
        m->owner = current_tcb;
        os_exit_critical(saved);
        return;
    }
    
    //make the task wait otherwise
    else{
        OS_ASSERT(m->owner != current_tcb); //the same task shouldn't call lock again
        uint32_t* task_bitmap = gettaskbitmap();
        m->wait_bitmap |= 1U<<current_tcb->base_priority; //use base priority
        current_tcb->state = STATE_BLOCKED;

        //set task bitmap to 0 for that task
        *task_bitmap &= ~(1U << current_tcb->priority); //use effective priority
        inherit(m,current_tcb->priority);
        os_exit_critical(saved);
        yield(); 
        return;
    }


}


//temporarily boost mutex owner priority to prevent priority inversion
void inherit(os_mutex *m, uint8_t priority){

    //if owner priority >= theres nothing to do
    if(m->owner->priority >= priority)
        return;

    uint32_t* task_bitmap = gettaskbitmap();
    TCB** tasks_by_priority = gettaskbypriority();
    //need to ensure the mutex owner is in READY and not blocked, since it can't run otherwise
    if(m->owner->state == STATE_READY){

        //boost the priority of the owner & fix the task_bitmap

        *task_bitmap &= ~(1U << m->owner->priority); //clear old priority

        m->owner->priority = priority;
        tasks_by_priority[priority] = m->owner;
        *task_bitmap |= (1U << m->owner->priority); //use effective priority
    
    //task is blocked OR sleeping
    }else{
        m->owner->priority = priority;
    }


}



void os_mutex_unlock(os_mutex* m){

    uint32_t saved = os_enter_critical();
    TCB* current_tcb = getcurrent();
    TCB** tasks_by_priority = gettaskbypriority();
    uint32_t* task_bitmap = gettaskbitmap();

    OS_ASSERT(m->owner == current_tcb); // the programmer messed up

    //reset the priority to old one
    *task_bitmap &= ~(1U<<m->owner->priority); //clear old priority

    m->owner->priority = m->owner->base_priority;
    tasks_by_priority[m->owner->priority] = m->owner;
    *task_bitmap |= 1U<<m->owner->priority;


    if(m->wait_bitmap !=0 ){
        
        uint32_t highestPriority = 31 - __builtin_clz(m->wait_bitmap);

        TCB** tasks_by_base_priority = gettaskbybase();
        TCB* waiter = tasks_by_base_priority[highestPriority];
        //set state, set task bitmap, and clear bit in wait_bitmap
        waiter->state = STATE_READY;
        tasks_by_priority[waiter->priority] = waiter;

        *task_bitmap |= 1U << highestPriority;
        m->wait_bitmap &= ~(1U << highestPriority);
        m->owner = tasks_by_priority[waiter->priority];

        os_exit_critical(saved);
        yield();
        return;
    }

    m->owner = NULL; // anybody can take the mutex now
    os_exit_critical(saved);
    return;

}