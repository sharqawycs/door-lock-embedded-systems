// Timer1 delay API
#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

/**
 * @brief Initialize Timer1 for delay operations
 */
void Timer_Init(void);

/**
 * @brief Blocking delay in milliseconds
 */
void DelayMs(uint32_t ms);

#endif /* TIMER_H */
