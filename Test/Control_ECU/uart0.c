#include "../tm4c123gh6pm.h"
#include "uart0.h"

/* UART0 uses PA0 (RX) and PA1 (TX) */
void UART0_Init(void)
{
    volatile uint32_t delay;
    
    /* Enable UART0 and Port A clock */
    SYSCTL_RCGCUART_R |= (1 << 0);    // UART0
    SYSCTL_RCGCGPIO_R |= (1 << 0);    // Port A
    
    /* Wait for clocks to stabilize */
    delay = SYSCTL_RCGCUART_R;
    delay = SYSCTL_RCGCUART_R;
    delay = SYSCTL_RCGCUART_R;
    
    /* Disable UART0 during configuration */
    UART0_CTL_R &= ~UART_CTL_UARTEN;
    
    /* Set baud rate: 9600 @ 16MHz */
    /* BRD = 16,000,000 / (16 * 9600) = 104.1666 */
    UART0_IBRD_R = 104;      // Integer part
    UART0_FBRD_R = 11;       // Fractional part: int(0.1666 * 64 + 0.5)
    
    /* 8-N-1 configuration */
    UART0_LCRH_R = UART_LCRH_WLEN_8 | UART_LCRH_FEN;  // Enable FIFOs
    
    /* Clear all interrupts */
    UART0_ICR_R = 0x7FF;
    
    /* Configure PA0 (RX) and PA1 (TX) */
    GPIO_PORTA_AFSEL_R |= 0x03;       // Enable alternate function on PA0, PA1
    GPIO_PORTA_PCTL_R &= ~0xFF;       // Clear PCTL for PA0, PA1
    GPIO_PORTA_PCTL_R |= 0x11;        // Set UART function
    GPIO_PORTA_DEN_R |= 0x03;         // Digital enable PA0, PA1
    GPIO_PORTA_AMSEL_R &= ~0x03;      // Disable analog on PA0, PA1
    
    /* Enable UART0, TX, and RX */
    UART0_CTL_R = UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;
    
    /* Additional delay after enabling */
    for (delay = 0; delay < 1000; delay++);
}

char UART0_ReadChar(void)
{
    /* Wait until RX FIFO is not empty */
    while (UART0_FR_R & UART_FR_RXFE);
    return (char)(UART0_DR_R & 0xFF);
}

void UART0_SendChar(char c)
{
    /* Wait until TX FIFO is not full */
    while (UART0_FR_R & UART_FR_TXFF);
    UART0_DR_R = c;
}

void UART0_SendString(const char *str)
{
    while (*str)
    {
        UART0_SendChar(*str);
        str++;
    }
}

uint8_t UART0_IsDataAvailable(void)
{
    return !(UART0_FR_R & UART_FR_RXFE);
}
