/*****************************************************************************
 * File: test_motor_simple.h
 * Description: Simple motor test using REAL Control_ECU drivers
 *****************************************************************************/

#include "../Control_ECU/MCAL/tm4c123gh6pm.h"
#include "../Control_ECU/MCAL/timer.h"
#include "../Control_ECU/HAL/motor.h"

int main(void)
{
    Timer_Init();
    Motor_Init();
    
    while (1)
    {
        /* Rotate right */
        Motor_Right();
        DelayMs(3000);
        Motor_Stop();
        DelayMs(1000);
        
        /* Rotate left */
        Motor_Left();
        DelayMs(3000);
        Motor_Stop();
        DelayMs(1000);
    }
}
