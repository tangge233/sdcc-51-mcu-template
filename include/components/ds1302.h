#ifndef DS1302_H
#define DS1302_H

#include "utils/types.h"
#include "utils/delay.h"
#include <mcs51/at89x52.h>

#ifndef DS1302_CE
#define DS1302_CE P3_5
#endif

#ifndef DS1302_SCLK
#define DS1302_SCLK P3_6
#endif

#ifndef DS1302_IO
#define DS1302_IO P3_4
#endif

#define DS1302_SEC 0x80
#define DS1302_MIN 0x82
#define DS1302_HOUR 0x84
#define DS1302_DATE 0x86
#define DS1302_MONTH 0x88
#define DS1302_DOW 0x8A
#define DS1302_YEAR 0x8C
#define DS1302_CTRL 0x8E
#define DS1302_CHARGE 0x90

#define DS1302_CLOCK_BURST 0xBE
#define DS1302_RAM_BURST 0xFE

void ds1302_init(void);
u8 ds1302_read_reg(u8 reg);
void ds1302_write_reg(u8 reg, u8 data);
void ds1302_read_burst(u8 *buf);
void ds1302_write_burst(const u8 *buf);

#endif
