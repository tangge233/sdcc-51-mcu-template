#include "components/onewire.h"

bool ow_reset(void)
{
    NOP();
    OW_PIN = 0;
    delay_10us(48); // reset pulse min is 480us
    OW_PIN = 1;
    delay_10us(4);          //  wait 15-60us for device
    bool presence = OW_PIN; // device response for low
    delay_10us(41);         // device pull low for 60-240us, but the window is 480us
    return presence;
}

void ow_write_bit(u8 bit)
{
    if (bit) // write 1
    {
        OW_PIN = 0;
        NOP();
        OW_PIN = 1; // release to let up res pull high
        delay_10us(5);
    }
    else // write 0
    {
        OW_PIN = 0;
        delay_10us(7); // 60 - 120 us
        OW_PIN = 1;    // release
        delay_10us(1);
    }
}

u8 ow_read_bit(void)
{
    u8 bit;
    OW_PIN = 0;
    NOP();
    NOP();      // > 1us
    OW_PIN = 1; // release
    NOP();
    NOP();
    NOP();
    NOP();
    NOP(); // sample in 15us
    bit = OW_PIN;
    delay_10us(4);
    return bit;
}

void ow_write_byte(u8 data)
{
    u8 i;
    for (i = 0; i < 8; i++)
    {
        ow_write_bit(data & 0x01);
        data >>= 1;
    }
}

u8 ow_read_byte(void)
{
    u8 i, data = 0;
    for (i = 0; i < 8; i++)
    {
        data >>= 1;
        if (ow_read_bit())
            data |= 0x80;
    }
    return data;
}
