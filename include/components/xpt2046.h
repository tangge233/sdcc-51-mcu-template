#ifndef XPT2046_H
#define XPT2046_H

#include <mcs51/stc89.h>

#include "utils/delay.h"
#include "utils/types.h"

// Pin definitions (override by defining before include)
#ifndef XPT2046_DIN
#define XPT2046_DIN P3_4
#endif

#ifndef XPT2046_DOUT
#define XPT2046_DOUT P3_7
#endif

#ifndef XPT2046_CS
#define XPT2046_CS P3_5
#endif

#ifndef XPT2046_CLK
#define XPT2046_CLK P3_6
#endif

// Control byte: START|A2|A1|A0|MODE|SER|PD1|PD0
// MODE=0:12-bit, SER/DFR=0:differential
#define XPT2046_CMD_X 0xD0
#define XPT2046_CMD_Y 0x90

void xpt2046_init(void);
u16 xpt2046_read(u8 cmd);
u16 xpt2046_read_x(void);
u16 xpt2046_read_y(void);

#endif