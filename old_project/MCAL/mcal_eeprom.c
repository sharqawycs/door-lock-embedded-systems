#include "mcal_eeprom.h"
#include "tm4c123gh6pm.h"   /* device register definitions */
#include <stddef.h>
#include "std_types.h"
#define uint32_t uint32
/* Optional: configure wait timeout loops (tunable) */
#ifndef EEPROM_WAIT_TIMEOUT_LOOPS
#define EEPROM_WAIT_TIMEOUT_LOOPS   (500000U)
#endif

/*******************************************************************************
 *                       Helper Functions                                      *
 *******************************************************************************/

/* Wait until Work in Progress (WIP) bit becomes 0 and check reporting bits.
 * Returns EEPROM_OK on success, EEPROM_NOT_READY if PRETRY/ERETRY set, or EEPROM_TIMEOUT if timed out.
 */
static EEPROM_Status EEPROM_WaitReady(void)
{
    uint32 loops = 0;

    /* Wait until Work In Progress (WIP) bit clears (EEDONE bit0 == 0) */
    while (EEPROM_EEDONE_R & 0x01U)
    {
        if (++loops >= EEPROM_WAIT_TIMEOUT_LOOPS)
            return EEPROM_TIMEOUT; /* timed out */
    }

    /* Check for support bits: PRETRY (bit3) and ERETRY (bit2) */
    if (EEPROM_EESUPP_R & 0x08U)   /* PRETRY */
        return EEPROM_NOT_READY;

    if (EEPROM_EESUPP_R & 0x04U)   /* ERETRY */
        return EEPROM_NOT_READY;

    /* No errors */
    return EEPROM_OK;
}

static EEPROM_Status EEPROM_CheckAddress(uint16 address)
{
    if (address >= EEPROM_TOTAL_BYTES)
        return EEPROM_INVALID_ADDRESS;

    return EEPROM_OK;
}

/*******************************************************************************
 *                       Public Functions (MCAL)                                *
 *******************************************************************************/

EEPROM_Status EEPROM_Init(void)
{
    /* Enable EEPROM Clock */
    SYSCTL_RCGCEEPROM_R |= 0x01U;

    /* Wait for the peripheral to be ready via the preready register */
    /* The register name used here follows your project headers; adapt if necessary */
    while ((SYSCTL_PREEPROM_R & 0x01U) == 0U)
    {
        /* small wait; could add a counter if desired */
    }

    /* If MCU sets INIT bit (EEDONE bit1) the EEPROM requires a reinitialization cycle.
       Perform a dummy incremental write to force initialization. */
    if (EEPROM_EEDONE_R & 0x02U)   /* INIT bit */
    {
        /* Clear any support error flags first (write clears in many implementations) */
        EEPROM_EESUPP_R = 0U;

        /* Perform a dummy incremental write to reinitialize */
        EEPROM_EERDWRINC_R = 0xFFFFFFFFU;

        /* Wait until done (and check for timeout) */
        EEPROM_Status st = EEPROM_WaitReady();
        if (st != EEPROM_OK)
            return st == EEPROM_TIMEOUT ? EEPROM_TIMEOUT : EEPROM_ERROR;
    }

    /* Final check that EEPROM is ready */
    return (EEPROM_WaitReady() == EEPROM_OK) ? EEPROM_OK : EEPROM_ERROR;
}

EEPROM_Status EEPROM_WriteByte(uint16 address, uint8 data)
{
    EEPROM_Status st;

    st = EEPROM_CheckAddress(address);
    if (st != EEPROM_OK)
        return st;

    st = EEPROM_WaitReady();
    if (st != EEPROM_OK)
        return st;

    /* Select EEPROM block & offset */
    EEPROM_EEBLOCK_R = (uint32)(address / EEPROM_BLOCK_SIZE);
    EEPROM_EEOFFSET_R = (uint32)(address % EEPROM_BLOCK_SIZE);

    /* Write data using direct write register */
    EEPROM_EERDWR_R = (uint32)data;

    /* Wait until done and return status */
    return EEPROM_WaitReady();
}

