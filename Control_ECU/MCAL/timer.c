/**
 * @file    timer.c
 * @brief   MCAL - GPTM (General Purpose Timer) driver implementation for TM4C123GH6PM.
 *
 * This module wraps the TM4C123 general purpose timers (Timer0..Timer5)
 * to provide millisecond-based timing functionality using direct register access.
 *
 * Layer: MCAL
 */

#include "timer.h"
#include "../CORE/tm4c123gh6pm.h"
#include <stdint.h>

/*====================================================================
 *                    Configuration & Constants
 *===================================================================*/

/* System clock frequency (16 MHz default for TM4C123) */
#define SYS_CLOCK_HZ    16000000UL

/* Timer register base addresses */
static volatile uint32_t* const TIMER_BASE_ADDR[TIMER_NUM] = {
    (volatile uint32_t*)0x40030000,  /* TIMER0 */
    (volatile uint32_t*)0x40031000,  /* TIMER1 */
    (volatile uint32_t*)0x40032000,  /* TIMER2 */
    (volatile uint32_t*)0x40033000,  /* TIMER3 */
    (volatile uint32_t*)0x40034000,  /* TIMER4 */
    (volatile uint32_t*)0x40035000   /* TIMER5 */
};

/* RCGCTIMER bits for each timer */
static const uint32_t TIMER_RCGC_BIT[TIMER_NUM] = {
    (1U << 0),  /* TIMER0 */
    (1U << 1),  /* TIMER1 */
    (1U << 2),  /* TIMER2 */
    (1U << 3),  /* TIMER3 */
    (1U << 4),  /* TIMER4 */
    (1U << 5)   /* TIMER5 */
};

/* NVIC interrupt numbers for TIMERxA */
static const uint8_t TIMER_IRQ_NUM[TIMER_NUM] = {
    19,  /* TIMER0A */
    21,  /* TIMER1A */
    23,  /* TIMER2A */
    35,  /* TIMER3A */
    70,  /* TIMER4A */
    92   /* TIMER5A */
};

/* Timer register offsets */
#define GPTMCTL_OFFSET      0x00C
#define GPTMCFG_OFFSET      0x000
#define GPTMTAMR_OFFSET     0x004
#define GPTMTAILR_OFFSET    0x028
#define GPTMIMR_OFFSET      0x018
#define GPTMRIS_OFFSET      0x01C
#define GPTMICR_OFFSET      0x024

/* GPTMCTL bits */
#define TAEN_BIT            (1U << 0)

/* GPTMCFG values */
#define CFG_32BIT           0x00000000

/* GPTMTAMR bits and values */
#define TAMR_ONE_SHOT       0x00000001
#define TAMR_PERIODIC       0x00000002

/* GPTMIMR bits */
#define TATOIM_BIT          (1U << 0)

/* GPTMICR bits */
#define TATOCINT_BIT        (1U << 0)

/* Callback storage */
static Timer_CallbackType g_TimerCallbacks[TIMER_NUM] = {0};

/*====================================================================
 *                        Helper Macros
 *===================================================================*/

#define TIMER_REG(base, offset) (*((volatile uint32_t*)((uint32_t)(base) + (offset))))

/*====================================================================
 *                        Forward Declarations
 *===================================================================*/

static void Timer0A_Handler(void);
static void Timer1A_Handler(void);
static void Timer2A_Handler(void);
static void Timer3A_Handler(void);
static void Timer4A_Handler(void);
static void Timer5A_Handler(void);

/*====================================================================
 *                        Helper Functions
 *===================================================================*/

/**
 * @brief Convert milliseconds to timer ticks.
 */
static uint32_t Timer_ConvertMsToTicks(uint32_t durationMs)
{
    /* ticks = (SYS_CLOCK_HZ / 1000) * ms */
    uint64_t ticks = ((uint64_t)SYS_CLOCK_HZ * (uint64_t)durationMs) / 1000ULL;
    
    /* Limit to 32-bit max */
    if (ticks > 0xFFFFFFFFULL)
    {
        ticks = 0xFFFFFFFFULL;
    }
    
    return (uint32_t)ticks;
}

/**
 * @brief Enable NVIC interrupt for a timer.
 */
static void Timer_EnableNVIC(Timer_IdType timerId)
{
    uint8_t irqNum = TIMER_IRQ_NUM[timerId];
    uint32_t regIndex = irqNum / 32;
    uint32_t bitIndex = irqNum % 32;
    
    NVIC_EN0_R |= (1U << bitIndex);  /* Works for IRQ 0-31 */
    if (regIndex == 1)
        NVIC_EN1_R |= (1U << bitIndex);
    else if (regIndex == 2)
        NVIC_EN2_R |= (1U << bitIndex);
    else if (regIndex == 3)
        NVIC_EN3_R |= (1U << bitIndex);
}

/**
 * @brief Common interrupt handler.
 */
static void Timer_CommonHandler(Timer_IdType timerId)
{
    volatile uint32_t* base = TIMER_BASE_ADDR[timerId];
    
    /* Clear interrupt flag */
    TIMER_REG(base, GPTMICR_OFFSET) = TATOCINT_BIT;
    
    /* Call callback if registered */
    if (g_TimerCallbacks[timerId] != (Timer_CallbackType)0)
    {
        g_TimerCallbacks[timerId]();
    }
}

/*====================================================================
 *                        Public API Functions
 *===================================================================*/

