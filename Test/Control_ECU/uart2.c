#include "../tm4c123gh6pm.h"
#include "uart2.h"

/* UART2 uses PD6 (RX) and PD7 (TX) */
void UART2_Init(void)
{
    volatile uint32_t delay;
    
    /* Enable UART2 and Port D clock */
    SYSCTL_RCGCUART_R |= (1 << 2);    // UART2
    SYSCTL_RCGCGPIO_R |= (1 << 3);    // Port D
    
    /* Wait for clocks to stabilize */
    delay = SYSCTL_RCGCUART_R;
    delay = SYSCTL_RCGCUART_R;
    delay = SYSCTL_RCGCUART_R;
    
    /* Disable UART2 during configuration */
    UART2_CTL_R &= ~UART_CTL_UARTEN;
    
    /* 115200 baud @ 16MHz (same as UART1) */
    UART2_IBRD_R = 8;
    UART2_FBRD_R = 44;
    
    /* 8-N-1 configuration */
    UART2_LCRH_R = UART_LCRH_WLEN_8 | UART_LCRH_FEN;  // Enable FIFOs
    
    /* Clear all interrupts */
    UART2_ICR_R = 0x7FF;
    
    /* Configure PD6 (RX) and PD7 (TX) */
    GPIO_PORTD_AFSEL_R |= 0xC0;       // Enable alternate function on PD6, PD7
    GPIO_PORTD_PCTL_R &= ~0xFF000000; // Clear PCTL for PD6, PD7
    GPIO_PORTD_PCTL_R |= 0x11000000;  // Set UART function
    GPIO_PORTD_DEN_R |= 0xC0;         // Digital enable PD6, PD7
    GPIO_PORTD_AMSEL_R &= ~0xC0;      // Disable analog on PD6, PD7
    
    /* Enable UART2, TX, and RX */
    UART2_CTL_R = UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;
    
    /* Additional delay after enabling */
    for (delay = 0; delay < 1000; delay++);
}

char UART2_ReadChar(void)
{
    /* Wait until RX FIFO is not empty */
    while (UART2_FR_R & UART_FR_RXFE);
    return (char)(UART2_DR_R & 0xFF);
}

void UART2_SendChar(char c)
{
    /* Wait until TX FIFO is not full */
    while (UART2_FR_R & UART_FR_TXFF);
    UART2_DR_R = c;
}

void UART2_SendString(const char *str)
{
    while (*str)
    {
        UART2_SendChar(*str);
        str++;
    }
}

uint8_t UART2_IsDataAvailable(void)
{
    return !(UART2_FR_R & UART_FR_RXFE);
}
