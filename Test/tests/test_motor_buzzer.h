/*****************************************************************************
 * File: test_motor_buzzer.h
 * Description: Test motor and buzzer using REAL Control_ECU drivers
 * 
 * Hardware: Control_ECU TM4C123GH6PM
 * Drivers: Uses actual motor.c, buzzer.c, timer.c from ../Control_ECU/
 *****************************************************************************/

#include "../Control_ECU/MCAL/tm4c123gh6pm.h"
#include "../Control_ECU/MCAL/timer.h"
#include "../Control_ECU/HAL/motor.h"
#include "../Control_ECU/HAL/buzzer.h"

int main(void)
{
    /* Initialize peripherals using REAL drivers */
    Timer_Init();
    Motor_Init();
    Buzzer_Init();
    
    /* Start beep - indicate test started */
    Buzzer_On();
    DelayMs(200);
    Buzzer_Off();
    DelayMs(500);
    
    /* Test loop - simulates door operation */
    while (1)
    {
        /* ==== DOOR OPEN SEQUENCE ==== */
        
        /* Warning beep before opening */
        Buzzer_On();
        DelayMs(100);
        Buzzer_Off();
        DelayMs(200);
        
        /* Open door (rotate right) */
        Motor_Right();
        DelayMs(5000);  // 5 seconds to open
        Motor_Stop();
        
        /* Success beep */
        Buzzer_On();
        DelayMs(300);
        Buzzer_Off();
        
        /* Door stays open */
        DelayMs(3000);  // 3 seconds
        
        
        /* ==== DOOR CLOSE SEQUENCE ==== */
        
        /* Warning beep before closing */
        Buzzer_On();
        DelayMs(100);
        Buzzer_Off();
        DelayMs(200);
        
        /* Close door (rotate left) */
        Motor_Left();
        DelayMs(5000);  // 5 seconds to close
        Motor_Stop();
        
        /* Success beep */
        Buzzer_On();
        DelayMs(300);
        Buzzer_Off();
        
        /* Wait before next cycle */
        DelayMs(5000);  // 5 seconds
    }
}
