/**
 * @file    mcal_timer.c
 * @brief   MCAL - GPTM (General Purpose Timer) driver implementation.
 *
 * This module wraps TivaWare's general purpose timers (Timer0..Timer5)
 * to provide:
 *   - Millisecond-based one-shot and periodic timers.
 *   - Interrupt-based callbacks upon timer expiry.
 *   - A simple blocking delay function (Gptm_DelayMs).
 *
 * Layer: MCAL
 */

#include "mcal_timer.h"
#include "std_types.h"
   
/*====================================================================
 *                        TivaWare Includes
 *===================================================================*/

#include <stdbool.h>
#include <stdint.h>

#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"

/*====================================================================
 *                    Local Configuration & Mapping
 *===================================================================*/

/*
 * NOTE:
 *  - Adjust SYS_CLOCK_HZ to match your real system clock.
 *  - If you already define SYS_CLOCK_HZ in system_config.h, you can
 *    include it and remove this define.
 */
#ifndef SYS_CLOCK_HZ
#define SYS_CLOCK_HZ    (16000000UL)  /* 16 MHz example */
#endif

/* Base addresses for TIMER0..TIMER5 */
static const uint32 g_GptmBaseAddr[GPTM_NUM_TIMERS] =
{
    TIMER0_BASE,
    TIMER1_BASE,
    TIMER2_BASE,
    TIMER3_BASE,
    TIMER4_BASE,
    TIMER5_BASE
};

/* SysCtlPeripheral identifiers for TIMER0..TIMER5 */
static const uint32 g_GptmPeriphId[GPTM_NUM_TIMERS] =
{
    SYSCTL_PERIPH_TIMER0,
    SYSCTL_PERIPH_TIMER1,
    SYSCTL_PERIPH_TIMER2,
    SYSCTL_PERIPH_TIMER3,
    SYSCTL_PERIPH_TIMER4,
    SYSCTL_PERIPH_TIMER5
};

/* NVIC interrupt numbers for TIMERxA timeouts */
static const uint32 g_GptmIntNumber[GPTM_NUM_TIMERS] =
{
    INT_TIMER0A,
    INT_TIMER1A,
    INT_TIMER2A,
    INT_TIMER3A,
    INT_TIMER4A,
    INT_TIMER5A
};

/* Forward declarations of ISR handlers (one per GPTM channel) */
static void Gptm_Timer0A_Handler(void);
static void Gptm_Timer1A_Handler(void);
static void Gptm_Timer2A_Handler(void);
static void Gptm_Timer3A_Handler(void);
static void Gptm_Timer4A_Handler(void);
static void Gptm_Timer5A_Handler(void);

/* Array of callback pointers per timer channel */
static Gptm_CallbackType g_GptmCallbacks[GPTM_NUM_TIMERS] = {0};

/*====================================================================
 *                        Local Helper Functions
 *===================================================================*/

/**
 * @brief Convert milliseconds to timer ticks.
 *
 * Timers are configured to run from the system clock directly.
 */
static uint32 Gptm_ConvertMsToTicks(uint32_t durationMs)
{
    /* ticks = (SYS_CLOCK_HZ / 1000) * ms */
    uint64 ticks = ((uint64)SYS_CLOCK_HZ * (uint64 ) durationMs) / 1000ULL;

    /* In 32-bit mode, max ticks is 0xFFFFFFFF. Caller must avoid overflow. */
    if (ticks > 0xFFFFFFFFULL)
    {
        ticks = 0xFFFFFFFFULL;
    }

    return (uint32)ticks;
}

/**
 * @brief Register handler for a timer channel.
 *
 * Uses TimerIntRegister to associate a C function with TimerA interrupt.
 */
static void Gptm_RegisterHandler(Gptm_TimerIdType timerId)
{
    switch (timerId)
    {
    case GPTM_TIMER0:
        TimerIntRegister(TIMER0_BASE, TIMER_A, Gptm_Timer0A_Handler);
        break;
    case GPTM_TIMER1:
        TimerIntRegister(TIMER1_BASE, TIMER_A, Gptm_Timer1A_Handler);
        break;
    case GPTM_TIMER2:
        TimerIntRegister(TIMER2_BASE, TIMER_A, Gptm_Timer2A_Handler);
        break;
    case GPTM_TIMER3:
        TimerIntRegister(TIMER3_BASE, TIMER_A, Gptm_Timer3A_Handler);
        break;
    case GPTM_TIMER4:
        TimerIntRegister(TIMER4_BASE, TIMER_A, Gptm_Timer4A_Handler);
        break;
    case GPTM_TIMER5:
        TimerIntRegister(TIMER5_BASE, TIMER_A, Gptm_Timer5A_Handler);
        break;
    default:
        /* Do nothing for invalid ID */
        break;
    }
}

/*====================================================================
 *                        Public API Functions
 *===================================================================*/

