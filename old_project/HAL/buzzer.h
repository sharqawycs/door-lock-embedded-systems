/**
 * @file    buzzer.h
 * @brief   HAL - Buzzer driver interface (Control ECU).
 *
 * This module provides high-level control of the buzzer used
 * for lockout / alarm indication in the door locker system.
 *
 * Layer: HAL
 * ECU:   CONTROL_ECU
 */

#ifndef BUZZER_H_
#define BUZZER_H_
#include "system_config.h" /* BUZZER_PORT, BUZZER_PIN mapping       */
#include "std_types.h"        /* For uint8, uint16, etc.          */

/********************************************************************
 *                         Type Definitions                         *
 ********************************************************************/

/**
 * @brief Logical state of the buzzer.
 */
typedef enum
{
    BUZZER_STATE_OFF = 0,
    BUZZER_STATE_ON
} Buzzer_StateType;

/********************************************************************
 *                       Function Prototypes                        *
 ********************************************************************/

/**
 * @brief Initialize the buzzer hardware.
 *
 * This function must be called once during system initialization.
 * It configures the buzzer GPIO pin as output using the MCAL layer.
 */
void Buzzer_Init(void);

/**
 * @brief Turn the buzzer on (continuous sound).
 *
 * This is a blocking/non-blocking control of the hardware line
 * depending on how the buzzer is connected (active-high or active-low).
 */
void Buzzer_On(void);

/**
 * @brief Turn the buzzer off (no sound).
 */
void Buzzer_Off(void);

/**
 * @brief Generate a blocking beep for a given duration in milliseconds.
 *
 * This function turns the buzzer ON, waits for the specified duration,
 * then turns it OFF. It uses MCAL delay function (e.g., SysTick-based).
 *
 * @param durationMs  Duration of the beep in milliseconds.
 */
void Buzzer_Beep(uint16 durationMs);

/**
 * @brief Set the buzzer state explicitly.
 *
 * @param state Desired buzzer state (ON / OFF).
 */
void Buzzer_SetState(Buzzer_StateType state);

#endif /* BUZZER_H_ */
