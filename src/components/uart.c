#include "components/uart.h"
#include "utils/ring_buf.h"

static RingBuf _rx_rb;
static bool _rb_enabled;

void uart_init(UartBaudRate rate)
{
    u8 TH1_val;
    bool enable_smod;

    switch (rate)
    {
    case BAUD_4800:
        TH1_val = 0xFA;
        enable_smod = 0;
        break;
    case BAUD_9600:
        TH1_val = 0xFD;
        enable_smod = 0;
        break;
    case BAUD_19200:
        TH1_val = 0xFD;
        enable_smod = 1;
        break;
    case BAUD_38400:
        TH1_val = 0xF7;
        enable_smod = 1;
        break;
    default:
        TH1_val = 0xFD;
        enable_smod = 0;
        break;
    }

    SCON = 0x50;
    TMOD &= 0x0F;
    TMOD |= 0x20;
    if (enable_smod)
        PCON |= 0x80;
    else
        PCON &= ~0x80;
    TH1 = TH1_val;
    TL1 = TH1_val;
    TR1 = 1;
    TI = 0;
    RI = 0;
    _rb_enabled = 0;
}

void uart_send_byte(u8 buf)
{
    SBUF = buf;
    while (!TI)
        ;
    TI = 0;
}

void uart_send_buf(u8 *buf, u8 len)
{
    while (len--)
        uart_send_byte(*buf++);
}

void uart_enable_ring_buf(u8 *buf, u8 size)
{
    ring_buf_init(&_rx_rb, buf, size);
    _rb_enabled = 1;
    ES = 1;
    EA = 1;
}

bool uart_receive_byte(u16 timeout, u8 *out)
{
    if (_rb_enabled)
    {
        while (timeout--)
        {
            if (ring_buf_pop(&_rx_rb, out))
                return 1;
        }
        return 0;
    }

    while (!RI)
    {
        if (timeout-- == 0)
            return 0;
    }
    *out = SBUF;
    RI = 0;
    return 1;
}

bool uart_receive_buf(u8 *buf, u8 len, u16 timeout)
{
    while (len--)
    {
        if (!uart_receive_byte(timeout, buf++))
            return 0;
    }
    return 1;
}

void uart_isr(void) __interrupt(4)
{
    if (RI)
    {
        ring_buf_push(&_rx_rb, SBUF);
        RI = 0;
    }
}
