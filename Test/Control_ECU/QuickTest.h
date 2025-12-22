/*****************************************************************************
 * File: QuickTest.h
 * Description: Quick test for immediate feedback
 * Hardware: TM4C123GH6PM
 * Tests: Basic functionality - motor and buzzer
 *****************************************************************************/

#include "tm4c123gh6pm.h"
#include "HMI_ECU/timer.h"
#include "Control_ECU/motor.h"
#include "Control_ECU/buzzer.h"

int main(void)
{
    /* Initialize */
    Timer_Init();
    Motor_Init();
    Buzzer_Init();
    
    /* Quick test sequence */
    
    /* 1. Buzzer beep to indicate start */
    Buzzer_On();
    DelayMs(200);
    Buzzer_Off();
    DelayMs(500);
    
    /* 2. Motor right (door open) */
    Motor_Right();
    DelayMs(3000);
    Motor_Stop();
    
    /* Success beep */
    Buzzer_On();
    DelayMs(200);
    Buzzer_Off();
    
    /* 3. Wait 2 seconds */
    DelayMs(2000);
    
    /* 4. Motor left (door close) */
    Motor_Left();
    DelayMs(3000);
    Motor_Stop();
    
    /* Success beep */
    Buzzer_On();
    DelayMs(200);
    Buzzer_Off();
    
    /* Repeat forever */
    while (1)
    {
        DelayMs(5000);
        
        /* Open */
        Buzzer_On();
        DelayMs(100);
        Buzzer_Off();
        Motor_Right();
        DelayMs(3000);
        Motor_Stop();
        
        DelayMs(2000);
        
        /* Close */
        Buzzer_On();
        DelayMs(100);
        Buzzer_Off();
        Motor_Left();
        DelayMs(3000);
        Motor_Stop();
    }
}
