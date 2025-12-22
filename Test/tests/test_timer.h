/*****************************************************************************
 * File: test_timer.h
 * Description: Test timer delays using REAL Control_ECU timer driver
 *****************************************************************************/

#include "../Control_ECU/MCAL/tm4c123gh6pm.h"
#include "../Control_ECU/MCAL/timer.h"
#include "../Control_ECU/MCAL/dio.h"

int main(void)
{
    Timer_Init();
    DIO_InitPort(PORTF);
    DIO_SetPinDirection(PORTF, PIN1, OUTPUT);  // Red LED
    DIO_SetPinDirection(PORTF, PIN2, OUTPUT);  // Blue LED
    DIO_SetPinDirection(PORTF, PIN3, OUTPUT);  // Green LED
    
    while (1)
    {
        /* Test 100ms delay - Red LED */
        DIO_WritePin(PORTF, PIN1, HIGH);
        DelayMs(100);
        DIO_WritePin(PORTF, PIN1, LOW);
        DelayMs(100);
        
        /* Test 500ms delay - Green LED */
        DIO_WritePin(PORTF, PIN3, HIGH);
        DelayMs(500);
        DIO_WritePin(PORTF, PIN3, LOW);
        DelayMs(500);
        
        /* Test 1000ms delay - Blue LED */
        DIO_WritePin(PORTF, PIN2, HIGH);
        DelayMs(1000);
        DIO_WritePin(PORTF, PIN2, LOW);
        DelayMs(1000);
    }
}
