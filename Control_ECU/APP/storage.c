#include "storage.h"
#include "../MCAL/eeprom.h"

/* =====================================================
 * EEPROM layout
 * ===================================================== */
#define EEPROM_FLAG_BLOCK      0
#define EEPROM_FLAG_OFFSET     0

#define EEPROM_PW_BLOCK        0
#define EEPROM_PW_OFFSET       1

#define EEPROM_TIMEOUT_BLOCK   0
#define EEPROM_TIMEOUT_OFFSET  3

#define PASSWORD_FLAG          0xA5
#define DEFAULT_TIMEOUT        10
#define MAX_PW_LEN             5

/* =====================================================
 * Storage Functions
 * ===================================================== */
void Storage_Init(void)
{
    EEPROM_Init();
    // EEPROM_MassErase();
}

uint8_t Storage_PasswordExists(void)
{
    uint32_t flag;
    EEPROM_ReadWord(EEPROM_FLAG_BLOCK, EEPROM_FLAG_OFFSET, &flag);
    return (flag == PASSWORD_FLAG);
}

void Storage_SavePassword(const uint8_t *pw, uint8_t pw_len)
{
    uint8_t pw_buf[8] = {0};
    uint8_t copy_len;
    uint8_t i;
    
    /* Validate input pointer */
    if (pw == NULL)
    {
        return;
    }
    
    /* Limit copy length to buffer size and input length */
    copy_len = (pw_len < MAX_PW_LEN) ? pw_len : MAX_PW_LEN;
    
    /* Copy password with bounds checking */
    for (i = 0U; i < copy_len; i++)
    {
        pw_buf[i] = pw[i];
    }
    
    /* Ensure remaining bytes are zero */
    pw_buf[5] = 0U;
    pw_buf[6] = 0U;
    pw_buf[7] = 0U;
    
    EEPROM_WriteBuffer(EEPROM_PW_BLOCK, EEPROM_PW_OFFSET, pw_buf, 8U);
    EEPROM_WriteWord(EEPROM_FLAG_BLOCK, EEPROM_FLAG_OFFSET, PASSWORD_FLAG);
}

uint8_t Storage_VerifyPassword(uint8_t *pw)
{
    uint8_t stored_pw[8];
    EEPROM_ReadBuffer(EEPROM_PW_BLOCK, EEPROM_PW_OFFSET, stored_pw, 8);

    for (uint8_t i = 0; i < MAX_PW_LEN; i++)
    {
        if (pw[i] != stored_pw[i])
            return 0;
    }
    return 1;
}

uint8_t Storage_LoadTimeout(void)
{
    uint32_t tmp;
    uint8_t timeout = DEFAULT_TIMEOUT;
    
    if (EEPROM_ReadWord(EEPROM_TIMEOUT_BLOCK, EEPROM_TIMEOUT_OFFSET, &tmp) == EEPROM_SUCCESS)
    {
        timeout = (uint8_t)tmp;
        if (timeout < 5 || timeout > 30)
            timeout = DEFAULT_TIMEOUT;
    }
    
    return timeout;
}

void Storage_SaveTimeout(uint8_t timeout)
{
    /* Clamp to valid range */
    if (timeout < 5) timeout = 5;
    else if (timeout > 30) timeout = 30;
    
    EEPROM_WriteWord(EEPROM_TIMEOUT_BLOCK, EEPROM_TIMEOUT_OFFSET, timeout);
}
