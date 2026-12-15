//assert function needs to be a macro, which allows the use of __FILE__ and __LINE__ 

#ifndef ASSERT_H

#define ASSERT_H


//macro function to check if !condition
//do while instead of if else statement

#define OS_ASSERT(cond) \
    do { \
        if (!(cond)) \
            assert_failed(__FILE__, __LINE__, #cond); \
    } while (0)

void assert_failed(const char* file, int line, const char* expression);

#endif 