#include "tm4c123gh6pm.h"
#include "HMI_ECU/lcd.h"
#include "HMI_ECU/leds.h"
#include "HMI_ECU/timer.h"

int main(void)
{
    /* Initialize hardware - same order as real app */
    Timer_Init();
    init_leds();
    lcd_init();
    lcd_clear();
    
    /* Flash green LED to show code is running */
    led_green_flash(3);
    DelayMs(100);
    
    /* Display messages exactly like the real app does */
    display_message("Hello team 23!", 0, 0);
    DelayMs(50);
    display_message("Display works!", 1, 0);
    
    /* Flash green LED to confirm success */
    DelayMs(500);
    led_green_flash(5);
    
    while (1)
    {
        /* Keep blinking to show system is alive */
        DelayMs(2000);
        led_green_flash(1);
    }
}
