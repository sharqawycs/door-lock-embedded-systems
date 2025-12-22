#include <stdio.h>
#include "../tm4c123gh6pm.h"
#include "Control_ECU/uart.h"

/* print hex number (simple, no stdlib dependency) */
void UART_PrintHex(uint32_t num)
{
    char hex[] = "0123456789ABCDEF";
    for (int i = 28; i >= 0; i -= 4)
        UART_SendChar(hex[(num >> i) & 0xF]);
}

int main(void)
{
    char c;

    UART_Init();

    /* ================= Test 1: Startup ================= */
    UART_SendString("\r\n============================\r\n");
    UART_SendString("uart REGISTER LEVEL TEST\r\n");
    UART_SendString("============================\r\n");

    /* ================= Test 2: Register Dump ================= */
    UART_SendString("\r\n[TEST 2] uart REGISTERS\r\n");

    UART_SendString("UART_CTL  = 0x");
    UART_PrintHex(UART_CTL_R);
    UART_SendString("\r\n");

    UART_SendString("UART_LCRH = 0x");
    UART_PrintHex(UART_LCRH_R);
    UART_SendString("\r\n");

    UART_SendString("UART_IBRD = 0x");
    UART_PrintHex(UART_IBRD_R);
    UART_SendString("\r\n");

    UART_SendString("UART_FBRD = 0x");
    UART_PrintHex(UART_FBRD_R);
    UART_SendString("\r\n");

    UART_SendString("UART_FR   = 0x");
    UART_PrintHex(UART_FR_R);
    UART_SendString("\r\n");

    /* ================= Test 3: TX Test ================= */
    UART_SendString("\r\n[TEST 3] TX TEST\r\n");
    UART_SendString("Sending numbers: 0 1 2 3 4 5\r\n");
    UART_SendString("Sending chars: A B C * #\r\n");

    /* ================= Test 4: RX Polling ================= */
    UART_SendString("\r\n[TEST 4] RX POLLING TEST\r\n");
    UART_SendString("Send ONE character...\r\n");

    c = UART_ReceiveChar();
    UART_SendString("Received: '");
    UART_SendChar(c);
    UART_SendString("' ASCII=");
    UART_PrintHex(c);
    UART_SendString("\r\n");

    /* ================= Test 5: Echo Loop ================= */
    UART_SendString("\r\n[TEST 5] ECHO MODE\r\n");
    UART_SendString("Type anything, press 'q' to exit\r\n");

    while (1)
    {
        c = UART_ReceiveChar();

        if (c == 'q')
        {
            UART_SendString("\r\nExit echo mode\r\n");
            break;
        }

        UART_SendString("Echo: ");
        UART_SendChar(c);
        UART_SendString("\r\n");
    }

    /* ================= Test 6: FIFO Status ================= */
    UART_SendString("\r\n[TEST 6] FIFO FLAGS\r\n");

    UART_SendString("RXFE = ");
    UART_SendChar((UART_FR_R & UART_FR_RXFE) ? '1' : '0');
    UART_SendString(" (1 = empty)\r\n");

    UART_SendString("TXFF = ");
    UART_SendChar((UART_FR_R & UART_FR_TXFF) ? '1' : '0');
    UART_SendString(" (1 = full)\r\n");

    UART_SendString("\r\nALL TESTS DONE\r\n");

    while (1); // stop here
}
