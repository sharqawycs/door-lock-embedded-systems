#include <stdio.h>
#include <stdint.h>
#include "../tm4c123gh6pm.h"
#include "Control_ECU/uart.h"
#include "Control_ECU/uart2.h"

void SimpleDelay(uint32_t count)
{
    volatile uint32_t i;
    for (i = 0; i < count; i++);
}

 int main(void)
{
    char sent_char, received_char;
    uint8_t pass = 0, fail = 0;
    
    /* Initialize UARTs */
    UART_Init();   // UART1 on PB0/PB1
    UART2_Init();  // UART2 on PD6/PD7
    
    SimpleDelay(100000);
    
    printf("\n=== UART1 <-> UART2 Test ===\n");
    printf("Wiring: PB1->PD6, PD7->PB0\n\n");
    
    /* ===== TEST 1: Single Character ===== */
    printf("[1] Single Character\n");
    
    sent_char = 'T';
    printf("    Sent: '%c'\n", sent_char);
    
    UART_SendChar(sent_char);
    SimpleDelay(100000);
    
    if (UART2_IsDataAvailable())
    {
        received_char = UART2_ReadChar();
        printf("    Recv: '%c'\n", received_char);
        
        if (received_char == sent_char)
        {
            printf("    Result: PASS\n\n");
            pass++;
        }
        else
        {
            printf("    Result: FAIL\n\n");
            fail++;
        }
    }
    else
    {
        printf("    Recv: (no data)\n");
        printf("    Result: FAIL\n\n");
        fail++;
    }
    
    SimpleDelay(500000);

    /* ===== TEST 2: String Transfer ===== */
    printf("[2] String Transfer\n");
    
    const char *test_str = "HELLO";
    printf("    Sent: \"%s\"\n", test_str);
    
    // Send string via UART1
    for (int i = 0; test_str[i] != '\0'; i++)
    {
        UART_SendChar(test_str[i]);
        SimpleDelay(50000);
    }
    
    SimpleDelay(200000);
    
    // Receive on UART2
    char recv_buf[10] = {0};
    uint8_t match = 1;
    int recv_count = 0;
    
    for (int i = 0; test_str[i] != '\0'; i++)
    {
        if (UART2_IsDataAvailable())
        {
            received_char = UART2_ReadChar();
            recv_buf[recv_count++] = received_char;
            
            if (received_char != test_str[i])
                match = 0;
        }
        else
        {
            match = 0;
            break;
        }
        SimpleDelay(10000);
    }
    
    printf("    Recv: \"%s\"\n", recv_buf);
    
    if (match)
    {
        printf("    Result: PASS\n\n");
        pass++;
    }
    else
    {
        printf("    Result: FAIL\n\n");
        fail++;
    }
    
    /* ===== Summary ===== */
    printf("\nResult: %d/%d passed\n", pass, pass + fail);
    
    if (fail == 0)
        printf("All tests PASSED!\n\n");
    else
        printf("Check wiring!\n\n");
    
    while (1)
    {
        // Done
    }
}
