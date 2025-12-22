#include <stdio.h>
#include "../tm4c123gh6pm.h"
#include "Control_ECU/uart.h"
#include "Control_ECU/uart2.h"

/* Delay function */
void SimpleDelay(uint32_t count)
{
    volatile uint32_t i;
    for (i = 0; i < count; i++);
}

/* print hex number */
void PrintHex(uint32_t num)
{
    char hex[] = "0123456789ABCDEF";
    for (int i = 28; i >= 0; i -= 4)
        UART_SendChar(hex[(num >> i) & 0xF]);
}

int main(void)
{
    uint8_t test_num = 0;
    char sent_char, received_char;
    const char *test_message = "Hello UART!";
    uint8_t i;
    uint8_t pass_count = 0;
    uint8_t fail_count = 0;

    /* Initialize UARTs */
    UART_Init();   // PB0/PB1 (UART1) - PC terminal (via USB)
    UART2_Init();  // PD6/PD7 (UART2) - Test target

    /* Startup Banner */
    UART_SendString("\r\n");
    UART_SendString("================================================\r\n");
    UART_SendString("     DUAL UART TEST (Same Device)              \r\n");
    UART_SendString("================================================\r\n");
    UART_SendString("\r\nHardware Setup:\r\n");
    UART_SendString("  - UART1: PB0/PB1 - Terminal (via USB)\r\n");
    UART_SendString("  - UART2: PD6/PD7 - Test target\r\n");
    UART_SendString("\r\n** WIRE CONNECTION REQUIRED **\r\n");
    UART_SendString("  Connect: PB1 (UART1 TX) -> PD6 (UART2 RX)\r\n");
    UART_SendString("  Connect: PD7 (UART2 TX) -> PB0 (UART1 RX)\r\n");
    UART_SendString("================================================\r\n\r\n");

    SimpleDelay(1000000);

    /* ===== TEST 1: Single Character UART1 -> UART2 ===== */
    UART_SendString("[TEST 1] UART1 -> UART2 Single Character\r\n");
    UART_SendString("-----------------------------------------\r\n");
    
    sent_char = 'A';
    UART_SendString("Sending '");
    UART_SendChar(sent_char);
    UART_SendString("' via UART1 TX (PB1) -> UART2 RX (PD6)...\r\n");
    
    UART_SendChar(sent_char);  // Send via UART1
    SimpleDelay(100000);       // Wait for transmission
    
    if (UART2_IsDataAvailable())
    {
        received_char = UART2_ReadChar();  // Read from UART2
        UART_SendString("Received on UART2: '");
        UART_SendChar(received_char);
        UART_SendString("'\r\n");
        
        if (received_char == sent_char)
        {
            UART_SendString("Result: PASS ✓\r\n\r\n");
            pass_count++;
        }
        else
        {
            UART_SendString("Result: FAIL ✗ (Mismatch!)\r\n\r\n");
            fail_count++;
        }
    }
    else
    {
        UART_SendString("Result: FAIL ✗ (No data received)\r\n\r\n");
        fail_count++;
    }

    SimpleDelay(500000);

    /* ===== TEST 2: Bidirectional UART2 -> UART1 ===== */
    UART_SendString("[TEST 2] UART2 -> UART1 Bidirectional\r\n");
    UART_SendString("-----------------------------------------\r\n");
    
    sent_char = 'X';
    UART_SendString("Step 1: UART1 -> UART2 ('");
    UART_SendChar(sent_char);
    UART_SendString("')\r\n");
    
    UART_SendChar(sent_char);  // Send from UART1
    SimpleDelay(100000);
    
    if (UART2_IsDataAvailable())
    {
        received_char = UART2_ReadChar();
        UART_SendString("  Received on UART2: '");
        UART_SendChar(received_char);
        UART_SendString("'\r\n");
        
        // Echo back from UART2 to UART1
        UART_SendString("Step 2: UART2 -> UART1 (echo back)\r\n");
        UART2_SendChar(received_char);
        SimpleDelay(100000);
        
        if (UART_IsDataAvailable())
        {
            char echo_back = UART_ReadChar();
            UART_SendString("  Received back on UART1: '");
            UART_SendChar(echo_back);
            UART_SendString("'\r\n");
            
            if (echo_back == sent_char)
            {
                UART_SendString("Result: PASS ✓ (Full loop successful)\r\n\r\n");
                pass_count++;
            }
            else
            {
                UART_SendString("Result: FAIL ✗ (Echo mismatch)\r\n\r\n");
                fail_count++;
            }
        }
        else
        {
            UART_SendString("Result: FAIL ✗ (No echo back)\r\n\r\n");
            fail_count++;
        }
    }
    else
    {
        UART_SendString("Result: FAIL ✗ (UART2 didn't receive)\r\n\r\n");
        fail_count++;
    }

    SimpleDelay(500000);

    /* ===== TEST 3: String Transfer UART1 -> UART2 ===== */
    UART_SendString("[TEST 3] String Transfer UART1 -> UART2\r\n");
    UART_SendString("-----------------------------------------\r\n");
    UART_SendString("Sending string: \"");
    UART_SendString(test_message);
    UART_SendString("\"\r\n");
    
    // Send string via UART1
    i = 0;
    while (test_message[i] != '\0')
    {
        UART_SendChar(test_message[i]);
        SimpleDelay(50000);
        i++;
    }
    
    SimpleDelay(200000);
    
    UART_SendString("Received on UART2: \"");
    uint8_t received_count = 0;
    uint8_t match = 1;
    
    // Read back from UART2
    i = 0;
    while (test_message[i] != '\0')
    {
        if (UART2_IsDataAvailable())
        {
            received_char = UART2_ReadChar();
            UART_SendChar(received_char);
            received_count++;
            
            if (received_char != test_message[i])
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
    
    UART_SendString("\"\r\n");
    
    if (match && received_count == i)
    {
        UART_SendString("Result: PASS ✓ (All ");
        PrintHex(received_count);
        UART_SendString(" characters matched)\r\n\r\n");
        pass_count++;
    }
    else
    {
        UART_SendString("Result: FAIL ✗\r\n\r\n");
        fail_count++;
    }

    SimpleDelay(500000);

    /* ===== TEST 4: Rapid Stream UART1 -> UART2 ===== */
    UART_SendString("[TEST 4] Rapid Stream UART1 -> UART2\r\n");
    UART_SendString("-----------------------------------------\r\n");
    UART_SendString("Sending 10 digits via UART1...\r\n");
    
    uint8_t test_pass = 1;
    for (i = 0; i < 10; i++)
    {
        sent_char = '0' + i;
        UART_SendChar(sent_char);
        SimpleDelay(10000);
    }
    
    SimpleDelay(200000);
    
    UART_SendString("Received on UART2: ");
    for (i = 0; i < 10; i++)
    {
        if (UART2_IsDataAvailable())
        {
            received_char = UART2_ReadChar();
            UART_SendChar(received_char);
            
            if (received_char != ('0' + i))
                test_pass = 0;
        }
        else
        {
            test_pass = 0;
            break;
        }
        SimpleDelay(10000);
    }
    
    UART_SendString("\r\n");
    
    if (test_pass && i == 10)
    {
        UART_SendString("Result: PASS ✓\r\n\r\n");
        pass_count++;
    }
    else
    {
        UART_SendString("Result: FAIL ✗\r\n\r\n");
        fail_count++;
    }

    /* ===== Final Summary ===== */
    UART_SendString("\r\n================================================\r\n");
    UART_SendString("               TEST SUMMARY                     \r\n");
    UART_SendString("================================================\r\n");
    UART_SendString("Total Tests: 4\r\n");
    UART_SendString("Passed: ");
    UART_SendChar('0' + pass_count);
    UART_SendString("\r\n");
    UART_SendString("Failed: ");
    UART_SendChar('0' + fail_count);
    UART_SendString("\r\n");
    
    if (fail_count == 0)
    {
        UART_SendString("\r\n*** ALL TESTS PASSED! ***\r\n");
    }
    else
    {
        UART_SendString("\r\n*** SOME TESTS FAILED ***\r\n");
        UART_SendString("Check wiring:\r\n");
        UART_SendString("  PB1 (UART1 TX) -> PD6 (UART2 RX)\r\n");
        UART_SendString("  PD7 (UART2 TX) -> PB0 (UART1 RX)\r\n");
    }
    
    UART_SendString("================================================\r\n");

    while (1);  // Stop
}
