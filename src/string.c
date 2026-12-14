#include "string.h"


//this is not optimized
//can align and set by words
//maybe in the future?

void *os_memcpy(void* dst, const void* src, size_t size){

    char* destination = (char*)dst;
    char* source = (char*)src;

    for(unsigned i = 0; i < size; i++){
        destination[i] = source[i];
    }

    return dst;

}

void *os_memset(void *dst, int val, size_t size){
    
    char* destination = (char*)dst;
    unsigned char val_c = (unsigned char) val;

    for(unsigned i =0; i < size; i++){
        destination[i] = val_c;
    }

    return dst;
}
