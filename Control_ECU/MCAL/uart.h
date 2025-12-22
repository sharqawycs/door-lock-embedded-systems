#ifndef UART_H_
#define UART_H_

#include <stdint.h>

/* ===== Protocol Commands ===== */
#define SYS_CHECK_PASSWORD_EXISTS   'Q'
#define SYS_SAVE_PASSWORD           'S'
#define SYS_VERIFY_PASSWORD         'V'
#define SYS_OPEN_DOOR               'O'
#define SYS_SET_AUTO_LOCK_TIME      'T'
#define SYS_TRIGGER_ALARM           'B'

#define SYS_RESP_SUCCESS                'K'
#define SYS_RESP_FAILURE                'F'

void UART_init(void);

void UART_sendByte(uint8_t data);
uint8_t UART_receiveByte(void);

void UART_sendString(const char *str);
void UART_receiveString(char *buffer, uint8_t maxLen);
uint8_t UART_dataAvailable(void);

#endif