EEPROM_Status EEPROM_ReadByte(uint16 address, uint8 *data)
{
    EEPROM_Status st;

    if (data == NULL)
        return EEPROM_ERROR;

    st = EEPROM_CheckAddress(address);
    if (st != EEPROM_OK)
        return st;

    st = EEPROM_WaitReady();
    if (st != EEPROM_OK)
        return st;

    EEPROM_EEBLOCK_R = (uint32)(address / EEPROM_BLOCK_SIZE);
    EEPROM_EEOFFSET_R = (uint32)(address % EEPROM_BLOCK_SIZE);

    *data = (uint8)EEPROM_EERDWR_R;

    return EEPROM_OK;
}

EEPROM_Status EEPROM_WriteBlock(uint16 address, const uint8 *data, uint16 length)
{
    EEPROM_Status st;
    uint16 i;

    if (data == NULL || length == 0)
        return EEPROM_ERROR;

    /* Validate end address */
    if ((uint32)address + (uint32)length > EEPROM_TOTAL_BYTES)
        return EEPROM_INVALID_ADDRESS;

    /* We'll perform incremental writes one-by-one using EERDWRINC */
    st = EEPROM_WaitReady();
    if (st != EEPROM_OK)
        return st;

    /* Set block and offset for the first byte */
    EEPROM_EEBLOCK_R = (uint32)(address / EEPROM_BLOCK_SIZE);
    EEPROM_EEOFFSET_R = (uint32)(address % EEPROM_BLOCK_SIZE);

    for (i = 0; i < length; i++)
    {
        /* Write next byte via EERDWRINC which increments internal address */
        EEPROM_EERDWRINC_R = (uint32)data[i];

        /* Wait for write to complete */
        st = EEPROM_WaitReady();
        if (st != EEPROM_OK)
            return st;
    }

    return EEPROM_OK;
}

EEPROM_Status EEPROM_ReadBlock(uint16 address, uint8 *data, uint16 length)
{
    EEPROM_Status st;
    uint16 i;

    if (data == NULL || length == 0)
        return EEPROM_ERROR;

    if ((uint32)address + (uint32)length > EEPROM_TOTAL_BYTES)
        return EEPROM_INVALID_ADDRESS;

    st = EEPROM_WaitReady();
    if (st != EEPROM_OK)
        return st;

    /* Set starting block and offset */
    EEPROM_EEBLOCK_R  = address / EEPROM_BLOCK_SIZE;
    EEPROM_EEOFFSET_R = address % EEPROM_BLOCK_SIZE;

    /* Read bytes with auto-increment */
    for (i = 0; i < length; i++)
    {
        data[i] = (uint8)EEPROM_EERDWRINC_R;
    }

    return EEPROM_OK;
}

// EEPROM_Status EEPROM_ReadBlock(uint16 address, uint8 *data, uint16 length)
// {
//     EEPROM_Status st;
//     uint16 i;

//     if (data == NULL || length == 0)
//         return EEPROM_ERROR;

//     /* Validate end address */
//     if ((uint32)address + (uint32)length > EEPROM_TOTAL_BYTES)
//         return EEPROM_INVALID_ADDRESS;

//     st = EEPROM_WaitReady();
//     if (st != EEPROM_OK)
//         return st;

//     EEPROM_EEBLOCK_R = (uint32)(address / EEPROM_BLOCK_SIZE);
//     EEPROM_EEOFFSET_R = (uint32)(address % EEPROM_BLOCK_SIZE);

//     for (i = 0; i < length; i++)
//     {
//         /* Read current byte (EERDWR_R performs read) */
//         data[i] = (uint8)EEPROM_EERDWR_R;

//         /* For subsequent bytes, use EERDWRINC to advance address and read */
//         if (i + 1 < length)
//         {
//             data[i + 1] = 0; /* ensure defined */
//             /* Move to next address by reading via EERDWRINC (read clears internal increment) */
//             /* Note: Some implementations require writing to EERDWRINC to advance — here we
//                simply set offset and next loop will read from EERDWR_R after EEOFFSET/EEDBACK,
//                but using EERDWRINC is fine if available. */
//             /* We'll use EERDWRINC_R to advance and read next byte immediately in next iteration. */
//             /* No extra action needed here because next iteration will read EERDWR_R, but to be safe
//                use EERDWRINC if hardware supports direct increment read. */
//         }
//     }

//     return EEPROM_OK;
// }
