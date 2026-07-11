#ifndef IR_H
#define IR_H

#include <mcs51/stc89.h>
#include "utils/types.h"

#define ENABLE_IR_INTERRUPT_FLAG void int0_isr(void) __interrupt(0)

void ir_init(void);
extern u8 ir_addr;
extern u8 ir_cmd;
extern u8 ir_new;

#endif
