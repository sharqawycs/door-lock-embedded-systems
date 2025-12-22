#include "cmd_handler.h"
#include "storage.h"
#include "../MCAL/uart.h"
#include "../HAL/motor.h"
#include "../HAL/buzzer.h"
#include "../MCAL/timer.h"
#include <stdint.h>

/* =====================================================
 * Static Variables
 * ===================================================== */
static uint8_t auto_lock_time = 10;

/* =====================================================
 * Command Handlers
 * ===================================================== */
static void handle_check_password_exists(void)
{
    UART_sendByte(Storage_PasswordExists() ? SYS_PASSWORD_EXISTS : SYS_NO_PASSWORD_EXISTS);
}

static void handle_save_password(void)
{
    uint8_t pw_buf[8] = {0};
    UART_receiveString((char*)pw_buf, 8);
    Storage_SavePassword(pw_buf, 5);  /* Password length is 5 digits */
    UART_sendByte(SYS_RESP_SUCCESS);
}

static void handle_verify_password(void)
{
    uint8_t pw_buf[8] = {0};
    UART_receiveString((char*)pw_buf, 8);
    
    if (Storage_VerifyPassword(pw_buf))
        UART_sendByte(SYS_RESP_SUCCESS);
    else
        UART_sendByte(SYS_RESP_FAILURE);
}

static void handle_open_door(void)
{
    /* Open door */
    Motor_Right();
    DelayMs(2000);
    Motor_Stop();

    /* Wait auto-lock time */
    DelayMs(auto_lock_time * 1000);

    /* Close door */
    Motor_Left();
    DelayMs(2000);
    Motor_Stop();
}

static void handle_set_auto_lock_time(void)
{
    auto_lock_time = UART_receiveByte();
    Storage_SaveTimeout(auto_lock_time);
    UART_sendByte(SYS_RESP_SUCCESS);
}

static void handle_trigger_alarm(void)
{
    /* Beep pattern - 16 times */
    for (uint8_t beep = 0; beep < 16; beep++)
    {
        Buzzer_On();
        DelayMs(300);
        Buzzer_Off();
        DelayMs(200);
    }
}

/* =====================================================
 * Public Functions
 * ===================================================== */
void CmdHandler_Init(void)
{
    Timer_Init();
    UART_init();
    Storage_Init();
    Motor_Init();
    Buzzer_Init();
    
    /* Load saved auto-lock timeout */
    auto_lock_time = Storage_LoadTimeout();
}

void CmdHandler_ProcessCommands(void)
{
    while (1)
    {
        /* Wait for command */
        if (!UART_dataAvailable())
            continue;

        uint8_t cmd = UART_receiveByte();

        /* Process command */
        switch (cmd)
        {
            case SYS_CHECK_PASSWORD_EXISTS:
                handle_check_password_exists();
                break;
                
            case SYS_SAVE_PASSWORD:
                handle_save_password();
                break;
                
            case SYS_VERIFY_PASSWORD:
                handle_verify_password();
                break;
                
            case SYS_OPEN_DOOR:
                handle_open_door();
                break;
                
            case SYS_SET_AUTO_LOCK_TIME:
                handle_set_auto_lock_time();
                break;
                
            case SYS_TRIGGER_ALARM:
                handle_trigger_alarm();
                break;
                
            default:
                /* Unknown command - ignore */
                break;
        }
    }
}
