#ifndef UART2_H_
#define UART2_H_

#include <stdint.h>

/* Initialize UART2 (PD6=RX, PD7=TX) at 9600 baud */
void UART2_Init(void);

/* Read one character from UART2 (blocking) */
char UART2_ReadChar(void);

/* Send one character to UART2 */
void UART2_SendChar(char c);

/* Send a null-terminated string to UART2 */
void UART2_SendString(const char *str);

/* Check if data is available in RX FIFO (non-blocking) */
uint8_t UART2_IsDataAvailable(void);

#endif /* UART2_H_ */
