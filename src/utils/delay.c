#include "utils/delay.h"

void delay_10us(u16 us)
{
    while (us--)
        ;
}

void delay_ms(u16 ms)
{
    while (ms--)
    {
        for (u8 i = 120; i > 0; i--)
            ;
    }
}