
#include "../HAL/keypad.h"
#include "../HAL/lcd.h"
#include "password.h"
#include "../MCAL/uart.h"
#include "../HAL/leds.h"
#include "../MCAL/timer.h"
#include "../MCAL/adc.h"
#include <stdint.h>
#include <stdio.h>

/* =====================================================
 * Show Main Menu
 * ===================================================== */
static char show_main_menu(void)
{
    uint8_t page = 0;
    uint16_t delay_counter = 0;
    
    /* Display first page */
    lcd_clear();
    display_message("A: Open Door", 0, 0);
    display_message("B: Change Pass", 1, 0);
    
    while (1)
    {
        /* Check for keypress */
        char k = Keypad_GetKey();
        if (k == 'A' || k == 'B' || k == 'C')
            return k;
        
        /* Switch pages every ~2 seconds */
        delay_counter++;
        if (delay_counter > 20)  /* Approx 2 seconds with small delays */
        {
            delay_counter = 0;
            page = !page;
            lcd_clear();
            
            if (page == 0)
            {
                display_message("A: Open Door", 0, 0);
                display_message("B: Change Pass", 1, 0);
            }
            else
            {
                display_message("C: Set Timeout", 0, 0);
                display_message("Press A, B or C", 1, 0);
            }
        }
        
        DelayMs(100);  /* Small delay for debouncing and page timing */
    }
}

/* =====================================================
 * OPEN DOOR
 * ===================================================== */
static void open_door(void)
{
    char pw[PASSWORD_LENGTH + 1];
    uint8_t attempts = 0;
    uint16_t adc; 
        uint8_t sec; 
        adc= ADC_Read(); 
        sec = ADC_ToSeconds(adc);

    while (attempts < 3)
    {
        lcd_clear();
        display_message("Enter Password:", 0, 0);
        clear_line(1);
        get_password_input_line(pw);

        UART_sendByte(SYS_VERIFY_PASSWORD);
        UART_sendString(pw);
         lcd_clear();
         display_message("Verifying...", 0, 0);
         DelayMs(2000);

        if (UART_receiveByte() == SYS_RESP_SUCCESS)
        {
            lcd_clear();
            display_message("Access Granted!", 0, 0);
            UART_sendByte(SYS_OPEN_DOOR);
            led_green_flash(2);
            
            /* Show door is open */
            lcd_clear();
            display_message("Door is Open", 0, 0);
            display_message("Please wait...", 1, 0);
            
            /* Wait for auto-lock time */
            DelayMs(1000 * ((sec - 1)));
            
            lcd_clear();
            display_message("Closing Door...", 0, 0);
            DelayMs(2000);
            return;
        }

        attempts++;
        lcd_clear();
        display_message("Wrong Password!", 0, 0);
        char buf[16];
        snprintf(buf, sizeof(buf), "Attempts: %d/3", attempts);
        display_message(buf, 1, 0);
        led_red_flash(1);
        DelayMs(1500);
    }

    UART_sendByte(SYS_TRIGGER_ALARM);
    lcd_clear();
    display_message("SYSTEM LOCKED!", 0, 0);
    display_message("Try Again Later", 1, 0);
    led_red_flash(5);
    DelayMs(3000);
}

/* =====================================================
 * CHANGE PASSWORD
 * ===================================================== */
static void change_password(void)
{
    char old_pw[PASSWORD_LENGTH + 1];
    uint8_t attempts = 0;

    while (attempts < 3)
    {
        lcd_clear();
        display_message("Current Pass:", 0, 0);
        clear_line(1);
        get_password_input_line(old_pw);

        UART_sendByte(SYS_VERIFY_PASSWORD);
        DelayMs(100);
        UART_sendString(old_pw);
        
        DelayMs(200);
        if (UART_receiveByte() == SYS_RESP_SUCCESS)
        {
            /* Password correct, proceed to set new password */
            char new_pw[PASSWORD_LENGTH + 1];
            while (!setup_password(new_pw));

            UART_sendByte(SYS_SAVE_PASSWORD);
            DelayMs(100);
            UART_sendString(new_pw);
            DelayMs(500);
            if (UART_receiveByte() == SYS_RESP_SUCCESS)
            {
                lcd_clear();
                display_message("Password Saved!", 0, 0);
                display_message("Successfully", 1, 0);
                led_green_flash(2);
            }
            else
            {
                lcd_clear();
                display_message("Save Failed!", 0, 0);
                display_message("Try Again", 1, 0);
                led_red_flash(3);
            }

            DelayMs(1500);
            return;
        }

        attempts++;
        lcd_clear();
        display_message("Wrong Password!", 0, 0);
        char buf[16];
        snprintf(buf, sizeof(buf), "Attempts: %d/3", attempts);
        display_message(buf, 1, 0);
        led_red_flash(1);
        DelayMs(1500);
    }

    /* 3 failed attempts */
    UART_sendByte(SYS_TRIGGER_ALARM);
    DelayMs(1000);
    lcd_clear();
    display_message("Access Denied!", 0, 0);
    display_message("Try Again Later", 1, 0);
    led_red_flash(5);
    DelayMs(3000);
}

