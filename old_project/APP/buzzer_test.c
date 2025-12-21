// /**
//  * @file    buzzer_test.c
//  * @brief   Application-level test for HAL Buzzer driver.
//  *
//  * This test verifies:
//  *  - Buzzer initialization
//  *  - ON / OFF control
//  *  - Blocking beep functionality
//  *
//  * ECU: CONTROL_ECU
//  * Layer: Application (Test)
//  */

// #include "buzzer.h"
// #include "mcal_timer.h"   /* For Delay_ms */

// /********************************************************************
//  *                        Test Functions                            *
//  ********************************************************************/

// void Buzzer_Test(void)
// {
//     /* Initialize buzzer */
//     Buzzer_Init();

//     /* --------------------------------------------------
//      * Test 1: Single short beep (startup indication)
//      * -------------------------------------------------- */
//     Buzzer_Beep(100);   /* 100 ms beep */
//     Gptm_DelayMs(500);

//     /* --------------------------------------------------
//      * Test 2: Manual ON / OFF control
//      * -------------------------------------------------- */
//     Buzzer_On();
//     Gptm_DelayMs(3000);     /* buzzer ON for 3 seconds */
//     Buzzer_Off();
//     Gptm_DelayMs(500);

//     /* --------------------------------------------------
//      * Test 3: Multiple beeps (alarm-style)
//      * -------------------------------------------------- */
//     for (uint8 i = 0; i < 3; i++)
//     {
//         Buzzer_Beep(500);
//         Gptm_DelayMs(300);
//     }

//     /* --------------------------------------------------
//      * Test finished – buzzer should be OFF
//      * -------------------------------------------------- */
//     Buzzer_Off();
// }

// int main(void)
// {
//     /* Initialize MCAL timers (needed for Delay_ms) */
//     Gptm_Init();

//     /* Run the buzzer test */
//     Buzzer_Test();

//     /* End of test: loop forever */
//     while (1)
//     {
//         /* Idle */
//         Gptm_DelayMs(1000);
//     }

//     /* return 0; not reached */
// }