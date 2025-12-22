#include "door_operations.h"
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
 * Helper: Verify Password with Attempts
 * ===================================================== */
static uint8_t verify_password_with_attempts(char *pw, uint8_t max_attempts)
{
    uint8_t attempts = 0;
    
    while (attempts < max_attempts)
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
            return 1;  /* Success */
        }

        attempts++;
        lcd_clear();
        display_message("Wrong Password!", 0, 0);
        char buf[16];
        snprintf(buf, sizeof(buf), "Attempts: %d/%d", attempts, max_attempts);
        display_message(buf, 1, 0);
        led_red_flash(1);
        DelayMs(1500);
    }

    /* Max attempts reached */
    UART_sendByte(SYS_TRIGGER_ALARM);
    lcd_clear();
    display_message("Access Denied!", 0, 0);
    display_message("Try Again Later", 1, 0);
    led_red_flash(5);
    DelayMs(3000);
    
    return 0;  /* Failed */
}

/* =====================================================
 * OPEN DOOR
 * ===================================================== */
void DoorOp_OpenDoor(void)
{
    char pw[PASSWORD_LENGTH + 1];
    
    if (!verify_password_with_attempts(pw, 3))
        return;

    /* Access granted */
    lcd_clear();
    display_message("Access Granted!", 0, 0);
    UART_sendByte(SYS_OPEN_DOOR);
    led_green_flash(2);
    
    /* Get auto-lock time and show door status */
    uint16_t adc = ADC_Read(); 
    uint8_t sec = ADC_ToSeconds(adc);
    
    lcd_clear();
    display_message("Door is Open", 0, 0);
    display_message("Please wait...", 1, 0);
    
    /* Wait for auto-lock time */
    DelayMs(1000 * (sec - 1));
    
    lcd_clear();
    display_message("Closing Door...", 0, 0);
    DelayMs(2000);
}

/* =====================================================
 * CHANGE PASSWORD
 * ===================================================== */
void DoorOp_ChangePassword(void)
{
    char old_pw[PASSWORD_LENGTH + 1];
    
    /* Verify current password */
    if (!verify_password_with_attempts(old_pw, 3))
        return;

    /* Password correct, get new password */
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
}

/* =====================================================
 * SET AUTO LOCK TIME
 * ===================================================== */
void DoorOp_SetTimeout(void)
{
    char pw[PASSWORD_LENGTH + 1];
    
    /* Verify password first */
    if (!verify_password_with_attempts(pw, 3))
        return;

    /* Password correct, adjust timeout */
    lcd_clear();
    display_message("Adjust Time:", 0, 0);

    while (1)
    {
        uint16_t adc = ADC_Read(); 
        uint8_t sec = ADC_ToSeconds(adc);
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
