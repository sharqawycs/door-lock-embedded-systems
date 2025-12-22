/*****************************************************************************
 * File: test_buzzer_simple.h
 * Description: Simple buzzer test using REAL Control_ECU drivers
 *****************************************************************************/

#include "../Control_ECU/MCAL/tm4c123gh6pm.h"
#include "../Control_ECU/MCAL/timer.h"
#include "../Control_ECU/HAL/buzzer.h"

int main(void)
{
    Timer_Init();
    Buzzer_Init();
    
    while (1)
    {
        /* Long beep */
        Buzzer_On();
        DelayMs(1000);
        Buzzer_Off();
        DelayMs(500);
        
        /* Short beeps */
        for (int i = 0; i < 3; i++)
        {
            Buzzer_On();
            DelayMs(200);
            Buzzer_Off();
            DelayMs(200);
        }
        
        DelayMs(2000);
    }
}
