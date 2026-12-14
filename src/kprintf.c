#include "kprintf.h"
#include "uart.h"

//the split of the two functions helps when another function utilizes the ... 

//kernal printf provides the list of parameters and the string to the kernalvprintf functions
void kernal_printf(const char* value, ...){
    va_list args;
    va_start(args,value); // args point to value + 1 in paramater list
    kernal_vprintf(value,args);
    va_end(args);
}

//helper for printing integer/hex 
void print_integer(unsigned number, unsigned base){

    char hold_values[12];
    int i = 0;

    if(number == 0){
        uart_putc('0');
        return;
    }

    while(number>0){
        unsigned digit = number%base;
        if(digit < 10){
            hold_values[i] = '0' + digit; // 0 - 9 
        }
        else{
            hold_values[i] = 'a' + (digit - 10);
        }
        i++;
        number = number / base;

    }

    //print in reverse order, i mean technically not

    while(i > 0){
        i--;
        uart_putc(hold_values[i]);
    }

}

//iterates
void kernal_vprintf(const char* value, va_list arguments){

    char ch = ' ';
    int index = 0;
    while(ch!='\0'){

       ch = value[index];
       if(ch!='%'){
        uart_putc(ch);
        index++;
        continue;

       }
       index++;
       ch = value[index];

       //find what format specificer

       switch (ch) {

        case '%': uart_putc('%');
                  break;

        case 'c': int c = va_arg(arguments,int);
                
                  uart_putc((char)c);
                  break;

        case 's': const char* str = va_arg(arguments,const char *);
                  uart_puts(str);
                  break;

        case 'd': int value = va_arg(arguments, int);
                  if(value < 0){
                    uart_putc('-');
                    print_integer((unsigned)(-value),10);
                  }
                  else{
                    print_integer(value,10);
                  }
        
                break;
        case 'u': unsigned val = va_arg(arguments,unsigned);
                  print_integer(val,10);
                  break;

        case 'x': unsigned hex = va_arg(arguments,unsigned);
                  print_integer(hex,16);
                   break;

        default:  uart_putc('!'); //this should not happen  
                  break;
        }
        
        index++;
    }

    
}