#ifndef CONVERT_H
#define CONVERT_H

#include <mcs51/stc89.h>
#include "utils/types.h"

u8 convert_bcd2dec(u8 val);
u8 convert_dec2bcd(u8 val);

#endif
