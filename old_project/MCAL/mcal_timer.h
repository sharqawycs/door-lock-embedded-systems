/**
 * @file    mcal_timer.h
 * @brief   MCAL - GPTM (General Purpose Timer) driver for TM4C123.
 *
 * Layer:   MCAL
 *
 * NOTE:
 *  - Ensure there is only one copy of this header in your project's include paths.
 *  - If you have another header with the same name in another folder, remove or
 *    unify it to avoid duplicate/conflicting declarations.
 */

#ifndef MCAL_TIMER_H_
#define MCAL_TIMER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "std_types.h"   /* uint8, uint16, uint32, etc. */

/*==========================================================================
 *                        Type Definitions (tagged enums)
 *=========================================================================*/

/**
 * @brief Logical timer channel ID (GPTM_TIMER0..GPTM_TIMER5).
 */
  
  
typedef enum Gptm_TimerIdTag
{
    GPTM_TIMER0 = 0,
    GPTM_TIMER1,
    GPTM_TIMER2,
    GPTM_TIMER3,
    GPTM_TIMER4,
    GPTM_TIMER5,
    GPTM_NUM_TIMERS
} Gptm_TimerIdType;

/**
 * @brief Operating mode for a GPTM timer.
 */
typedef enum Gptm_TimerModeTag
{
    GPTM_MODE_ONE_SHOT = 0,
    GPTM_MODE_PERIODIC
} Gptm_TimerModeType;

/**
 * @brief Callback function type for timer expiry.
 */
typedef void (*Gptm_CallbackType)(void);

/*==========================================================================
 *                           API Prototypes
 *=========================================================================*/

/**
 * @brief Initialize GPTM timers (clocks, default config).
 */
void Gptm_Init(void);

/**
 * @brief Start a GPTM timer in milliseconds with a callback.
 *
 * @param timerId      Logical timer channel (GPTM_TIMER0..GPTM_TIMER5).
 * @param durationMs   Duration in milliseconds.
 * @param mode         One-shot or periodic.
 * @param callback     Function to call when timer expires (can be NULL).
 */
void Gptm_StartTimerMs(Gptm_TimerIdType timerId,
                       uint32 durationMs,
                       Gptm_TimerModeType mode,
                       Gptm_CallbackType callback);

/**
 * @brief Stop a running GPTM timer.
 */
void Gptm_StopTimer(Gptm_TimerIdType timerId);

/**
 * @brief Blocking delay using a GPTM timer (busy wait).
 */
void Gptm_DelayMs(uint32 durationMs);

#ifdef __cplusplus
}
#endif

#endif /* MCAL_TIMER_H_ */
