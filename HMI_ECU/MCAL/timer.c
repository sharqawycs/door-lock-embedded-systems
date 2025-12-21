// Timer1 delay implementation

#include "timer.h"
#include "../CORE/tm4c123gh6pm.h"

#define SYS_CLOCK_HZ    16000000UL

void Timer_Init(void)
{
    SYSCTL_RCGCTIMER_R |= (1 << 1);
    while ((SYSCTL_PRTIMER_R & (1 << 1)) == 0);
    TIMER1_CTL_R = 0;
    TIMER1_CFG_R = 0x00;
    TIMER1_TAMR_R = 0x01;
    TIMER1_ICR_R = 0x01;
}

void DelayMs(uint32_t ms)
{
    uint32_t ticks = (SYS_CLOCK_HZ / 1000) * ms;
    TIMER1_TAILR_R = ticks - 1;
    TIMER1_ICR_R = 0x01;
    TIMER1_CTL_R = 0x01;
    while ((TIMER1_RIS_R & 0x01) == 0);
    TIMER1_CTL_R = 0;
    TIMER1_ICR_R = 0x01;
}
