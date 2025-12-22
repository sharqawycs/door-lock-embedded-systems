#include "tm4c123gh6pm.h"
#include "HMI_ECU/keypad.h"
#include "HMI_ECU/leds.h"
#include "HMI_ECU/timer.h"
#include <stdio.h>

int main(void)
{
    char key;
    
    Timer_Init();
    Keypad_Init();
    init_leds();
    
    printf("=== KEYPAD TEST ===\n");
    printf("Pins: PC4-7(cols) PA2-5(rows)\n");
    printf("Press any key!\n\n");
    
    while (1)
    {
        key = Keypad_GetKey();
        
        if (key != 0)
        {
            led_red_flash(1);
            printf("KEY: %c\n", key);
        }
        
        DelayMs(10);
    }
}
