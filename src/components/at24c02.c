#include "components/at24c02.h"

void at24c02_await_ready(void)
{
    u8 ack;
    do
    {
        i2c_start();
        ack = i2c_send_byte(AT24C02_ADDR_W);
        i2c_stop();
    } while (ack);
}

void at24c02_write_byte(u8 addr, u8 data)
{
    at24c02_await_ready();
    i2c_begin_trans(AT24C02_ADDR_W);
    i2c_send_byte(addr);
    i2c_send_byte(data);
    i2c_end_trans();
}

u8 at24c02_read_byte(u8 addr)
{
    u8 data;
    at24c02_await_ready();
    i2c_begin_trans(AT24C02_ADDR_W);
    i2c_send_byte(addr);
    i2c_begin_trans(AT24C02_ADDR_R);
    data = i2c_recv_byte(0);
    i2c_end_trans();
    return data;
}

void at24c02_write_page(u8 addr, const u8 *data, u8 len)
{
    u8 i;
    at24c02_await_ready();
    i2c_begin_trans(AT24C02_ADDR_W);
    i2c_send_byte(addr);
    for (i = 0; i < len; i++)
        i2c_send_byte(data[i]);
    i2c_end_trans();
}

void at24c02_read_buf(u8 addr, u8 *buf, u8 len)
{
    u8 i;
    at24c02_await_ready();
    i2c_begin_trans(AT24C02_ADDR_W);
    i2c_send_byte(addr);
    i2c_begin_trans(AT24C02_ADDR_R);
    for (i = 0; i < len; i++)
        buf[i] = i2c_recv_byte(i < len - 1);
    i2c_end_trans();
}
