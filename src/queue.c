#include "queue.h"
#include "string.h"
#include "port.h"
#include "assert.h"
#include "task.h"
void os_queue_init(os_queue* q, uint32_t capacity , uint32_t size, uint8_t* buffer){

    q->capacity = capacity;
    q->size_item = size;
    q->buffer = buffer; //point to the array
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    q->full_wait_bitmap = 0;
    q->empty_receive_bitmap = 0;
}


int os_queue_send(os_queue* q, const void* data){
    for(;;){
    uint32_t saved = os_enter_critical();

    OS_ASSERT(q->capacity > 0); // capacity should not be 0
    
    //if full, set task to blocked
    if(q->count == q->capacity){

        //set this task to be blocked
         //set wait bitmap first based on task's priority
         TCB* current_tcb;
         uint32_t* task_bitmap = gettaskbitmap();
         current_tcb = getcurrent();
         q->full_wait_bitmap |= 1U<<current_tcb->base_priority;

         current_tcb->state = STATE_BLOCKED;

         //set task bitmap to 0 for that task
         *task_bitmap &= ~(1U << current_tcb->priority);
         os_exit_critical(saved);
         yield();

         continue; //check again
    }
    
    //store value at head and move head forward 
    os_memcpy(q->buffer + q->head*q->size_item,data, q->size_item); //multiply by size of item to get the correct address sent (int,char etc)
    q->head = (q->head + 1) % q->capacity; //overflow check
    q->count++;

    //check if any receive task is blocked, and unblock it if it is
    if(q->empty_receive_bitmap != 0){
        uint32_t highestPriority = 31 - __builtin_clz(q->empty_receive_bitmap);
        uint32_t* task_bitmap = gettaskbitmap();

        //set state, set task bitmap, and clear bit in wait_bitmap
        TCB** tasks_by_base_priority = gettaskbybase();
        TCB** tasks_by_priority = gettaskbypriority();
        TCB* waiter = tasks_by_base_priority[highestPriority];
        
        waiter->state = STATE_READY;

        tasks_by_priority[waiter->priority] = waiter;
        *task_bitmap |= 1U << waiter->priority;
        q->empty_receive_bitmap &= ~(1U << highestPriority);
        os_exit_critical(saved);
        yield();
        return 1;
    }
    os_exit_critical(saved);
    return 1;
    }
}

int os_queue_receive(os_queue *q, void* dst){
    for(;;){

    uint32_t saved = os_enter_critical();
    OS_ASSERT(q->capacity > 0); // capacity should not be 0

    if(q->count == 0){
        //set this task to be blocked
         //set wait bitmap first based on task's priority
         TCB* current_tcb;
         uint32_t* task_bitmap = gettaskbitmap();
         current_tcb = getcurrent();
         q->empty_receive_bitmap |= 1U<<current_tcb->base_priority;

         current_tcb->state = STATE_BLOCKED;

         //set task bitmap to 0 for that task
         *task_bitmap &= ~(1U << current_tcb->priority);
         os_exit_critical(saved);
         yield();
         continue; //check again
    }
        
    
    os_memcpy(dst,q->buffer+ q->tail*q->size_item,q->size_item);

    q->tail = (q->tail + 1) % q->capacity; //overflow check
    q->count--;

    //check if any send task is blocked and set it to running
    if(q->full_wait_bitmap != 0){

        uint32_t highestPriority = 31 - __builtin_clz(q->full_wait_bitmap);
        uint32_t* task_bitmap = gettaskbitmap();

        //set state, set task bitmap, and clear bit in wait_bitmap
        TCB** tasks_by_base_priority = gettaskbybase();
        TCB** tasks_by_priority = gettaskbypriority();
        TCB* waiter = tasks_by_base_priority[highestPriority];
        
        waiter->state = STATE_READY;

        tasks_by_priority[waiter->priority] = waiter;
        *task_bitmap |= 1U << waiter->priority;
        q->full_wait_bitmap &= ~(1U << highestPriority);
        os_exit_critical(saved);
        yield();
        return 1;
    }

    os_exit_critical(saved);
    return 1;
    }
}   


int os_queue_send_isr(os_queue* q, const void* data){
    
    uint32_t saved = os_enter_critical();

    OS_ASSERT(q->capacity > 0); // capacity should not be 0
    
    //if full, set task to blocked
    if(q->count == q->capacity){

        os_exit_critical(saved);
        return 0;

    }
    
    //store value at head and move head forward 
    os_memcpy(q->buffer + q->head*q->size_item,data, q->size_item); //multiply by size of item to get the correct address sent (int,char etc)
    q->head = (q->head + 1) % q->capacity; //overflow check
    q->count++;

    //check if any receive task is blocked, and unblock it if it is
    if(q->empty_receive_bitmap != 0){
        uint32_t highestPriority = 31 - __builtin_clz(q->empty_receive_bitmap);
        uint32_t* task_bitmap = gettaskbitmap();

        //set state, set task bitmap, and clear bit in wait_bitmap
        TCB** tasks_by_base_priority = gettaskbybase();
        TCB** tasks_by_priority = gettaskbypriority();
        TCB* waiter = tasks_by_base_priority[highestPriority];
        
        waiter->state = STATE_READY;

        tasks_by_priority[waiter->priority] = waiter;
        *task_bitmap |= 1U << waiter->priority;
        q->empty_receive_bitmap &= ~(1U << highestPriority);
        os_exit_critical(saved);
        yield();
        return 1;
    }
    os_exit_critical(saved);
    return 1;
    
}

int os_queue_receive_isr(os_queue *q, void* dst){
    

    uint32_t saved = os_enter_critical();
    OS_ASSERT(q->capacity > 0); // capacity should not be 0

    if(q->count == 0){
        os_exit_critical(saved);
        return 0;
        
    }
        
    os_memcpy(dst,q->buffer+ q->tail*q->size_item,q->size_item);

    q->tail = (q->tail + 1) % q->capacity; //overflow check
    q->count--;

    //check if any send task is blocked and set it to running
    if(q->full_wait_bitmap != 0){

        uint32_t highestPriority = 31 - __builtin_clz(q->full_wait_bitmap);
        uint32_t* task_bitmap = gettaskbitmap();

        //set state, set task bitmap, and clear bit in wait_bitmap
        TCB** tasks_by_base_priority = gettaskbybase();
        TCB** tasks_by_priority = gettaskbypriority();
        TCB* waiter = tasks_by_base_priority[highestPriority];
        
        waiter->state = STATE_READY;

        tasks_by_priority[waiter->priority] = waiter;
        *task_bitmap |= 1U << waiter->priority;
        q->full_wait_bitmap &= ~(1U << highestPriority);
        os_exit_critical(saved);
        yield();
        return 1;
    }

    os_exit_critical(saved);
    return 1;
}   