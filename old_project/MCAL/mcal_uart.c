/*
 * CONTROL_ECU MCAL: UART wrapper implementation (stubs)
 */
#include "mcal_uart.h"

#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/uart.h"
#include "driverlib/gpio.h"
#define uint32_t uint32
#define uint16_t uint16
#define uint8_t uint8
#define uint64_t uint64
#include "std_types.h"

static control_mcal_uart_config_t g_uart_cfg;

common_status_t control_mcal_uart_init(const control_mcal_uart_config_t *cfg)
{
    if (!cfg) return COMMON_INVALID;
    g_uart_cfg = *cfg;
    /* TODO: Configure hardware via driverlib */
    return COMMON_OK;
}

common_status_t control_mcal_uart_send(const uint8_t *buf, uint32_t len)
{
    (void)buf; (void)len;
    return COMMON_OK;
}

common_status_t control_mcal_uart_recv(uint8_t *buf, uint32_t len, uint32_t timeout_ms)
{
    (void)buf; (void)len; (void)timeout_ms;
    return COMMON_OK;
}
