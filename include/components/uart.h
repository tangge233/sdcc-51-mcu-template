#ifndef UART_H
#define UART_H

#include <mcs51/stc89.h>
#include "utils/types.h"

#define UART_INTERRUPT_FLAG void uart_isr(void) __interrupt(4)

typedef enum UartBaudRate
{
    BAUD_4800 = 4800,
    BAUD_9600 = 9600,
    BAUD_19200 = 19200,
    BAUD_38400 = 38400
} UartBaudRate;

void uart_init(UartBaudRate rate);
void uart_send_byte(u8 buf);
void uart_send_buf(u8 *buf, u8 len);
bool uart_receive_byte(u16 timeout, u8 *out);
bool uart_receive_buf(u8 *buf, u8 len, u16 timeout);
void uart_enable_ring_buf(u8 *buf, u8 size);

#endif