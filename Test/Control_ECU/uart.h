#ifndef UART_H_
#define UART_H_

#include <stdint.h>

void UART_Init(void);
void UART_EnableRxInterrupt(void);
char UART_ReadChar(void);
void UART_SendChar(char c);
void UART_SendString(const char *str);
uint8_t UART_IsDataAvailable(void);

#endif
