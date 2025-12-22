/*****************************************************************************
 * File: HMI_AllTests.h
 * Description: Comprehensive test suite for HMI_ECU peripherals
 * Hardware: TM4C123GH6PM (HMI_ECU)
 * Tests: Keypad, LCD, LEDs, Password entry
 *****************************************************************************/

#include "tm4c123gh6pm.h"
#include "HMI_ECU/timer.h"
#include "HMI_ECU/keypad.h"
#include "HMI_ECU/lcd.h"
#include "HMI_ECU/leds.h"
#include <stdio.h>

void Test_LEDs(void);
void Test_LCD(void);
void Test_Keypad(void);
void Test_KeypadLCD(void);
void Test_PasswordEntry(void);

/*****************************************************************************
 * LED Tests
 *****************************************************************************/
void Test_LEDs(void)
{
    lcd_clear();
    display_message("LED Test", 0, 0);
    
    /* Test Red LED */
    display_message("Red LED", 1, 0);
    led_red_flash(3);
    DelayMs(500);
    
    /* Test Green LED */
    display_message("Green LED   ", 1, 0);
    led_green_flash(3);
    DelayMs(500);
    
    /* Blink pattern */
    display_message("Blink Pattern", 1, 0);
    for (int i = 0; i < 3; i++)
    {
        led_red_flash(1);
        DelayMs(200);
        led_green_flash(1);
        DelayMs(200);
    }
}

/*****************************************************************************
 * LCD Tests
 *****************************************************************************/
void Test_LCD(void)
{
    /* Test 1: Simple text */
    lcd_clear();
    display_message("LCD Test", 0, 0);
    display_message("Line 2 OK", 1, 0);
    DelayMs(2000);
    
    /* Test 2: Clear and rewrite */
    lcd_clear();
    display_message("Door Lock Sys", 0, 0);
    display_message("Ready!", 1, 0);
    DelayMs(2000);
    
    /* Test 3: Counter */
    for (int i = 0; i < 10; i++)
    {
        lcd_clear();
        display_message("Count: ", 0, 0);
        lcd_set_cursor(0, 7);
        lcd_print_char('0' + i);
        DelayMs(500);
    }
    
    /* Test 4: Special characters */
    lcd_clear();
    display_message("!@#$%^&*()", 0, 0);
    display_message("0123456789", 1, 0);
    DelayMs(2000);
}

/*****************************************************************************
 * Keypad Tests
 *****************************************************************************/
void Test_Keypad(void)
{
    char key;
    int keyCount = 0;
    
    lcd_clear();
    display_message("Keypad Test", 0, 0);
    display_message("Press any key", 1, 0);
    
    /* Wait for 10 key presses or 30 seconds */
    int timeout = 0;
    while (keyCount < 10 && timeout < 300)
    {
        key = Keypad_GetKey();
        
        if (key != 0)
        {
            keyCount++;
            lcd_set_cursor(1, 0);
            lcd_print_str("Key: ");
            lcd_print_char(key);
            lcd_print_str(" (");
            lcd_print_char('0' + keyCount);
            lcd_print_str(")   ");
            
            /* Flash green LED */
            led_green_flash(1);
            
            /* Wait for key release */
            while (Keypad_GetKey() != 0)
            {
                DelayMs(10);
            }
        }
        
        DelayMs(100);
        timeout++;
    }
    
    lcd_clear();
    display_message("Keypad Test", 0, 0);
    display_message("Complete!", 1, 0);
    DelayMs(2000);
}

/*****************************************************************************
 * Keypad + LCD Integration Test
 *****************************************************************************/
void Test_KeypadLCD(void)
{
    char key;
    char buffer[17] = "                ";  // 16 spaces + null
    int pos = 0;
    
    lcd_clear();
    display_message("Type on keypad:", 0, 0);
    lcd_set_cursor(1, 0);
    
    /* Collect characters */
    int timeout = 0;
    while (pos < 16 && timeout < 300)  // 30 seconds timeout
    {
        key = Keypad_GetKey();
        
        if (key != 0)
        {
            if (key == '#')  // # = clear
            {
                pos = 0;
                for (int i = 0; i < 16; i++) buffer[i] = ' ';
                lcd_set_cursor(1, 0);
                lcd_print_str(buffer);
                lcd_set_cursor(1, 0);
            }
            else if (key == '*')  // * = backspace
            {
                if (pos > 0)
                {
                    pos--;
                    buffer[pos] = ' ';
                    lcd_set_cursor(1, pos);
                    lcd_print_char(' ');
                    lcd_set_cursor(1, pos);
                }
            }
            else  // Regular key
            {
                buffer[pos] = key;
                lcd_set_cursor(1, pos);
                lcd_print_char(key);
                pos++;
            }
            
            /* Wait for key release */
            while (Keypad_GetKey() != 0)
            {
                DelayMs(10);
            }
        }
        
        DelayMs(100);
        timeout++;
    }
    
    DelayMs(2000);
}

/*****************************************************************************
 * Password Entry Simulation
 *****************************************************************************/
void Test_PasswordEntry(void)
{
    char password[6] = "     ";  // 5 digits + null
    int pos = 0;
    char key;
    
    lcd_clear();
    display_message("Enter Password:", 0, 0);
    display_message("_____", 1, 0);
    
    /* Collect 5 digits */
    while (pos < 5)
    {
        key = Keypad_GetKey();
        
        if (key != 0)
        {
            if (key >= '0' && key <= '9')  // Only accept digits
            {
                password[pos] = key;
                
                /* Display asterisk */
                lcd_set_cursor(1, pos);
                lcd_print_char('*');
                
                pos++;
                
                /* Beep with LED */
                led_red_flash(1);
            }
            else if (key == '*' && pos > 0)  // Backspace
            {
                pos--;
                password[pos] = ' ';
                lcd_set_cursor(1, pos);
                lcd_print_char('_');
            }
            
            /* Wait for key release */
            while (Keypad_GetKey() != 0)
            {
                DelayMs(10);
            }
        }
        
        DelayMs(10);
    }
    
    /* Password entered */
    DelayMs(500);
    lcd_clear();
    display_message("Password:", 0, 0);
    display_message(password, 1, 0);
    
    /* Success indication */
    led_green_flash(5);
    DelayMs(2000);
}

/*****************************************************************************
 * Main Function
 *****************************************************************************/
int main(void)
{
    /* Initialize peripherals */
    Timer_Init();
    init_leds();
    lcd_init();
    lcd_clear();
    Keypad_Init();
    
    /* Welcome message */
    display_message("HMI_ECU Tests", 0, 0);
    display_message("Starting...", 1, 0);
    led_green_flash(3);
    DelayMs(2000);
    
    /* Run tests */
    Test_LEDs();
    DelayMs(1000);
    
    Test_LCD();
    DelayMs(1000);
    
    Test_Keypad();
    DelayMs(1000);
    
    Test_KeypadLCD();
    DelayMs(1000);
    
    Test_PasswordEntry();
    
    /* Complete */
    lcd_clear();
    display_message("All Tests", 0, 0);
    display_message("Complete!", 1, 0);
    
    /* Blink all LEDs */
    for (int i = 0; i < 5; i++)
    {
        led_red_flash(1);
        led_green_flash(1);
        DelayMs(200);
    }
    
    while (1)
    {
        /* Tests complete */
    }
}
