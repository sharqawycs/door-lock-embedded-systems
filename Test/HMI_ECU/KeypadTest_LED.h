#include "tm4c123gh6pm.h"
#include "HMI_ECU/keypad.h"
#include "HMI_ECU/leds.h"
#include "systick.h"

int main(void)
{
    char key;
    
    SysTick_Init(16000, SYSTICK_NOINT);
    Keypad_Init();
    init_leds();
    
    /* Flash both LEDs = test started */
    led_red_flash(2);
    led_green_flash(2);
    
    while (1)
    {
        key = Keypad_GetKey();
        
        if (key != 0)
        {
            /* Key pressed! Flash LED based on key */
            if (key >= '0' && key <= '9')
            {
                /* Number key = Green flashes */
                led_green_flash(1);
            }
            else if (key == '*' || key == '#')
            {
                /* Special key = Red flashes */
                led_red_flash(1);
            }
            else
            {
                /* A/B/C/D = Both flash */
                led_red_flash(1);
                led_green_flash(1);
            }
        }
        
        DelayMs(50);  // Small delay to avoid too fast scanning
    }
}