void Timer_Init(void)
{
    uint8_t i;
    
    /* Enable clock for all timers */
    for (i = 0; i < TIMER_NUM; i++)
    {
        SYSCTL_RCGCTIMER_R |= TIMER_RCGC_BIT[i];
        
        /* Wait for timer to be ready */
        while ((SYSCTL_PRTIMER_R & TIMER_RCGC_BIT[i]) == 0);
        
        /* Disable timer during configuration */
        volatile uint32_t* base = TIMER_BASE_ADDR[i];
        TIMER_REG(base, GPTMCTL_OFFSET) = 0;
        
        /* Configure as 32-bit timer */
        TIMER_REG(base, GPTMCFG_OFFSET) = CFG_32BIT;
        
        /* Default to periodic mode */
        TIMER_REG(base, GPTMTAMR_OFFSET) = TAMR_PERIODIC;
        
        /* Clear any pending interrupts */
        TIMER_REG(base, GPTMICR_OFFSET) = TATOCINT_BIT;
        
        /* Disable interrupts for now */
        TIMER_REG(base, GPTMIMR_OFFSET) = 0;
        
        /* Enable NVIC interrupt */
        Timer_EnableNVIC((Timer_IdType)i);
        
        /* Clear callback */
        g_TimerCallbacks[i] = (Timer_CallbackType)0;
    }
}

void Timer_StartMs(Timer_IdType timerId,
                   uint32_t durationMs,
                   Timer_ModeType mode,
                   Timer_CallbackType callback)
{
    if (timerId >= TIMER_NUM)
    {
        return;
    }
    
    volatile uint32_t* base = TIMER_BASE_ADDR[timerId];
    uint32_t ticks = Timer_ConvertMsToTicks(durationMs);
    
    /* Disable timer during configuration */
    TIMER_REG(base, GPTMCTL_OFFSET) = 0;
    
    /* Configure as 32-bit timer */
    TIMER_REG(base, GPTMCFG_OFFSET) = CFG_32BIT;
    
    /* Set mode: one-shot or periodic */
    if (mode == TIMER_MODE_ONE_SHOT)
    {
        TIMER_REG(base, GPTMTAMR_OFFSET) = TAMR_ONE_SHOT;
    }
    else
    {
        TIMER_REG(base, GPTMTAMR_OFFSET) = TAMR_PERIODIC;
    }
    
    /* Load interval value (counts down from this value) */
    TIMER_REG(base, GPTMTAILR_OFFSET) = ticks - 1;
    
    /* Store callback */
    g_TimerCallbacks[timerId] = callback;
    
    /* Clear and enable interrupt */
    TIMER_REG(base, GPTMICR_OFFSET) = TATOCINT_BIT;
    TIMER_REG(base, GPTMIMR_OFFSET) = TATOIM_BIT;
    
    /* Enable timer */
    TIMER_REG(base, GPTMCTL_OFFSET) = TAEN_BIT;
}

void Timer_Stop(Timer_IdType timerId)
{
    if (timerId >= TIMER_NUM)
    {
        return;
    }
    
    volatile uint32_t* base = TIMER_BASE_ADDR[timerId];
    
    /* Disable timer */
    TIMER_REG(base, GPTMCTL_OFFSET) = 0;
    
    /* Disable interrupts */
    TIMER_REG(base, GPTMIMR_OFFSET) = 0;
    
    /* Clear interrupt flag */
    TIMER_REG(base, GPTMICR_OFFSET) = TATOCINT_BIT;
    
    /* Clear callback */
    g_TimerCallbacks[timerId] = (Timer_CallbackType)0;
}

void DelayMs(uint32_t durationMs)
{
    /* Use TIMER0 for blocking delay */
    Timer_IdType timerId = TIMER_0;
    volatile uint32_t* base = TIMER_BASE_ADDR[timerId];
    uint32_t ticks = Timer_ConvertMsToTicks(durationMs);
    
    /* Disable timer during configuration */
    TIMER_REG(base, GPTMCTL_OFFSET) = 0;
    
    /* Configure as 32-bit timer */
    TIMER_REG(base, GPTMCFG_OFFSET) = CFG_32BIT;
    
    /* Set one-shot mode */
    TIMER_REG(base, GPTMTAMR_OFFSET) = TAMR_ONE_SHOT;
    
    /* Load interval value */
    TIMER_REG(base, GPTMTAILR_OFFSET) = ticks - 1;
    
    /* Clear interrupt flag */
    TIMER_REG(base, GPTMICR_OFFSET) = TATOCINT_BIT;
    
    /* Disable interrupt for polling mode */
    TIMER_REG(base, GPTMIMR_OFFSET) = 0;
    
    /* Enable timer */
    TIMER_REG(base, GPTMCTL_OFFSET) = TAEN_BIT;
    
    /* Poll for timeout */
    while ((TIMER_REG(base, GPTMRIS_OFFSET) & TATOCINT_BIT) == 0)
    {
        /* Busy wait */
    }
    
    /* Clear flag and disable timer */
    TIMER_REG(base, GPTMICR_OFFSET) = TATOCINT_BIT;
    TIMER_REG(base, GPTMCTL_OFFSET) = 0;
}

/*====================================================================
 *                           ISR Handlers
 *===================================================================*/

void Timer0A_Handler(void)
{
    Timer_CommonHandler(TIMER_0);
}

void Timer1A_Handler(void)
{
    Timer_CommonHandler(TIMER_1);
}

void Timer2A_Handler(void)
{
    Timer_CommonHandler(TIMER_2);
}

void Timer3A_Handler(void)
{
    Timer_CommonHandler(TIMER_3);
}

void Timer4A_Handler(void)
{
    Timer_CommonHandler(TIMER_4);
}

void Timer5A_Handler(void)
{
    Timer_CommonHandler(TIMER_5);
}
