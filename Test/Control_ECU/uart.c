#include "../tm4c123gh6pm.h"
#include "uart.h"

void UART_Init(void)
{
    SYSCTL_RCGCUART_R |= (1 << 1);
    SYSCTL_RCGCGPIO_R |= (1 << 1);

    UART_CTL_R &= ~UART_CTL_UARTEN;

    /* 115200 baud @ 16MHz (same as your uart1.c) */
    UART_IBRD_R = 8;
    UART_FBRD_R = 44;

    UART_LCRH_R = UART_LCRH_WLEN_8;

    UART_ICR_R = 0x7FF;

    UART_CTL_R = UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;

    GPIO_PORTB_AFSEL_R |= 0x03;
    GPIO_PORTB_PCTL_R &= ~0xFF;
    GPIO_PORTB_PCTL_R |=  0x11;
    GPIO_PORTB_DEN_R  |= 0x03;
}

void UART_EnableRxInterrupt(void)
{
    UART_IM_R = 0;
    UART_ICR_R = UART_ICR_RXIC;

    UART_IFLS_R &= ~UART_IFLS_RX_M;
    UART_IFLS_R |=  UART_IFLS_RX1_8;

    UART_IM_R |= UART_IM_RXIM;

    NVIC_PRI1_R &= ~(0x7 << 21);   // highest priority
    NVIC_PRI1_R |=  (0x0 << 21);

    NVIC_EN0_R |= (1 << 6);        // uart IRQ
}

char UART_ReadChar(void)
{
    /* Wait until data is available */
    while (UART_FR_R & UART_FR_RXFE);
    return (char)(UART_DR_R & 0xFF);
}

void UART_SendChar(char c)
{
    /* Wait until TX FIFO is not full */
    while (UART_FR_R & UART_FR_TXFF);
    UART_DR_R = c;
}

void UART_SendString(const char *str)
{
    while (*str)
    {
        UART_SendChar(*str);
        str++;
    }
}

uint8_t UART_IsDataAvailable(void)
{
    return !(UART_FR_R & UART_FR_RXFE);
}
