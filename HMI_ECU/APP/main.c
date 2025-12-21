
#include "../CORE/tm4c123gh6pm.h"
#include "../HAL/keypad.h"
#include "../HAl/i2c_lcd.h"
#include "../CORE/password.h"
#include "../MCAL/uart1.h"
#include "../HAL/leds.h"
#include "../MCAL/systick.h"
#include "../HAL/adc.h"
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

        UART1_sendByte(CMD_VERIFY_PW);
        for (uint8_t i = 0; i < PASSWORD_LENGTH; i++)
            UART1_sendByte(pw[i]);
         lcd_clear();
         display_message("Verifying...", 0, 0);
         DelayMs(2000);

        if (UART1_receiveByte() == RESP_OK)
        {
            lcd_clear();
            display_message("Access Granted!", 0, 0);
            display_message("Opening Door...", 1, 0);
            UART1_sendByte(CMD_OPEN_DOOR);
            led_green_flash(7);
            DelayMs(1000*(sec-5));
            lcd_clear();
            display_message("Door Closed", 0, 0);
            DelayMs(1000);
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

    UART1_sendByte(CMD_BUZZER);
    DelayMs(1000);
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

        UART1_sendByte(CMD_VERIFY_PW);
        DelayMs(100);
        for (uint8_t i = 0; i < PASSWORD_LENGTH; i++)
            UART1_sendByte(old_pw[i]);
        
        DelayMs(200);
        if (UART1_receiveByte() == RESP_OK)
        {
            /* Password correct, proceed to set new password */
            char new_pw[PASSWORD_LENGTH + 1];
            while (!setup_password(new_pw));

            UART1_sendByte(CMD_SAVE_PW);
            DelayMs(100);
            for (uint8_t i = 0; i < PASSWORD_LENGTH; i++)
                UART1_sendByte(new_pw[i]);
            DelayMs(500);
            if (UART1_receiveByte() == RESP_OK)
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
    UART1_sendByte(CMD_BUZZER);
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

        UART1_sendByte(CMD_VERIFY_PW);
        DelayMs(100);
        for (uint8_t i = 0; i < PASSWORD_LENGTH; i++)
            UART1_sendByte(pw[i]);
        
        DelayMs(200);
        if (UART1_receiveByte() == RESP_OK)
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
                    UART1_sendByte(CMD_SET_TIMEOUT);
                    DelayMs(100);
                    UART1_sendByte(sec);
                    DelayMs(300);
                    if (UART1_receiveByte() == RESP_OK)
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
    UART1_sendByte(CMD_BUZZER);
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
    SysTick_Init(16000, SYSTICK_NOINT);
    Keypad_Init();
    I2C0_Init();
    UART1_init();      // UART WITHOUT FIFO
    ADC_Init();
    init_leds();

    lcd_init(0x27);
    lcd_clear();

    /* -------- Check first use -------- */
    lcd_clear();
    display_message("Initializing...", 0, 0);
    UART1_sendByte(CMD_REQ_STATUS);
    DelayMs(500);
    if (UART1_receiveByte() == 'N')
    {
        lcd_clear();
        display_message("First Time Setup", 0, 0);
        DelayMs(1000);
        char pw[PASSWORD_LENGTH + 1];
        while (!setup_password(pw));

        UART1_sendByte(CMD_SAVE_PW);
        for (uint8_t i = 0; i < PASSWORD_LENGTH; i++)
            UART1_sendByte(pw[i]);
         DelayMs(500);
        if (UART1_receiveByte() == RESP_OK)
        {
            lcd_clear();
            display_message("Setup Complete!", 0, 0);
            display_message("Welcome!", 1, 0);
            led_green_flash(2);
        }
        else
        {
            lcd_clear();
            display_message("Setup Failed!", 0, 0);
            display_message("Restart System", 1, 0);
            led_red_flash(3);
        }

        DelayMs(1500);
    }

    /* -------- Login -------- */
    else if(UART1_receiveByte() != 'Y')
    {
      lcd_clear();
      display_message("Connection Error", 0, 0);
      display_message("Check Ctrl ECU", 1, 0);
      while(1);
    }
    lcd_clear();
    display_message("System Ready!", 0, 0);
    display_message("Press Any Key", 1, 0);
    DelayMs(1500);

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
