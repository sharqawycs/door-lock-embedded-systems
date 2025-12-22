#include "../HAL/keypad.h"
#include "../HAL/lcd.h"
#include "password.h"
#include "../MCAL/uart.h"
#include "../HAL/leds.h"
#include "../MCAL/timer.h"
#include "../MCAL/adc.h"
#include "ui.h"
#include "door_operations.h"
#include <stdint.h>
#include <stdio.h>

/* =====================================================
 * MAIN
 * ===================================================== */
int main(void)
{
    /* -------- Init hardware -------- */
    Timer_Init();
    Keypad_Init();
    UART_init();
    ADC_Init();
    init_leds();
    lcd_init();
    lcd_clear();

    /* -------- Welcome Screen -------- */
    UI_ShowWelcome();

    /* -------- Check first use -------- */
    UART_sendByte(SYS_CHECK_PASSWORD_EXISTS);
    DelayMs(500);
    
    if (UART_receiveByte() == 'N')
    {
        /* First time setup */
        char pw[PASSWORD_LENGTH + 1];
        while (!UI_FirstTimeSetup(pw));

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
            
            for(;;)  /* System halt - setup failed */
            {
                /* Infinite loop - no recovery possible */
            }
        }
    }
    else if (UART_receiveByte() != SYS_PASSWORD_EXISTS)
    {
        UI_ConnectionError();
    }

    /* -------- Main Loop -------- */
    for(;;)  /* Main application loop */
    {
        char option = UI_ShowMainMenu();

        if (option == 'A')
            DoorOp_OpenDoor();
        else if (option == 'B')
            DoorOp_ChangePassword();
        else if (option == 'C')
            DoorOp_SetTimeout();
    }
}
