// /**
//  * @file    test_gpio_red_led.c
//  * @brief   Test to verify MCAL GPIO + MCAL GPTM timer by toggling PF1 (RED LED).
//  */

// #include "mcal_gpio.h"
// #include "mcal_timer.h"
// #include <stdint.h>

// int main(void)
// {
//     /* Initialize GPTM timers (needed for Gptm_DelayMs) */
//     Gptm_Init();

//     /* Init GPIO Port F */
//     GPIO_InitPort(PORTF_ID);

//     /* Configure PF1 (Red LED pin) as output */
//     GPIO_ConfigPinAsOutput(PORTF_ID, 1);

//     while (1)
//     {
//         /* Turn LED ON */
//         GPIO_WritePin(PORTF_ID, 1, GPIO_LEVEL_HIGH);

//         /* 500 ms delay using MCAL GPTM */
//         Gptm_DelayMs(500);

//         /* Turn LED OFF */
//         GPIO_WritePin(PORTF_ID, 1, GPIO_LEVEL_LOW);

//         /* 500 ms delay */
//         Gptm_DelayMs(500);
//     }
// }
