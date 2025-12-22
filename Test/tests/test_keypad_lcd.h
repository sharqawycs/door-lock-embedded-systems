/*****************************************************************************
 * File: test_keypad_lcd.h
 * Description: Test keypad and LCD using REAL HMI_ECU drivers
 *****************************************************************************/

#include "../HMI_ECU/MCAL/tm4c123gh6pm.h"
#include "../HMI_ECU/MCAL/timer.h"
#include "../HMI_ECU/HAL/keypad.h"
#include "../HMI_ECU/HAL/lcd.h"

int main(void)
{
    char key;
    
    Timer_Init();
    Keypad_Init();
    LCD_Init();
    
    LCD_SendCommand(LCD_CLEAR);
    LCD_GoToRowColumn(0, 0);
    LCD_DisplayString("Press any key:");
    
    while (1)
    {
        key = Keypad_GetKey();
        
        if (key != 0)
        {
            /* Display key on LCD */
            LCD_GoToRowColumn(1, 0);
            LCD_DisplayString("Key: ");
            LCD_DisplayChar(key);
            LCD_DisplayString("   ");
            
            /* Wait for key release */
            while (Keypad_GetKey() != 0)
            {
                DelayMs(10);
            }
        }
        
        DelayMs(50);
    }
}
