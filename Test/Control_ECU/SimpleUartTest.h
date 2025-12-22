#include <stdio.h>
#include <stdint.h>
#include "../tm4c123gh6pm.h"

/* Use printf - IAR will route it to UART automatically */

int main(void)
{
    uint32_t counter = 0;
    
    printf("\n\n========================================\n");
    printf("  TM4C123 UART TEST - IT'S ALIVE!\n");
    printf("========================================\n");
    printf("If you see this, UART is working!\n");
    printf("Using printf() for output\n");
    printf("========================================\n\n");
    
    printf("Starting counter test...\n\n");
    
    while (1)
    {
        printf("Counter: %lu\n", counter);
        counter++;
        
        /* Simple delay */
        for (volatile uint32_t i = 0; i < 2000000; i++);
    }
}
