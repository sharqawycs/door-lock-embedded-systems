#include "eeprom.h"
#include <string.h>
#include "std_types.h"

/*******************************************************************************
 *                            Initialization Flag                               *
 *******************************************************************************/

bool HAL_EEPROM_IsInitialized(void)
{
    uint8 flag = 0xFFU;

    if (EEPROM_ReadByte((uint16)EEPROM_INIT_FLAG_ADDR, &flag) != EEPROM_OK)
        return false;

    return (flag == EEPROM_SYSTEM_INITIALIZED);
}

EEPROM_Status HAL_EEPROM_SetInitializedFlag(void)
{
    return EEPROM_WriteByte(EEPROM_INIT_FLAG_ADDR, EEPROM_SYSTEM_INITIALIZED);
}

/*******************************************************************************
 *                                Password                                      *
 *******************************************************************************/

EEPROM_Status HAL_EEPROM_SavePassword(const uint8 *password)
{
    if (password == NULL)
        return EEPROM_ERROR;

    /* Write 5 bytes to the reserved password area */
    return EEPROM_WriteBlock((uint16)EEPROM_PASSWORD_ADDR, password,(uint16) EEPROM_PASSWORD_LEN);
}

EEPROM_Status HAL_EEPROM_GetPassword(uint8 *password)
{
    if (password == NULL)
        return EEPROM_ERROR;

    EEPROM_Status st = EEPROM_ReadBlock((uint16)EEPROM_PASSWORD_ADDR, password, (uint16)EEPROM_PASSWORD_LEN);
    if (st != EEPROM_OK)
    {
        /* If read failed, fill password buffer with 0xFF to indicate invalid */
        for (uint32 i = 0; i < EEPROM_PASSWORD_LEN; ++i)
            password[i] = 0xFFU;
    }
    return st;
}

/*******************************************************************************
 *                                 Timeout                                      *
 *******************************************************************************/

EEPROM_Status HAL_EEPROM_SaveTimeout(uint8 timeout)
{
    /* Enforce allowed range: 5..30 seconds */
    if (timeout < EEPROM_TIMEOUT_MIN || timeout > EEPROM_TIMEOUT_MAX)
        return EEPROM_ERROR;

    return EEPROM_WriteByte(EEPROM_TIMEOUT_ADDR, timeout);
}

uint8 HAL_EEPROM_GetTimeout(void)
{
    uint8 timeout = EEPROM_TIMEOUT_DEFAULT;

    if (EEPROM_ReadByte(EEPROM_TIMEOUT_ADDR, &timeout) != EEPROM_OK)
    {
        /* return default if read fails */
        return EEPROM_TIMEOUT_DEFAULT;
    }

    /* Validate stored value */
    if (timeout < EEPROM_TIMEOUT_MIN || timeout > EEPROM_TIMEOUT_MAX)
        return EEPROM_TIMEOUT_DEFAULT;

    return timeout;
}
