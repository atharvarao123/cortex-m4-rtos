#include "port.h"



uint32_t os_enter_critical(void)
{
    uint32_t saved;
    uint32_t prio = OS_MAX_SYSCALL_PRIO;

    __asm volatile (
        "mrs %0, basepri \n"   /* read old BASEPRI into saved */
        "msr basepri, %1 \n"   /* set BASEPRI = 0x80 (mask >= 0x80) */
        "isb             \n"   /* make the mask take effect immediately */
        : "=r" (saved)         /* %0: output */
        : "r" (prio)           /* %1: input */
        : "memory"             /* compiler barrier: don't reorder loads/stores across this */
    );

    return saved;
}

void os_exit_critical(uint32_t saved)
{
    __asm volatile (
        "msr basepri, %0 \n"   /* restore previous BASEPRI */
        "isb             \n"
        :
        : "r" (saved)
        : "memory"
    );
}



