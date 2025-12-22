#ifndef UI_H
#define UI_H

#include <stdint.h>

/* =====================================================
 * UI Functions
 * ===================================================== */

/**
 * @brief Shows main menu and returns user selection
 * @return 'A' for Open Door, 'B' for Change Password, 'C' for Set Timeout
 */
char UI_ShowMainMenu(void);

/**
 * @brief Displays first-time setup screen and gets password
 * @param pw Buffer to store the password (must be PASSWORD_LENGTH + 1)
 * @return 1 if setup successful, 0 if failed
 */
uint8_t UI_FirstTimeSetup(char *pw);

/**
 * @brief Displays welcome screen
 */
void UI_ShowWelcome(void);

/**
 * @brief Displays connection error and halts
 */
void UI_ConnectionError(void);

#endif /* UI_H */
