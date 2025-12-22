// Timer1 delay implementation

#include "timer.h"
#include "tm4c123gh6pm.h"

#define SYS_CLOCK_HZ    16000000UL

void Timer_Init(void)
{
    SYSCTL_RCGCTIMER_R |= TIMER_RCGC_TIMER1;
    while ((SYSCTL_PRTIMER_R & TIMER_RCGC_TIMER1) == 0U)
    {
        /* Wait for Timer1 to be ready */
    }
    TIMER1_CTL_R = 0U;
    TIMER1_CFG_R = TIMER_CFG_32BIT;
    TIMER1_TAMR_R = TIMER_TAMR_ONE_SHOT;
    TIMER1_ICR_R = TIMER_ICR_TATOCINT;
}

void DelayMs(uint32_t ms)
{
    uint32_t ticks = (SYS_CLOCK_HZ / 1000UL) * ms;
    TIMER1_TAILR_R = ticks - 1U;
    TIMER1_ICR_R = TIMER_ICR_TATOCINT;
    TIMER1_CTL_R = TIMER_CTL_TAEN;
    
    while ((TIMER1_RIS_R & TIMER_RIS_TATORIS) == 0U)
    {
        /* Wait for timer timeout */
    }
    
    TIMER1_CTL_R = 0U;
    TIMER1_ICR_R = TIMER_ICR_TATOCINT;
}
