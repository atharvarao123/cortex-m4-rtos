#ifndef QUEUE_H

#define QUEUE_H

#include "stdint.h"


typedef struct{

    uint32_t capacity;
    uint32_t size_item; //size of each item
    uint32_t head;
    uint32_t tail;
    uint32_t count; //num of elements
    uint8_t* buffer; //pointer to the storage
    //these two bitmaps hold the tasks that get blocked if the queue is full/empty when they tried to send/recieve
    uint32_t full_wait_bitmap;
    uint32_t empty_receive_bitmap;
}os_queue;

void os_queue_init(os_queue* q, uint32_t capacity , uint32_t size, uint8_t* buffer);
int os_queue_send(os_queue* q, const void* data);
int os_queue_receive(os_queue *q, void* dst);
int os_queue_receive_isr(os_queue *q, void* dst);
int os_queue_send_isr(os_queue* q, const void* data);

#endif