#ifndef ONEWIRE_H
#define ONEWIRE_H

#include <mcs51/stc89.h>
#include "utils/types.h"
#include "utils/delay.h"

#ifndef OW_PIN
#define OW_PIN P3_7
#endif

#define OW_CMD_SEARCH_ROM 0xF0
#define OW_CMD_READ_ROM 0x33
#define OW_CMD_MATCH_ROM 0x55
#define OW_CMD_SKIP_ROM 0xCC
#define OW_CMD_ALARM_SEARCH 0xEC

bool ow_reset(void);
void ow_write_bit(u8 bit);
u8 ow_read_bit(void);
void ow_write_byte(u8 data);
u8 ow_read_byte(void);

#endif
