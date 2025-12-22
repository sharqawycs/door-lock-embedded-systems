#ifndef UART_H_
#define UART_H_

#include <stdint.h>

/* ===== UART Configuration Constants =====
 * Note: Bit field defines like SYSCTL_RCGCUART_R1, SYSCTL_RCGCGPIO_R1, etc.
 * are already defined in tm4c123gh6pm.h
 */
#define UART_BAUD_RATE          9600
#define SYSTEM_CLOCK_HZ         16000000

/* Calculated baud rate divisors for 16MHz clock, 9600 baud
 * BRD = SYSTEM_CLOCK_HZ / (16 * UART_BAUD_RATE) = 104.166
 */
#define UART_IBRD_9600          104     /* Integer part */
#define UART_FBRD_9600          11      /* Fractional part: int(0.166 * 64 + 0.5) */

/* ===== Protocol Commands ===== */
#define SYS_CHECK_PASSWORD_EXISTS   'P'
#define SYS_PASSWORD_EXISTS         'E'
#define SYS_NO_PASSWORD_EXISTS      'N'
#define SYS_SAVE_PASSWORD           'S'
#define SYS_VERIFY_PASSWORD         'V'
#define SYS_OPEN_DOOR               'D'
#define SYS_SET_AUTO_LOCK_TIME      'L'
#define SYS_TRIGGER_ALARM           'A'

#define SYS_RESP_SUCCESS            'T'
#define SYS_RESP_FAILURE            'F'


void UART_init(void);

void UART_sendByte(uint8_t data);
uint8_t UART_receiveByte(void);

void UART_sendString(const char *str);
void UART_receiveString(char *buffer, uint8_t maxLen);
uint8_t UART_dataAvailable(void);

#endif
