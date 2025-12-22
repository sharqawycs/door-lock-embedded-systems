/******************************************************************************
 * File: buzzer.c
 * Module: Buzzer Driver
 * Description: Buzzer HAL implementation
 * Hardware connection:
 *   Buzzer -> PF3
 ******************************************************************************/

#include "buzzer.h"
#include "../HMI_ECU/dio.h"

/******************************************************************************
 *                              Pin Configuration                              *
 ******************************************************************************/

#define BUZZER_PORT     PORTF
#define BUZZER_PIN      PIN3

/******************************************************************************
 *                          Function Definitions                               *
 ******************************************************************************/

/*
 * Buzzer_Init
 * Initializes PF3 as output pin for buzzer control.
 * Sets pin to LOW initially (buzzer off).
 */
void Buzzer_Init(void)
{
    /* Initialize PF3 as output */
    DIO_Init(BUZZER_PORT, BUZZER_PIN, OUTPUT);
    
    /* Start with buzzer off */
    DIO_WritePin(BUZZER_PORT, BUZZER_PIN, LOW);
}

/*
 * Buzzer_On
 * Turns the buzzer on.
 */
void Buzzer_On(void)
{
    DIO_WritePin(BUZZER_PORT, BUZZER_PIN, HIGH);
}

/*
 * Buzzer_Off
 * Turns the buzzer off.
 */
void Buzzer_Off(void)
{
    DIO_WritePin(BUZZER_PORT, BUZZER_PIN, LOW);
}
