#include "cmd_handler.h"

/* =====================================================
 * MAIN
 * ===================================================== */
int main(void)
{
    /* Initialize hardware and command handler */
    CmdHandler_Init();
    
    /* Process commands forever */
    CmdHandler_ProcessCommands();
    
    return 0;
}
