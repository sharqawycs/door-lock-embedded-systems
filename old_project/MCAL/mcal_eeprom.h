#ifndef MCAL_EEPROM_H_
#define MCAL_EEPROM_H_

#include "mcal_eeprom.h"
#include "tm4c123gh6pm.h"   /* device register definitions */
#include <stddef.h>
#include "std_types.h"
/*******************************************************************************
 *                              Definitions                                    *
 *******************************************************************************/

/* EEPROM Status Codes */
typedef enum
{
    EEPROM_OK = 0,
    EEPROM_ERROR,
    EEPROM_NOT_READY,
    EEPROM_INVALID_ADDRESS,
    EEPROM_TIMEOUT
} EEPROM_Status;

/* EEPROM device characteristics */
#define EEPROM_TOTAL_BYTES      (2048U)  /* TM4C123: 2 KB */
#define EEPROM_BLOCK_SIZE       (16U)
#define EEPROM_NUM_BLOCKS       (EEPROM_TOTAL_BYTES / EEPROM_BLOCK_SIZE)

/*******************************************************************************
 *                       Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description :
 * Initialize the EEPROM peripheral.
 * Must be called once at system startup.
 */
EEPROM_Status EEPROM_Init(void);

/*
 * Description:
 * Write a single byte to EEPROM.
 *
 * address: EEPROM offset (0 - 2047)
 * data: byte to write
 */
EEPROM_Status EEPROM_WriteByte(uint16 address, uint8 data);

/*
 * Description:
 * Read a single byte from EEPROM.
 *
 * address: EEPROM offset (0 - 2047)
 * data pointer: where the read byte will be stored
 */
EEPROM_Status EEPROM_ReadByte(uint16 address, uint8 *data);

/*
 * Description:
 * Write multiple bytes starting at "address".
 * This uses the incremental write register for efficiency.
 */
EEPROM_Status EEPROM_WriteBlock(uint16 address, const uint8 *data, uint16 length);

/*
 * Description:
 * Read multiple bytes starting at "address".
 */
EEPROM_Status EEPROM_ReadBlock(uint16 address, uint8 *data, uint16 length);

#endif /* MCAL_EEPROM_H_ */
