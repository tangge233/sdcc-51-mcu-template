#ifndef AT24C02_H
#define AT24C02_H

#include <mcs51/stc89.h>
#include "utils/types.h"
#include "components/i2c.h"

#define AT24C02_ADDR_W 0xA0
#define AT24C02_ADDR_R 0xA1
#define AT24C02_PAGE_SIZE 8
#define AT24C02_CAPACITY 256

void at24c02_await_ready(void);
void at24c02_write_byte(u8 addr, u8 data);
u8 at24c02_read_byte(u8 addr);
void at24c02_write_page(u8 addr, const u8 *data, u8 len);
void at24c02_read_buf(u8 addr, u8 *buf, u8 len);

#endif
