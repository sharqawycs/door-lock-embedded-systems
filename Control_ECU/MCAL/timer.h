// Timer1 delay API
#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

/* Timer Configuration Constants */
#define TIMER_CFG_32BIT         0x00U    /* 32-bit timer configuration */
#define TIMER_TAMR_ONE_SHOT     0x01U    /* One-shot timer mode */
#define TIMER_ICR_TATOCINT      0x01U    /* Timer A timeout interrupt clear */
#define TIMER_CTL_TAEN          0x01U    /* Timer A enable */
#define TIMER_RIS_TATORIS       0x01U    /* Timer A timeout raw interrupt status */
#define TIMER_RCGC_TIMER1       0x02U    /* Timer 1 clock gating control */

/**
 * @brief Initialize Timer1 for delay operations
 */
void Timer_Init(void);

/**
 * @brief Blocking delay in milliseconds
 */
void DelayMs(uint32_t ms);

#endif /* TIMER_H */
