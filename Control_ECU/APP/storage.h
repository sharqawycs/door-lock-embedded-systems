#ifndef STORAGE_H
#define STORAGE_H

#include <stdint.h>

/* =====================================================
 * Password Storage Management
 * ===================================================== */

/**
 * @brief Initializes storage module
 */
void Storage_Init(void);

/**
 * @brief Checks if a password exists in EEPROM
 * @return 1 if password exists, 0 otherwise
 */
uint8_t Storage_PasswordExists(void);

/**
 * @brief Saves password to EEPROM
 * @param pw Password buffer to save
 * @param pw_len Length of password (must be <= 5)
 */
void Storage_SavePassword(const uint8_t *pw, uint8_t pw_len);

/**
 * @brief Verifies password against stored password
 * @param pw Password buffer to check
 * @return 1 if password matches, 0 otherwise
 */
uint8_t Storage_VerifyPassword(uint8_t *pw);

/**
 * @brief Loads auto-lock timeout from EEPROM
 * @return Timeout value in seconds (5-30)
 */
uint8_t Storage_LoadTimeout(void);

/**
 * @brief Saves auto-lock timeout to EEPROM
 * @param timeout Timeout value in seconds
 */
void Storage_SaveTimeout(uint8_t timeout);

#endif /* STORAGE_H */
