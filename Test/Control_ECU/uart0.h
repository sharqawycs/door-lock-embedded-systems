#ifndef UART0_H_
#define UART0_H_

#include <stdint.h>

/* Initialize UART0 (PA0=RX, PA1=TX) at 9600 baud */
void UART0_Init(void);

/* Read one character from UART0 (blocking) */
char UART0_ReadChar(void);

/* Send one character to UART0 */
void UART0_SendChar(char c);

/* Send a null-terminated string to UART0 */
void UART0_SendString(const char *str);

/* Check if data is available in RX FIFO (non-blocking) */
uint8_t UART0_IsDataAvailable(void);

#endif /* UART0_H_ */
