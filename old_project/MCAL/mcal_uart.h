/*
 * CONTROL_ECU MCAL: UART wrapper using TivaWare driverlib
 * Layer: MCAL
 */
#ifndef CONTROL_MCAL_UART_H_
#define CONTROL_MCAL_UART_H_

#include <stdint.h>
#include "..\..\COMMON\common_types.h"
#define uint32_t uint32
#define uint16_t uint16
#define uint8_t uint8
#define uint64_t uint64
#include "std_types.h"

typedef struct {
    uint32_t baudrate;
    uint8_t  uart_index;
} control_mcal_uart_config_t;

common_status_t control_mcal_uart_init(const control_mcal_uart_config_t *cfg);
common_status_t control_mcal_uart_send(const uint8_t *buf, uint32_t len);
common_status_t control_mcal_uart_recv(uint8_t *buf, uint32_t len, uint32_t timeout_ms);

#endif /* CONTROL_MCAL_UART_H_ */
