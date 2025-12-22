/*****************************************************************************
 * File: test_eeprom.h
 * Description: Test EEPROM using REAL Control_ECU drivers
 *****************************************************************************/

#include "../Control_ECU/MCAL/tm4c123gh6pm.h"
#include "../Control_ECU/MCAL/timer.h"
#include "../Control_ECU/MCAL/uart.h"
#include "../Control_ECU/MCAL/eeprom.h"

int main(void)
{
    uint8_t testPassword[5] = {1, 2, 3, 4, 5};
    uint8_t readPassword[5];
    uint8_t testTimeout = 30;
    uint8_t readTimeout;
    
    Timer_Init();
    UART_init();
    EEPROM_Init();
    
    UART_sendString("\r\n=== EEPROM Test ===\r\n");
    
    /* Save password */
    UART_sendString("Saving password: 12345\r\n");
    EEPROM_SavePassword(testPassword);
    DelayMs(100);
    
    /* Read password */
    EEPROM_GetPassword(readPassword);
    UART_sendString("Read password: ");
    for (int i = 0; i < 5; i++)
    {
        UART_sendByte('0' + readPassword[i]);
    }
    UART_sendString("\r\n");
    
    /* Save timeout */
    UART_sendString("Saving timeout: 30\r\n");
    EEPROM_SaveTimeout(testTimeout);
    DelayMs(100);
    
    /* Read timeout */
    readTimeout = EEPROM_GetTimeout();
    UART_sendString("Read timeout: ");
    UART_sendByte('0' + (readTimeout / 10));
    UART_sendByte('0' + (readTimeout % 10));
    UART_sendString("\r\n");
    
    UART_sendString("=== Test Complete ===\r\n");
    
    while (1)
    {
        /* Test complete */
    }
}
