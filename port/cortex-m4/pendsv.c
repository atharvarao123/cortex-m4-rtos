#include "pendsv.h"
#include "task.h"



__attribute__((naked)) void PendSV_Handler(void)
{
    __asm volatile (
        "MRS R0, PSP              \n" /* live task SP, hardware frame already stacked */
        "STMDB R0!, {R4-R11}      \n" /* save software frame; R0 walks down */
        "BL setsp                 \n" /* current->stackPointer = R0 */
        "BL pick_next             \n" /* step 3: no-op */
        "BL getsp                 \n" /* R0 = current->stackPointer */
        "LDMIA R0!, {R4-R11}      \n" /* restore software frame; R0 walks up */
        "MSR PSP, R0              \n" /* PSP now at hardware frame */
        "LDR LR, =0xFFFFFFFD      \n"
        "BX LR                    \n"
    );
}
