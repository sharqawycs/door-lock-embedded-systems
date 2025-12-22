#include <stdio.h>
#include "../tm4c123gh6pm.h"
#include "Control_ECU/uart.h"
#include "Control_ECU/uart2.h"
#include "../HMI_ECU/dio.h"

/* LED on PF1 (Red) and PF3 (Green) for visual feedback */
#define LED_PORT    PORTF
#define RED_LED     PIN1
#define GREEN_LED   PIN3

/* Delay function */
void SimpleDelay(uint32_t count)
{
    volatile uint32_t i;
    for (i = 0; i < count; i++);
}

/* Unlock and initialize LEDs */
void LED_Init(void)
{
    volatile uint32_t delay;
    
    /* Enable Port F clock */
    SYSCTL_RCGCGPIO_R |= 0x20;
    delay = SYSCTL_RCGCGPIO_R;
    delay = SYSCTL_RCGCGPIO_R;
    
    /* Unlock PF0 (not needed for PF1, PF3 but good practice) */
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R = 0x1F;
    GPIO_PORTF_LOCK_R = 0;
    
    /* Initialize LEDs as outputs */
    DIO_Init(LED_PORT, RED_LED, OUTPUT);
    DIO_Init(LED_PORT, GREEN_LED, OUTPUT);
    
    /* Turn off both LEDs */
    DIO_WritePin(LED_PORT, RED_LED, LOW);
    DIO_WritePin(LED_PORT, GREEN_LED, LOW);
}

void LED_Red(void)
{
    DIO_WritePin(LED_PORT, RED_LED, HIGH);
    DIO_WritePin(LED_PORT, GREEN_LED, LOW);
}

void LED_Green(void)
{
    DIO_WritePin(LED_PORT, RED_LED, LOW);
    DIO_WritePin(LED_PORT, GREEN_LED, HIGH);
}

void LED_Off(void)
{
    DIO_WritePin(LED_PORT, RED_LED, LOW);
    DIO_WritePin(LED_PORT, GREEN_LED, LOW);
}

void LED_Blink(uint8_t color, uint8_t times)
{
    for (uint8_t i = 0; i < times; i++)
    {
        if (color == 0)
            LED_Red();
        else
            LED_Green();
        SimpleDelay(200000);
        LED_Off();
        SimpleDelay(200000);
    }
}

int main(void)
{
    char sent_char, received_char;
    const char *test_message = "TEST";
    uint8_t i;
    uint8_t pass_count = 0;
    uint8_t fail_count = 0;

    /* Initialize */
    LED_Init();
    LED_Off();
    SimpleDelay(500000);
    
    /* Show we're alive - both LEDs on */
    DIO_WritePin(LED_PORT, RED_LED, HIGH);
    DIO_WritePin(LED_PORT, GREEN_LED, HIGH);
    SimpleDelay(1000000);
    LED_Off();
    SimpleDelay(500000);
    
    /* Initialize UARTs AFTER LED test */
    UART_Init();   // PB0/PB1 (UART1)
    UART2_Init();  // PD6/PD7 (UART2)
    
    /* Blink red 2 times - starting tests */
    LED_Blink(0, 2);
    SimpleDelay(1000000);

    /* ===== TEST 1: Simple loopback - just check if UART1 can send ===== */
    LED_Red();
    SimpleDelay(500000);
    
    /* Send one character */
    sent_char = 'T';
    UART_SendChar(sent_char);
    SimpleDelay(200000);
    
    /* Check if UART2 received anything */
    if (UART2_IsDataAvailable())
    {
        received_char = UART2_ReadChar();
        
        /* Show what we received by blinking */
        LED_Off();
        SimpleDelay(200000);
        
        if (received_char == sent_char)
        {
            /* Correct data - GREEN */
            pass_count++;
            LED_Green();
            SimpleDelay(1000000);
        }
        else
        {
            /* Wrong data - 3 red blinks */
            fail_count++;
            LED_Blink(0, 3);
        }
    }
    else
    {
        /* No data received - 5 red blinks */
        fail_count++;
        LED_Blink(0, 5);
    }

    LED_Off();
    SimpleDelay(2000000);

    /* ===== FINAL RESULT ===== */
    if (pass_count > 0)
    {
        /* At least one test passed - fast green blinks forever */
        while (1)
        {
            LED_Green();
            SimpleDelay(150000);
            LED_Off();
            SimpleDelay(150000);
        }
    }
    else
    {
        /* All failed - slow red blinks forever */
        while (1)
        {
            LED_Red();
            SimpleDelay(500000);
            LED_Off();
            SimpleDelay(500000);
        }
    }
}
