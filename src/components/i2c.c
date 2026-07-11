#include "components/i2c.h"

void i2c_init(void)
{
    I2C_SCL = 1;
    I2C_SDA = 1;
    delay_10us(I2C_DELAY_US);
}

void i2c_start(void)
{
    I2C_SDA = 1;
    I2C_SCL = 1;
    delay_10us(I2C_DELAY_US);
    I2C_SDA = 0;
    delay_10us(I2C_DELAY_US);
    I2C_SCL = 0;
}

void i2c_stop(void)
{
    I2C_SDA = 0;
    I2C_SCL = 1;
    delay_10us(I2C_DELAY_US);
    I2C_SDA = 1;
    delay_10us(I2C_DELAY_US);
}

u8 i2c_send_byte(u8 data)
{
    u8 i;
    for (i = 0; i < 8; i++)
    {
        I2C_SDA = (data & 0x80) ? 1 : 0;
        data <<= 1;
        delay_10us(I2C_DELAY_US);
        I2C_SCL = 1;
        delay_10us(I2C_DELAY_US);
        I2C_SCL = 0;
    }
    I2C_SDA = 1;
    delay_10us(I2C_DELAY_US);
    I2C_SCL = 1;
    i = (I2C_SDA) ? 1 : 0;
    delay_10us(I2C_DELAY_US);
    I2C_SCL = 0;
    return i;
}

u8 i2c_recv_byte(u8 ack)
{
    u8 i, data = 0;
    I2C_SDA = 1;
    for (i = 0; i < 8; i++)
    {
        data <<= 1;
        I2C_SCL = 1;
        delay_10us(I2C_DELAY_US);
        if (I2C_SDA)
            data |= 1;
        I2C_SCL = 0;
        delay_10us(I2C_DELAY_US);
    }
    I2C_SDA = (ack) ? 0 : 1;
    delay_10us(I2C_DELAY_US);
    I2C_SCL = 1;
    delay_10us(I2C_DELAY_US);
    I2C_SCL = 0;
    I2C_SDA = 1;
    return data;
}

u8 i2c_send_buf(const u8 *data, u8 len)
{
    u8 i;
    for (i = 0; i < len; i++)
    {
        if (i2c_send_byte(data[i]))
            return 1;
    }
    return 0;
}

u8 i2c_begin_trans(u8 addr8)
{
    i2c_start();
    if (i2c_send_byte(addr8))
    {
        i2c_stop();
        return 1;
    }
    return 0;
}

void i2c_end_trans(void)
{
    i2c_stop();
}
