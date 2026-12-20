#include "tick.h"
#include "board.h"
#include "task.h"

#define SYST_CSR (*(volatile uint32_t *)0xE000E010)  //control
#define SYST_RVR (*(volatile uint32_t *)0xE000E014)  //reload
#define SYST_CVR (*(volatile uint32_t *)0xE000E018)  //current
#define SCB_ICSR (*(volatile uint32_t *)0xE000ED04)

static volatile uint32_t ticks;

void tick_init(void)
{
    //this follows SAM C21 Systick Configuration


    SYST_CSR = SYST_CSR & ~ (1U); //disable systick
    SYST_RVR = (CPU_HZ/TICK_HZ) - 1; // -1 since 0 is also counted a valid clock cycle
    SYST_CVR = 0; //reset current value

    SYST_CSR = SYST_CSR | (1U<<1); //enable interrupt 
    SYST_CSR = SYST_CSR | (1U<<2); //enable CPU Clock
    SYST_CSR = SYST_CSR | (1U); //enable systick
    
}

void SysTick_Handler(void)
{
    ticks++; // every time the interrupt is called, tick count goes up by one 

    checkTaskTickCount(ticks);

    SCB_ICSR =  (1U<<28); // pendSV

}

uint32_t tick_get(void) { return ticks; }