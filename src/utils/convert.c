#include "utils/convert.h"

u8 convert_bcd2dec(u8 val)
{
    return (val / 16 * 10) + (val % 16);
}

u8 convert_dec2bcd(u8 val)
{
    return ((val / 10) << 4) | (val % 10);
}
