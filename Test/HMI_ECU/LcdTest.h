#include "tm4c123gh6pm.h"
#include "HMI_ECU/keypad.h"
#include "HMI_ECU/lcd.h"
#include "HMI_ECU/timer.h"

int main(void)
{
    char key;

    Timer_Init();
    LCD_Init();
    Keypad_Init();

    LCD_SendCommand(LCD_CLEAR);
    LCD_SetCursor(0, 0);
    LCD_WriteString("Keypad Test");

    LCD_SetCursor(1, 0);
    LCD_WriteString("Key: ");

    while (1)
    {
        key = Keypad_GetKey();

        if (key != 0)
        {
            LCD_SetCursor(1, 5);
            LCD_WriteChar(key);
        }
    }
}
