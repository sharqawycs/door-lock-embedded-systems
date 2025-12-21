/**
 * @file    buzzer.c
 * @brief   HAL - Buzzer driver implementation (Control ECU).
 *
 * This module implements high-level functions to control the buzzer
 * used to signal wrong password attempts, lockout mode, or alarms.
 *
 * It sits on top of the MCAL GPIO and Timer modules:
 *  - Uses GPIO to drive the buzzer pin.
 *  - Uses a delay function for blocking beep generation.
 *
 * NOTE:
 *  - The physical mapping (port/pin) of the buzzer must be defined
 *    in system_config.h as BUZZER_PORT and BUZZER_PIN.
 *  - The actual MCAL function names (GPIO_WritePin, GPTM_Delayms, etc.)
 *    may need to be adjusted to match your implementation.
 *
 * Layer: HAL
 * ECU:   CONTROL_ECU
 */

#include "buzzer.h"
#include "mcal_gpio.h"    /* MCAL GPIO abstraction              */
#include "mcal_timer.h"   /* MCAL timer/delay abstraction       */
#include "system_config.h" /* BUZZER_PORT, BUZZER_PIN mapping       */
/********************************************************************
 *                      Local Macro Definitions                     *
 ********************************************************************/

/*
 * If your buzzer is active-high, BUZZER_ACTIVE_LEVEL should be 1.
 * If it is active-low, set BUZZER_ACTIVE_LEVEL to 0.
 */
#ifndef BUZZER_ACTIVE_LEVEL
#define BUZZER_ACTIVE_LEVEL    (1u)
#endif

#define BUZZER_INACTIVE_LEVEL  (0u)

/********************************************************************
 *                      Local Data Definitions                      *
 ********************************************************************/

/* Current logical state of the buzzer (for debug/inspection). */
static Buzzer_StateType Buzzer_CurrentState = BUZZER_STATE_OFF;

/********************************************************************
 *                        Function Definitions                      *
 ********************************************************************/

void Buzzer_Init(void)
{
    /*
     * Here we assume that:
     *  - MCAL has a function to configure a pin direction as output.
     *  - MCAL has a function to write logic levels to a pin.
     *
     * Adjust these calls to match your actual MCAL API.
     */

    /* Configure buzzer pin as output. */
    GPIO_ConfigPinAsOutput(BUZZER_PORT, BUZZER_PIN);

    /* Ensure buzzer is off at startup. */
    GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, BUZZER_INACTIVE_LEVEL);
    Buzzer_CurrentState = BUZZER_STATE_OFF;
}

void Buzzer_On(void)
{
    GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, BUZZER_ACTIVE_LEVEL);
    Buzzer_CurrentState = BUZZER_STATE_ON;
}

void Buzzer_Off(void)
{
    GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, BUZZER_INACTIVE_LEVEL);
    Buzzer_CurrentState = BUZZER_STATE_OFF;
}

void Buzzer_SetState(Buzzer_StateType state)
{
    if (state == BUZZER_STATE_ON)
    {
        Buzzer_On();
    }
    else
    {
        Buzzer_Off();
    }
}

void Buzzer_Beep(uint16 durationMs)
{
    /*
     * This is a simple blocking beep.
     * If non-blocking behavior is required, you can instead:
     *  - Turn buzzer ON;
     *  - Start a timer for durationMs;
     *  - Turn buzzer OFF in the timer callback.
     */

    Buzzer_On();
    Gptm_DelayMs((uint32)durationMs);
    Buzzer_Off();
}
