/*****************************************************************************
 * File: PotentiometerTest.h
 * Description: Test for potentiometer (ADC) with LCD display
 * Hardware: Potentiometer on PE3 (AIN0)
 * Display: Shows raw ADC value and converted seconds (5-30s range)
 *****************************************************************************/

#include <stdio.h>
#include "tm4c123gh6pm.h"
#include "HMI_ECU/adc.h"
#include "HMI_ECU/timer.h"
#include "HMI_ECU/lcd.h"
#include "HMI_ECU/leds.h"

int main(void)
{
    uint16_t adc_value;
    uint8_t seconds;
    char buffer[16];
    uint16_t last_adc = 0;
    
    /* Initialize hardware */
    Timer_Init();
    init_leds();
    ADC_Init();
    lcd_init();
    lcd_clear();
    
    /* Welcome message */
    display_message("Potentiometer", 0, 0);
    display_message("Test", 1, 0);
    led_green_flash(3);
    DelayMs(2000);
    
    /* Main display */
    lcd_clear();
    display_message("ADC:           ", 0, 0);
    display_message("Time:      sec", 1, 0);
    
    while (1)
    {
        /* Read ADC value */
        adc_value = ADC_Read();
        seconds = ADC_ToSeconds(adc_value);
        
        /* Update display only if value changed significantly */
        if (adc_value > last_adc + 10 || adc_value < last_adc - 10)
        {
            /* Display raw ADC value (0-4095) */
            lcd_set_cursor(0, 5);
            sprintf(buffer, "%4d", adc_value);
            lcd_print_str(buffer);
            
            /* Display converted seconds (5-30) */
            lcd_set_cursor(1, 6);
            sprintf(buffer, "%2d", seconds);
            lcd_print_str(buffer);
            
            /* Flash LED to show update */
            led_green_flash(1);
            
            last_adc = adc_value;
        }
        
        DelayMs(100);
    }
}
