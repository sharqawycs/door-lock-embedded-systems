#include "uart.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>

void UART_init(void)
{
    /* Enable clocks */
    SYSCTL_RCGCUART_R |= (1 << 1);   // uart
    SYSCTL_RCGCGPIO_R |= (1 << 1);   // GPIOB
    while ((SYSCTL_PRGPIO_R & (1 << 1)) == 0);

    /* Disable UART */
    UART_CTL_R &= ~UART_CTL_UARTEN;

    /* Baud rate: 9600
     * BRD = 16e6 / (16 * 9600) = 104.166
     */
    UART_IBRD_R = 104;
    UART_FBRD_R = 11;

    /* 8-bit, no parity, 1 stop bit, FIFO Off */
    UART_LCRH_R = UART_LCRH_WLEN_8 ;

    /* Enable UART, TX, RX */
    UART_CTL_R = UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;

    /* GPIO configuration PB0, PB1 */
    GPIO_PORTB_AFSEL_R |= 0x03;
    GPIO_PORTB_PCTL_R  = (GPIO_PORTB_PCTL_R & ~0xFF) | 0x11;
    GPIO_PORTB_DEN_R  |= 0x03;
    GPIO_PORTB_AMSEL_R &= ~0x03;
}

/* =====================================================
 * Send single byte (blocking)
 * ===================================================== */
void UART_sendByte(uint8_t data)
{
    while (UART_FR_R & UART_FR_TXFF);   // TX FIFO full
    UART_DR_R = data;
}

/* =====================================================
 * Receive single byte (blocking)
 * ===================================================== */
uint8_t UART_receiveByte(void)
{
    //while (UART_FR_R & UART_FR_RXFE);   // RX FIFO empty
    return (uint8_t)(UART_DR_R & 0xFF);
}

/* =====================================================
 * Send null-terminated string
 * Appends '\0' for sync
 * ===================================================== */
void UART_sendString(const char *str)
{
    while (*str)
        UART_sendByte((uint8_t)*str++);

    UART_sendByte('\0');
}

/* =====================================================
 * Receive string until '\0'
 * ===================================================== */
void UART_receiveString(char *buffer, uint8_t maxLen)
{
    uint8_t i = 0;
    uint8_t c;

    do
    {
        c = UART_receiveByte();

        if (c != '\0' && i < (maxLen - 1))
            buffer[i++] = (char)c;

    } while (c != '\0');

    buffer[i] = '\0';
}

/* =====================================================
 * Non-blocking data check
 * ===================================================== */
uint8_t UART_dataAvailable(void)
{
    return ((UART_FR_R & UART_FR_RXFE) == 0);
}

