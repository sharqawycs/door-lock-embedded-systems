// /**
//  * @file    test_eeprom.c
//  * @brief   Test HAL EEPROM for password + timeout using MCAL GPIO.
//  *
//  * SUCCESS  → Green LED (PF3)
//  * FAILURE  → Red LED (PF1)
//  */

// #include <stdint.h>
// #include <stdbool.h>
// #include <string.h>

// #include "mcal_gpio.h"
// #include "mcal_timer.h"
// #include "eeprom.h"

// /* --------------------------------------------------------------------
//  * Test Data
//  * ------------------------------------------------------------------*/
// static const uint8 TestPassword[EEPROM_PASSWORD_LEN] = {1, 2, 3, 4, 5};
// static const uint8 TestTimeout = 15;

// static uint8 ReadPassword[EEPROM_PASSWORD_LEN];
// static uint8 ReadTimeout;

// /* --------------------------------------------------------------------
//  * LED helper functions
//  * ------------------------------------------------------------------*/
// static void Led_Green(void)
// {
//     GPIO_WritePin(PORTF_ID, PIN1_ID, GPIO_LEVEL_LOW);      // red off
//     GPIO_WritePin(PORTF_ID, PIN3_ID, GPIO_LEVEL_HIGH);     // green on
// }

// static void Led_Red(void)
// {
//     GPIO_WritePin(PORTF_ID, PIN3_ID, GPIO_LEVEL_LOW);      // green off
//     GPIO_WritePin(PORTF_ID, PIN1_ID, GPIO_LEVEL_HIGH);     // red on
// }

// /* --------------------------------------------------------------------
//  * MAIN EEPROM TEST
//  * ------------------------------------------------------------------*/
// int main(void)
// {       /* Initialize GPTM timers (needed for Gptm_DelayMs) */
//     Gptm_Init();

//     /* Init GPIO Port F */
//     GPIO_InitPort(PORTF_ID);

//     /* Configure PF1 (Red LED pin) as output */
//     GPIO_ConfigPinAsOutput(PORTF_ID, 2);
//     GPIO_WritePin(PORTF_ID, 2, GPIO_LEVEL_HIGH);    
//     Gptm_DelayMs(500);
//     GPIO_WritePin(PORTF_ID, 2, GPIO_LEVEL_LOW);     
//     EEPROM_Init();
//     if (!HAL_EEPROM_IsInitialized())
//     {
//         HAL_EEPROM_SetInitializedFlag();
//     }
//     /* Initialize GPTM Timer (required for delay) */
//     Gptm_Init();

//     /* Initialize Port F (LEDs port) */
//     GPIO_InitPort(PORTF_ID);

//     /* Configure LEDs pins */
//     GPIO_ConfigPinAsOutput(PORTF_ID, PIN1_ID);   // Red LED
//     GPIO_ConfigPinAsOutput(PORTF_ID, PIN3_ID);   // Green LED

//     /* Turn both OFF initially */
//     GPIO_WritePin(PORTF_ID, PIN1_ID, GPIO_LEVEL_LOW);
//     GPIO_WritePin(PORTF_ID, PIN3_ID, GPIO_LEVEL_LOW);

//     /* -------------------------
//      * 1. Save password
//      * -------------------------*/
//     EEPROM_Status st_pw_write = HAL_EEPROM_SavePassword(TestPassword);

//     Gptm_DelayMs(10);

//     /* Read password back */
//     EEPROM_Status st_pw_read = HAL_EEPROM_GetPassword(ReadPassword);

//     /* -------------------------
//      * 2. Save timeout
//      * -------------------------*/
//     EEPROM_Status st_to_write = HAL_EEPROM_SaveTimeout(TestTimeout);

//     Gptm_DelayMs(10);

//     ReadTimeout = HAL_EEPROM_GetTimeout();

//     /* -------------------------
//      * 3. Compare password
//      * -------------------------*/
//     bool passwordMatch = true;

//     for (uint8 i = 0; i < EEPROM_PASSWORD_LEN; i++)
//     {
//         if (ReadPassword[i] != TestPassword[i])
//         {
//             passwordMatch = false;
//             break;
//         }
//     }

//     /* -------------------------
//      * 4. Compare timeout
//      * -------------------------*/
//     bool timeoutMatch = (ReadTimeout == TestTimeout);

//     /* -------------------------
//      * 5. Final decision
//      * -------------------------*/
//     bool success =
//         (st_pw_write == EEPROM_OK) &&
//         (st_pw_read  == EEPROM_OK) &&
//         (st_to_write == EEPROM_OK) &&
//         passwordMatch &&
//         timeoutMatch;
//     if (st_pw_write == EEPROM_OK)
//         {
//             Led_Green();
//             GPIO_WritePin(PORTF_ID, PIN3_ID, GPIO_LEVEL_LOW);  
//         } 
//     if (st_pw_read  == EEPROM_OK) 
//     {
//             Led_Green();
//             GPIO_WritePin(PORTF_ID, PIN3_ID, GPIO_LEVEL_LOW);  
//     }     
//     if (st_to_write == EEPROM_OK) 
//     {
//             Led_Green();
//             GPIO_WritePin(PORTF_ID, PIN3_ID, GPIO_LEVEL_LOW);  
//     }
//     if (passwordMatch)
//     {
//             Led_Green();
//             GPIO_WritePin(PORTF_ID, PIN3_ID, GPIO_LEVEL_LOW);  
//     }
//     if (timeoutMatch)
//     {
//             Led_Green();
//             GPIO_WritePin(PORTF_ID, PIN3_ID, GPIO_LEVEL_LOW);  
//     }
//     if (success)
//     {
//         Led_Green();
//     }
//     else
//     {
//         Led_Red();
//     }

//     /* Freeze here */
//     while (1)
//     {
//         Gptm_DelayMs(1000);
//     }

//     return 0;
// }
