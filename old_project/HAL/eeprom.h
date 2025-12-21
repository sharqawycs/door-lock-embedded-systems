#ifndef HAL_EEPROM_H_
#define HAL_EEPROM_H_
#include "std_types.h"
#include <stdint.h>
#include <stdbool.h>
#include "../MCAL/mcal_eeprom.h"

/*******************************************************************************
 *                              Definitions                                    *
 *******************************************************************************/

/* EEPROM Fixed Memory Map (offsets) */
#define EEPROM_INIT_FLAG_ADDR      0x00U
#define EEPROM_PASSWORD_ADDR       0x01U   /* stores 5 bytes at 0x01..0x05 */
#define EEPROM_PASSWORD_LEN        5U
#define EEPROM_TIMEOUT_ADDR        0x06U   /* store 1 byte timeout at 0x06 */

/* Initialization flag value */
#define EEPROM_SYSTEM_INITIALIZED  0x01U
#define EEPROM_SYSTEM_NOT_INIT     0xFFU

/* Auto-lock timeout constraints (seconds) */
#define EEPROM_TIMEOUT_MIN         5U
#define EEPROM_TIMEOUT_MAX         30U
#define EEPROM_TIMEOUT_DEFAULT     10U

/*******************************************************************************
 *                       Functions Prototypes                                   *
 *******************************************************************************/

/* First-boot Behavior */
bool HAL_EEPROM_IsInitialized(void);
EEPROM_Status HAL_EEPROM_SetInitializedFlag(void);

/* Password Functions */
EEPROM_Status HAL_EEPROM_SavePassword(const uint8 *password); /* writes EEPROM_PASSWORD_LEN bytes */
EEPROM_Status HAL_EEPROM_GetPassword(uint8 *password);        /* reads EEPROM_PASSWORD_LEN bytes */

/* Timeout Functions */
EEPROM_Status HAL_EEPROM_SaveTimeout(uint8 timeout);
uint8      HAL_EEPROM_GetTimeout(void);

#endif /* HAL_EEPROM_H_ */
