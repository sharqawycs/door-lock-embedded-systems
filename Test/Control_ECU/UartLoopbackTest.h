#include <stdio.h>
#include "../tm4c123gh6pm.h"
#include "Control_ECU/uart0.h"
#include "Control_ECU/uart.h"

/* Simple delay */
void SimpleDelay(uint32_t count)
{
    volatile uint32_t i;
    for (i = 0; i < count; i++);
}

int main(void)
{
    char sent_char, received_char;
    const char *test_string = "UART1 OK!";
    uint8_t i;
    uint8_t pass = 0, fail = 0;

    /* Initialize UARTs */
    UART0_Init();  // For PC terminal (USB)
    UART_Init();   // For testing (PB0/PB1)

    /* Banner */
    UART0_SendString("\r\n");
    UART0_SendString("===============================================\r\n");
    UART0_SendString("     UART1 LOOPBACK TEST (Single Device)      \r\n");
    UART0_SendString("===============================================\r\n");
    UART0_SendString("\r\n** HARDWARE SETUP **\r\n");
    UART0_SendString("Connect: PB0 (UART1 RX) <-> PB1 (UART1 TX)\r\n");
    UART0_SendString("   Pin location: J1 connector\r\n");
    UART0_SendString("   PB0 = J1 pin 3\r\n");
    UART0_SendString("   PB1 = J1 pin 4\r\n");
    UART0_SendString("===============================================\r\n\r\n");

    SimpleDelay(1000000);

    /* TEST 1: Single Character */
    UART0_SendString("[TEST 1] Single Character Echo\r\n");
    UART0_SendString("---------------------------------------\r\n");
    
    sent_char = 'T';
    UART0_SendString("Sending: '");
    UART0_SendChar(sent_char);
    UART0_SendString("' via UART1 TX (PB1)\r\n");
    
    UART_SendChar(sent_char);
    SimpleDelay(100000);
    
    if (UART_IsDataAvailable())
    {
        received_char = UART_ReadChar();
        UART0_SendString("Received: '");
        UART0_SendChar(received_char);
        UART0_SendString("' via UART1 RX (PB0)\r\n");
        
        if (received_char == sent_char)
        {
            UART0_SendString("Result: PASS ✓\r\n\r\n");
            pass++;
        }
        else
        {
            UART0_SendString("Result: FAIL ✗ (Mismatch)\r\n\r\n");
            fail++;
        }
    }
    else
    {
        UART0_SendString("Result: FAIL ✗ (No data)\r\n\r\n");
        fail++;
    }

    SimpleDelay(500000);

    /* TEST 2: String Transfer */
    UART0_SendString("[TEST 2] String Transfer\r\n");
    UART0_SendString("---------------------------------------\r\n");
    UART0_SendString("Sending: \"");
    UART0_SendString(test_string);
    UART0_SendString("\"\r\n");
    
    // Send string
    i = 0;
    while (test_string[i] != '\0')
    {
        UART_SendChar(test_string[i]);
        SimpleDelay(50000);
        i++;
    }
    
    SimpleDelay(200000);
    
    // Receive and verify
    UART0_SendString("Received: \"");
    uint8_t match = 1;
    uint8_t count = 0;
    
    i = 0;
    while (test_string[i] != '\0')
    {
        if (UART_IsDataAvailable())
        {
            received_char = UART_ReadChar();
            UART0_SendChar(received_char);
            count++;
            
            if (received_char != test_string[i])
                match = 0;
        }
        else
        {
            match = 0;
            break;
        }
        i++;
        SimpleDelay(10000);
    }
    
    UART0_SendString("\"\r\n");
    
    if (match && count == i)
    {
        UART0_SendString("Result: PASS ✓ (All characters matched)\r\n\r\n");
        pass++;
    }
    else
    {
        UART0_SendString("Result: FAIL ✗\r\n\r\n");
        fail++;
    }

    SimpleDelay(500000);

    /* TEST 3: Number Sequence */
    UART0_SendString("[TEST 3] Number Sequence (0-9)\r\n");
    UART0_SendString("---------------------------------------\r\n");
    
    uint8_t test_ok = 1;
    for (i = 0; i < 10; i++)
    {
        UART_SendChar('0' + i);
        SimpleDelay(50000);
    }
    
    SimpleDelay(100000);
    
    UART0_SendString("Sent: 0123456789\r\n");
    UART0_SendString("Received: ");
    
    for (i = 0; i < 10; i++)
    {
        if (UART_IsDataAvailable())
        {
            received_char = UART_ReadChar();
            UART0_SendChar(received_char);
            
            if (received_char != ('0' + i))
                test_ok = 0;
        }
        else
        {
            test_ok = 0;
            break;
        }
        SimpleDelay(10000);
    }
    
    UART0_SendString("\r\n");
    
    if (test_ok && i == 10)
    {
        UART0_SendString("Result: PASS ✓\r\n\r\n");
        pass++;
    }
    else
    {
        UART0_SendString("Result: FAIL ✗\r\n\r\n");
        fail++;
    }

    /* Summary */
    UART0_SendString("\r\n===============================================\r\n");
    UART0_SendString("              TEST SUMMARY                     \r\n");
    UART0_SendString("===============================================\r\n");
    UART0_SendString("Total: 3 tests\r\n");
    UART0_SendString("Passed: ");
    UART0_SendChar('0' + pass);
    UART0_SendString("\r\nFailed: ");
    UART0_SendChar('0' + fail);
    UART0_SendString("\r\n\r\n");
    
    if (fail == 0)
    {
        UART0_SendString("*** ALL TESTS PASSED! ***\r\n");
        UART0_SendString("UART1 hardware is working correctly.\r\n");
    }
    else
    {
        UART0_SendString("*** TESTS FAILED ***\r\n");
        UART0_SendString("Check jumper wire: PB0 <-> PB1\r\n");
    }
    
    UART0_SendString("===============================================\r\n");

    while (1);
}