void Gptm_Init(void)
{
    uint8_t i;

    /* Enable clock and basic configuration for the timers you intend to use. */
    for (i = 0; i < GPTM_NUM_TIMERS; i++)
    {
        /* You can skip some timers here if you don't use them. */
        SysCtlPeripheralEnable(g_GptmPeriphId[i]);
        while (!SysCtlPeripheralReady(g_GptmPeriphId[i]))
        {
            /* wait until ready */
        }

        /* Configure as 32-bit timer; default to periodic (will be reconfigured later) */
        TimerDisable(g_GptmBaseAddr[i], TIMER_A);
        TimerConfigure(g_GptmBaseAddr[i], TIMER_CFG_PERIODIC);

        /* Clear any pending interrupts */
        TimerIntClear(g_GptmBaseAddr[i], TIMER_TIMA_TIMEOUT);

        /* Register ISR handler and enable NVIC interrupt */
        Gptm_RegisterHandler((Gptm_TimerIdType)i);
        IntEnable(g_GptmIntNumber[i]);

        /* Disable timer interrupt for now (will enable in StartTimer) */
        TimerIntDisable(g_GptmBaseAddr[i], TIMER_TIMA_TIMEOUT);

        g_GptmCallbacks[i] = (Gptm_CallbackType)0;
    }
}

void Gptm_StartTimerMs(Gptm_TimerIdType timerId,
                       uint32 durationMs,
                       Gptm_TimerModeType mode,
                       Gptm_CallbackType callback)
{
    if (timerId >= GPTM_NUM_TIMERS)
    {
        return;
    }

    uint32 base = g_GptmBaseAddr[timerId];
    uint32 ticks = Gptm_ConvertMsToTicks(durationMs);

    /* Stop timer before reconfiguring */
    TimerDisable(base, TIMER_A);

    /* Select mode: one-shot or periodic */
    if (mode == GPTM_MODE_ONE_SHOT)
    {
        TimerConfigure(base, TIMER_CFG_ONE_SHOT);
    }
    else
    {
        TimerConfigure(base, TIMER_CFG_PERIODIC);
    }

    /* Load timeout value */
    TimerLoadSet(base, TIMER_A, ticks);

    /* Store callback (can be NULL) */
    g_GptmCallbacks[timerId] = callback;

    /* Clear and enable interrupt */
    TimerIntClear(base, TIMER_TIMA_TIMEOUT);
    TimerIntEnable(base, TIMER_TIMA_TIMEOUT);

    /* Enable timer */
    TimerEnable(base, TIMER_A);
}

void Gptm_StopTimer(Gptm_TimerIdType timerId)
{
    if (timerId >= GPTM_NUM_TIMERS)
    {
        return;
    }

    uint32 base = g_GptmBaseAddr[timerId];

    TimerDisable(base, TIMER_A);
    TimerIntDisable(base, TIMER_TIMA_TIMEOUT);
    TimerIntClear(base, TIMER_TIMA_TIMEOUT);

    g_GptmCallbacks[timerId] = (Gptm_CallbackType)0;
}

void Gptm_DelayMs(uint32 durationMs)
{
    /*
     * Blocking delay using GPTM_TIMER0 in one-shot mode.
     * If you prefer another timer, change GPTM_TIMER0 to another ID.
     */
    Gptm_TimerIdType timerId = GPTM_TIMER0;
    uint32 base = g_GptmBaseAddr[timerId];
    uint32 ticks = Gptm_ConvertMsToTicks(durationMs);

    /* Disable and configure as one-shot */
    TimerDisable(base, TIMER_A);
    TimerConfigure(base, TIMER_CFG_ONE_SHOT);
    TimerLoadSet(base, TIMER_A, ticks);

    /* Clear interrupt flag (we will poll it) */
    TimerIntClear(base, TIMER_TIMA_TIMEOUT);

    /* Enable timer (no NVIC interrupt used in this blocking function) */
    TimerEnable(base, TIMER_A);

    /* Busy-wait until timeout flag is set */
    while ((TimerIntStatus(base, false) & TIMER_TIMA_TIMEOUT) == 0U)
    {
        /* spin */
    }

    /* Clear flag and stop timer */
    TimerIntClear(base, TIMER_TIMA_TIMEOUT);
    TimerDisable(base, TIMER_A);
}

/*====================================================================
 *                           ISR Handlers
 *===================================================================*/

/*
 * Each handler:
 *  - Clears the interrupt flag.
 *  - Calls the registered callback (if not NULL).
 */

static void Gptm_Timer0A_CommonHandler(Gptm_TimerIdType timerId)
{
    uint32 base = g_GptmBaseAddr[timerId];

    /* Clear interrupt flag */
    TimerIntClear(base, TIMER_TIMA_TIMEOUT);

    /* Call callback if available */
    if (g_GptmCallbacks[timerId] != (Gptm_CallbackType)0)
    {
        g_GptmCallbacks[timerId]();
    }
}

static void Gptm_Timer0A_Handler(void)
{
    Gptm_Timer0A_CommonHandler(GPTM_TIMER0);
}

static void Gptm_Timer1A_Handler(void)
{
    Gptm_Timer0A_CommonHandler(GPTM_TIMER1);
}

static void Gptm_Timer2A_Handler(void)
{
    Gptm_Timer0A_CommonHandler(GPTM_TIMER2);
}

static void Gptm_Timer3A_Handler(void)
{
    Gptm_Timer0A_CommonHandler(GPTM_TIMER3);
}

static void Gptm_Timer4A_Handler(void)
{
    Gptm_Timer0A_CommonHandler(GPTM_TIMER4);
}

static void Gptm_Timer5A_Handler(void)
{
    Gptm_Timer0A_CommonHandler(GPTM_TIMER5);
}
