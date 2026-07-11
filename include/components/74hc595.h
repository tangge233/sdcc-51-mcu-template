#ifndef _74HC595_H
#define _74HC595_H

#include <mcs51/stc89.h>

#define SERIAL_TX P3_4   // DS in proteus
#define SERIAL_CLK P3_6  // SH_CP in proteus
#define SERIAL_RCLK P3_5 // ST_CP in proteus

void _74hc595_init(void);
void _74hc595_push(unsigned char dt);
void _74hc595_latch(void);

#endif