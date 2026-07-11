#ifndef DS18B20_H
#define DS18B20_H

#include <mcs51/stc89.h>
#include "utils/types.h"
#include "utils/delay.h"
#include "components/onewire.h"

#define DS18B20_CONVERT_T 0x44
#define DS18B20_READ_SP 0xBE
#define DS18B20_WRITE_SP 0x4E
#define DS18B20_COPY_SP 0x48
#define DS18B20_RECALL_E2 0xB8
#define DS18B20_READ_POWER 0xB4

#define DS18B20_RES_9BIT 0x00
#define DS18B20_RES_10BIT 0x20
#define DS18B20_RES_11BIT 0x40
#define DS18B20_RES_12BIT 0x60

bool ds18b20_init(void);
bool ds18b20_start_convert(void);
i16 ds18b20_read_temp_raw(void);
bool ds18b20_read_sp(u8 *buf);
bool ds18b20_write_sp(u8 th, u8 tl, u8 config);

#endif
