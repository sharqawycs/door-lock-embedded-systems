#include "ui.h"
#include "../HAL/keypad.h"
#include "../HAL/lcd.h"
#include "password.h"
#include "../HAL/leds.h"
#include "../MCAL/timer.h"

/* =====================================================
 * Show Main Menu
 * ===================================================== */
char UI_ShowMainMenu(void)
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
 * First Time Setup
 * ===================================================== */
uint8_t UI_FirstTimeSetup(char *pw)
{
    lcd_clear();
    display_message("First Time Setup", 0, 0);
    DelayMs(1000);
    
    return setup_password(pw);
}

/* =====================================================
 * Show Welcome Screen
 * ===================================================== */
void UI_ShowWelcome(void)
{
    display_message("  Welcome <3", 0, 0);
    display_message("  By Team 23", 1, 0);
    DelayMs(2000);
}

/* =====================================================
 * Connection Error
 * ===================================================== */
void UI_ConnectionError(void)
{
    lcd_clear();
    display_message("Connection Error", 0, 0);
    while(1);
}
