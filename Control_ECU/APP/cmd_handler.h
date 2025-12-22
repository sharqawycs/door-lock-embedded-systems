#ifndef CMD_HANDLER_H
#define CMD_HANDLER_H

#include <stdint.h>

/* =====================================================
 * Command Handler
 * ===================================================== */

/**
 * @brief Initializes command handler and hardware
 */
void CmdHandler_Init(void);

/**
 * @brief Main command processing loop
 * @note This function runs forever, processing UART commands
 */
void CmdHandler_ProcessCommands(void);

#endif /* CMD_HANDLER_H */
