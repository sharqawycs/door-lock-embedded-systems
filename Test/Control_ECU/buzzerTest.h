#include "tm4c123gh6pm.h"
#include "HMI_ECU/timer.h"

int main(void)
{
    volatile uint32_t delay;
    
    Timer_Init();
    
    /* Complete Port F initialization for buzzer on PF3 */
    SYSCTL_RCGCGPIO_R |= 0x20;  /* Enable Port F clock */
    delay = SYSCTL_RCGCGPIO_R;   /* Stabilization delay */
    delay = SYSCTL_RCGCGPIO_R;   
    while((SYSCTL_PRGPIO_R & 0x20) == 0); /* Wait until Port F is ready */
    
    /* Unlock Port F (critical for PF0, but do it for whole port) */
    GPIO_PORTF_LOCK_R = 0x4C4F434B;  /* Unlock key */
    GPIO_PORTF_CR_R |= (1 << 3);     /* Allow changes to PF3 */
    
    /* Disable alternate function and configure as GPIO */
    GPIO_PORTF_AFSEL_R &= ~(1 << 3);  /* Disable alternate function on PF3 */
    GPIO_PORTF_PCTL_R &= ~0x0000F000; /* Clear PCTL for PF3 (bits 12-15) */
    
    /* Configure PF3 as output */
    GPIO_PORTF_DIR_R |= (1 << 3);    /* PF3 as output */
    GPIO_PORTF_DEN_R |= (1 << 3);    /* Enable digital on PF3 */
    GPIO_PORTF_DATA_R &= ~(1 << 3);  /* Start low */
    
    /* Lock Port F again */
    GPIO_PORTF_LOCK_R = 0;
    
    /* Also init RED LED (PF1) for visual feedback */
    GPIO_PORTF_DIR_R |= (1 << 1);
    GPIO_PORTF_DEN_R |= (1 << 1);
    
    while (1)
    {
        /* Turn RED LED ON + PF3 (Buzzer) ON */
        GPIO_PORTF_DATA_R |= (1 << 1) | (1 << 3);
        DelayMs(500);
        
        /* Turn RED LED OFF + PF3 (Buzzer) OFF */
        GPIO_PORTF_DATA_R &= ~((1 << 1) | (1 << 3));
        DelayMs(500);
    }
}
