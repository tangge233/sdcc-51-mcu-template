#include "components/74hc595.h"

void _74hc595_init(void)
{
    SERIAL_CLK = 0;
    SERIAL_RCLK = 0;
    SERIAL_TX = 0;
}

void _74hc595_push(unsigned char dt)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        SERIAL_TX = (dt & 0x80) ? 1 : 0;
        dt <<= 1;
        SERIAL_CLK = 0;
        SERIAL_CLK = 1;
    }
    SERIAL_CLK = 0;
}

void _74hc595_latch(void)
{
    SERIAL_RCLK = 0;
    SERIAL_RCLK = 1;
    SERIAL_RCLK = 0;
}