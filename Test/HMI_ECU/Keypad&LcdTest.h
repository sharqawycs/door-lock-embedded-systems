#include "tm4c123gh6pm.h"
#include "HMI_ECU/keypad.h"
#include "HMI_ECU/lcd.h"
#include "HMI_ECU/timer.h"
#include "HMI_ECU/leds.h"

int main(void)
{
    char key;
    
    /* Initialize hardware */
    Timer_Init();
    init_leds();
    lcd_init();
    lcd_clear();
    Keypad_Init();

    /* Display title */
    display_message("Keypad Test", 0, 0);
    display_message("Key: ", 1, 0);
    
    /* Flash green LED to show ready */
    led_green_flash(3);

    while (1)
    {
        key = Keypad_GetKey();

        if (key != 0)
        {
            /* Display the pressed key */
            lcd_set_cursor(1, 5);
            lcd_print_char(key);
            
            /* Flash red LED when key pressed */
            led_red_flash(1);
        }
        
        DelayMs(100);  /* Debounce delay */
    }
}
