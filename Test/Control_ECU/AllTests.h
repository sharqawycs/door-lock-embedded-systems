/*****************************************************************************
 * File: AllTests.h
 * Description: Comprehensive test suite for all peripherals
 * Hardware: TM4C123GH6PM (Control_ECU)
 * Tests: Motor, Buzzer, EEPROM, UART
 *****************************************************************************/

#include "tm4c123gh6pm.h"
#include "HMI_ECU/timer.h"
#include "Control_ECU/motor.h"
#include "Control_ECU/buzzer.h"
#include "Control_ECU/uart1.h"
#include <stdio.h>

void Test_Motor(void);
void Test_Buzzer(void);
void Test_MotorWithBuzzer(void);
void Test_AllPeripherals(void);

/*****************************************************************************
 * Motor Tests
 *****************************************************************************/
void Test_Motor(void)
{
    printf("\r\n=== MOTOR TEST START ===\r\n");
    
    /* Test 1: Rotate Right (Door Opening) */
    printf("Test 1: Motor Right (8 sec)...\r\n");
    Motor_Right();
    DelayMs(8000);
    Motor_Stop();
    printf("Motor stopped.\r\n");
    DelayMs(1000);
    
    /* Test 2: Rotate Left (Door Closing) */
    printf("Test 2: Motor Left (8 sec)...\r\n");
    Motor_Left();
    DelayMs(8000);
    Motor_Stop();
    printf("Motor stopped.\r\n");
    DelayMs(1000);
    
    /* Test 3: Quick direction changes */
    printf("Test 3: Rapid direction changes...\r\n");
    for (int i = 0; i < 3; i++)
    {
        Motor_Right();
        DelayMs(1000);
        Motor_Stop();
        DelayMs(300);
        
        Motor_Left();
        DelayMs(1000);
        Motor_Stop();
        DelayMs(300);
    }
    
    printf("=== MOTOR TEST COMPLETE ===\r\n\r\n");
}

/*****************************************************************************
 * Buzzer Tests
 *****************************************************************************/
void Test_Buzzer(void)
{
    printf("\r\n=== BUZZER TEST START ===\r\n");
    
    /* Test 1: Single long beep */
    printf("Test 1: Long beep (2 sec)...\r\n");
    Buzzer_On();
    DelayMs(2000);
    Buzzer_Off();
    DelayMs(500);
    
    /* Test 2: Short beeps (success pattern) */
    printf("Test 2: Success pattern...\r\n");
    Buzzer_On();
    DelayMs(200);
    Buzzer_Off();
    DelayMs(200);
    Buzzer_On();
    DelayMs(200);
    Buzzer_Off();
    DelayMs(1000);
    
    /* Test 3: Alarm pattern (multiple rapid beeps) */
    printf("Test 3: Alarm pattern...\r\n");
    for (int i = 0; i < 5; i++)
    {
        Buzzer_On();
        DelayMs(300);
        Buzzer_Off();
        DelayMs(200);
    }
    
    printf("=== BUZZER TEST COMPLETE ===\r\n\r\n");
}

/*****************************************************************************
 * Motor + Buzzer Integration Test
 *****************************************************************************/
void Test_MotorWithBuzzer(void)
{
    printf("\r\n=== MOTOR + BUZZER INTEGRATION TEST ===\r\n");
    
    /* Simulate door opening with feedback */
    printf("Simulating door opening...\r\n");
    
    /* Start beep */
    Buzzer_On();
    DelayMs(100);
    Buzzer_Off();
    DelayMs(300);
    
    /* Open door */
    printf("Opening door...\r\n");
    Motor_Right();
    DelayMs(5000);
    Motor_Stop();
    
    /* Success beep */
    Buzzer_On();
    DelayMs(500);
    Buzzer_Off();
    printf("Door opened!\r\n");
    
    /* Wait */
    DelayMs(3000);
    
    /* Simulate door closing */
    printf("Closing door...\r\n");
    
    /* Warning beep */
    Buzzer_On();
    DelayMs(100);
    Buzzer_Off();
    DelayMs(300);
    
    /* Close door */
    Motor_Left();
    DelayMs(5000);
    Motor_Stop();
    
    /* Success beep */
    Buzzer_On();
    DelayMs(500);
    Buzzer_Off();
    printf("Door closed!\r\n");
    
    printf("=== INTEGRATION TEST COMPLETE ===\r\n\r\n");
}

/*****************************************************************************
 * Run All Tests
 *****************************************************************************/
void Test_AllPeripherals(void)
{
    printf("\r\n");
    printf("╔═══════════════════════════════════════════════════╗\r\n");
    printf("║   CONTROL_ECU - COMPREHENSIVE TEST SUITE         ║\r\n");
    printf("║   Hardware: TM4C123GH6PM (Tiva-C LaunchPad)      ║\r\n");
    printf("╚═══════════════════════════════════════════════════╝\r\n");
    printf("\r\n");
    
    /* Run individual tests */
    Test_Buzzer();
    Test_Motor();
    Test_MotorWithBuzzer();
    
    printf("\r\n");
    printf("╔═══════════════════════════════════════════════════╗\r\n");
    printf("║              ALL TESTS COMPLETED!                 ║\r\n");
    printf("╚═══════════════════════════════════════════════════╝\r\n");
    printf("\r\n");
}

/*****************************************************************************
 * Main Function
 *****************************************************************************/
int main(void)
{
    /* Initialize Timer for delays */
    Timer_Init();
    
    /* Initialize UART for printf */
    UART_Init();
    
    /* Initialize peripherals */
    Motor_Init();
    Buzzer_Init();
    
    /* Run all tests */
    Test_AllPeripherals();
    
    /* Infinite loop */
    while (1)
    {
        /* Tests completed - do nothing */
    }
}
