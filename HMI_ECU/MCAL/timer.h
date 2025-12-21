/**
 * @file    timer.h
 * @brief   MCAL - GPTM (General Purpose Timer) driver for TM4C123GH6PM.
 *
 * This module provides GPTM timer functionality with:
 *   - Millisecond-based delays using hardware timers
 *   - One-shot and periodic timer modes
 *   - Interrupt-based callbacks
 *
 * Layer: MCAL
 */

#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

/*==========================================================================
 *                        Type Definitions
 *=========================================================================*/

/**
 * @brief Logical timer channel ID (TIMER0..TIMER5).
 */
typedef enum
{
    TIMER_0 = 0,
    TIMER_1,
    TIMER_2,
    TIMER_3,
    TIMER_4,
    TIMER_5,
    TIMER_NUM
} Timer_IdType;

/**
 * @brief Operating mode for a GPTM timer.
 */
typedef enum
{
    TIMER_MODE_ONE_SHOT = 0,
    TIMER_MODE_PERIODIC
} Timer_ModeType;

/**
 * @brief Callback function type for timer expiry.
 */
typedef void (*Timer_CallbackType)(void);

/*==========================================================================
 *                           API Prototypes
 *=========================================================================*/

/**
 * @brief Initialize GPTM timers (clocks, default config).
 */
void Timer_Init(void);

/**
 * @brief Start a GPTM timer in milliseconds with a callback.
 *
 * @param timerId      Logical timer channel (TIMER_0..TIMER_5).
 * @param durationMs   Duration in milliseconds.
 * @param mode         One-shot or periodic.
 * @param callback     Function to call when timer expires (can be NULL).
 */
void Timer_StartMs(Timer_IdType timerId,
                   uint32_t durationMs,
                   Timer_ModeType mode,
                   Timer_CallbackType callback);

/**
 * @brief Stop a running GPTM timer.
 *
 * @param timerId      Logical timer channel to stop.
 */
void Timer_Stop(Timer_IdType timerId);

/**
 * @brief Blocking delay using a GPTM timer (busy wait).
 *
 * @param durationMs   Duration in milliseconds to delay.
 */
void DelayMs(uint32_t durationMs);

#endif /* TIMER_H */
