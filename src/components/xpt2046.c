#include "components/xpt2046.h"

void xpt2046_init(void)
{
    XPT2046_CS = 1;
    XPT2046_CLK = 0;
    XPT2046_DIN = 0;
}

u16 xpt2046_read(u8 cmd)
{
    XPT2046_CS = 0;

    // Send 8-bit cmd MSB-first
    for (u8 i = 0; i < 8; i++)
    {
        XPT2046_CLK = 0;
        XPT2046_DIN = (cmd & 0x80) ? 1 : 0;
        cmd <<= 1;
        XPT2046_CLK = 1; // rising edge — XPT2046 samples DIN
        XPT2046_CLK = 0;
    }

    // Read 12-bit result MSB-first
    u16 value = 0;
    for (u8 i = 0; i < 12; i++)
    {
        XPT2046_CLK = 1; // rising edge — DOUT valid
        value <<= 1;
        if (XPT2046_DOUT)
            value |= 1;
        XPT2046_CLK = 0; // falling edge — next bit
    }

    XPT2046_CS = 1;

    return value;
}

u16 xpt2046_read_x(void)
{
    return xpt2046_read(XPT2046_CMD_X);
}

u16 xpt2046_read_y(void)
{
    return xpt2046_read(XPT2046_CMD_Y);
}
