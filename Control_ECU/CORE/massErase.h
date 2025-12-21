#include "../CORE/tm4c123gh6pm.h"
#include "../MCAL/eeprom.h"
#include "../MCAL/timer.h"

int main(void)
{
    /* Init Timer (for safety delays if needed) */
    Timer_Init();

    /* Init EEPROM module */
    EEPROM_Init();

    /* -------- MASS ERASE EEPROM -------- */
    EEPROM_MassErase();

    /* Optional small delay to ensure completion */
    DelayMs(100);

    /* -------- Done -------- */
    while (1)
    {
        /* Stop here � EEPROM is erased */
    }
}
