/*****************************************************************************
 * File: test_uart.h
 * Description: Test UART using REAL Control_ECU UART driver
 *****************************************************************************/

#include "../Control_ECU/MCAL/tm4c123gh6pm.h"
#include "../Control_ECU/MCAL/timer.h"
#include "../Control_ECU/MCAL/uart.h"

int main(void)
{
    Timer_Init();
    UART_init();
    
    UART_sendString("UART Test Started\r\n");
    UART_sendString("====================\r\n");
    
    uint8_t counter = 0;
    
    while (1)
    {
        /* Send test message */
        UART_sendString("Test ");
        UART_sendByte('0' + (counter / 10));
        UART_sendByte('0' + (counter % 10));
        UART_sendString("\r\n");
        
        counter++;
        if (counter >= 100) counter = 0;
        
        DelayMs(1000);
    }
}