/* =====================================================
 * SET AUTO LOCK TIME
 * ===================================================== */
static void set_timeout(void)
{
    char pw[PASSWORD_LENGTH + 1];
    uint8_t attempts = 0;
    
    /* Require password first - 3 attempts */
    while (attempts < 3)
    {
        lcd_clear();
        display_message("Enter Password:", 0, 0);
        clear_line(1);
        get_password_input_line(pw);

        UART_sendByte(SYS_VERIFY_PASSWORD);
        DelayMs(100);
        UART_sendString(pw);
        
        DelayMs(200);
        if (UART_receiveByte() == SYS_RESP_SUCCESS)
        {
            /* Password correct, proceed to adjust timeout */
            lcd_clear();
            display_message("Adjust Time:", 0, 0);

            while (1)
            {
                uint16_t adc; 
                uint8_t sec; 
                adc= ADC_Read(); 
                sec = ADC_ToSeconds(adc);
                char buf[16];

                lcd_set_cursor(1, 0);
                snprintf(buf, sizeof(buf), "%2us  Press D", sec);
                lcd_print_str(buf);

                char k = Keypad_GetKey();
                if (k == 'D')
                {
                    UART_sendByte(SYS_SET_AUTO_LOCK_TIME);
                    DelayMs(100);
                    UART_sendByte(sec);
                    DelayMs(300);
                    if (UART_receiveByte() == SYS_RESP_SUCCESS)
                    {
                        lcd_clear();
                        display_message("Time Saved!", 0, 0);
                        snprintf(buf, sizeof(buf), "Timeout: %2us", sec);
                        display_message(buf, 1, 0);
                        led_green_flash(1);
                    }
                    else
                    {
                        lcd_clear();
                        display_message("Save Failed!", 0, 0);
                        display_message("Try Again", 1, 0);
                        led_red_flash(2);
                    }

                    DelayMs(1500);
                    return;
                }

                DelayMs(150);
            }
        }

        attempts++;
        lcd_clear();
        display_message("Wrong Password!", 0, 0);
        char buf[16];
        snprintf(buf, sizeof(buf), "Attempts: %d/3", attempts);
        display_message(buf, 1, 0);
        led_red_flash(1);
        DelayMs(1500);
    }
    
    /* 3 failed attempts */
    UART_sendByte(SYS_TRIGGER_ALARM);
    DelayMs(1000);
    lcd_clear();
    display_message("Access Denied!", 0, 0);
    display_message("Try Again Later", 1, 0);
    led_red_flash(5);
    DelayMs(3000);
}

/* =====================================================
 * MAIN
 * ===================================================== */
int main(void)
{
    /* -------- Init hardware -------- */
    Timer_Init();
    Keypad_Init();
    UART_init();      // UART WITHOUT FIFO
    ADC_Init();
    init_leds();

    lcd_init();
    lcd_clear();

    /* -------- Welcome Screen -------- */
    display_message("  Welcome <3", 0, 0);
    display_message("  By Team 23", 1, 0);
    DelayMs(2000);

    /* -------- Check first use -------- */
    UART_sendByte(SYS_CHECK_PASSWORD_EXISTS);
    DelayMs(500);
    if (UART_receiveByte() == 'N')
    {
        lcd_clear();
        display_message("First Time Setup", 0, 0);
        DelayMs(1000);
        char pw[PASSWORD_LENGTH + 1];
        while (!setup_password(pw));

        UART_sendByte(SYS_SAVE_PASSWORD);
        UART_sendString(pw);
        DelayMs(500);
        if (UART_receiveByte() == SYS_RESP_SUCCESS)
        {
            led_green_flash(1);
            DelayMs(300);
        }
        else
        {
            lcd_clear();
            display_message("Setup Failed!", 0, 0);
            led_red_flash(3);
            while(1);
        }
    }

    /* -------- Login -------- */
    else if(UART_receiveByte() != SYS_PASSWORD_EXISTS)
    {
      lcd_clear();
      display_message("Connection Error", 0, 0);
      while(1);
    }

    /* -------- Main Loop -------- */
    while (1)
    {
        char option = show_main_menu();

        if (option == 'A')
            open_door();
        else if (option == 'B')
            change_password();
        else if (option == 'C')
            set_timeout();
    }
    
}
