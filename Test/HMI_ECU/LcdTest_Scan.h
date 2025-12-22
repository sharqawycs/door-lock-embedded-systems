#include "tm4c123gh6pm.h"
#include "HMI_ECU/i2c_lcd.h"
#include "HMI_ECU/leds.h"
#include "systick.h"

int main(void)
{
    SysTick_Init(16000, SYSTICK_NOINT);
    I2C0_Init();
    init_leds();
    
    DelayMs(1000);
    
    /* Try 0x27 first - Red LED flashes */
    led_red_flash(3);
    lcd_init(0x27);
    lcd_clear();
    lcd_set_cursor(0, 0);
    lcd_print_str("Address: 0x27");
    DelayMs(3000);
    
    /* If you see nothing, it will try 0x3F - Green LED flashes */
    led_green_flash(3);
    lcd_init(0x3F);
    lcd_clear();
    lcd_set_cursor(0, 0);
    lcd_print_str("Address: 0x3F");
    DelayMs(3000);
    
    /* Both LEDs flash together = done */
    led_red_flash(1);
    led_green_flash(1);
    
    lcd_clear();
    lcd_set_cursor(0, 0);
    lcd_print_str("LCD Working!");
    lcd_set_cursor(1, 0);
    lcd_print_str("Check contrast!");
    
    while(1)
    {
        DelayMs(1000);
    }
}
