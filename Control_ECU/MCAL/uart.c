#include "uart.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>

void UART_init(void)
{
    /* Enable clocks for UART1 and GPIO Port B using TI defines */
    SYSCTL_RCGCUART_R |= SYSCTL_RCGCUART_R1;    /* Enable UART1 clock */
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1;    /* Enable GPIO Port B clock */
    
    /* Wait for GPIO Port B to be ready */
    while ((SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R1) == 0);

    /* Disable UART1 during configuration */
    UART_CTL_R &= ~UART_CTL_UARTEN;

    /* Configure baud rate: 115200 bps with 16MHz system clock
     * BRD = SYSTEM_CLOCK_HZ / (16 * UART_BAUD_RATE) = 16000000 / (16 * 115200) = 8.68
     * IBRD = 8, FBRD = int(0.68 * 64 + 0.5) = 44
     */
    UART_IBRD_R = UART_IBRD_115200;
    UART_FBRD_R = UART_FBRD_115200;

    /* Configure line control: 8-bit data, no parity, 1 stop bit, FIFOs disabled */
    UART_LCRH_R = UART_LCRH_WLEN_8;

    /* Enable UART1, transmitter, and receiver */
    UART_CTL_R = UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;

    /* Configure GPIO Port B pins PB0 (U1RX) and PB1 (U1TX) for UART alternate function */
    GPIO_PORTB_AFSEL_R |= 0x03;                     /* Enable alternate function on PB0, PB1 */
    GPIO_PORTB_PCTL_R = (GPIO_PORTB_PCTL_R & 0xFFFFFF00) | 0x00000011;  /* Configure PB0/PB1 as U1RX/U1TX */
    GPIO_PORTB_DEN_R |= 0x03;                       /* Digital enable PB0, PB1 */
    GPIO_PORTB_AMSEL_R &= ~0x03;                    /* Disable analog on PB0, PB1 */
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
    uint32_t data;
    
    while ((UART_FR_R & UART_FR_RXFE) != 0U)
    {
        /* Wait for data to be available */
    }
    
    data = UART_DR_R;
    return (uint8_t)(data & 0xFFU);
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

