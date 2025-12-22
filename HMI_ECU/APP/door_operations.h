#ifndef DOOR_OPERATIONS_H
#define DOOR_OPERATIONS_H

#include <stdint.h>

/* =====================================================
 * Door Operations
 * ===================================================== */

/**
 * @brief Handles door opening operation with password verification
 */
void DoorOp_OpenDoor(void);

/**
 * @brief Handles password change operation
 */
void DoorOp_ChangePassword(void);

/**
 * @brief Handles auto-lock timeout setting
 */
void DoorOp_SetTimeout(void);

#endif /* DOOR_OPERATIONS_H */
