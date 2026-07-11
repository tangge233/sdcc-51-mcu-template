#ifndef LCD1602_H
#define LCD1602_H

#include <mcs51/stc89.h>
#include "utils/types.h"
#include "utils/delay.h"

#ifndef LCD1602_RS
#define LCD1602_RS P2_6
#endif

#ifndef LCD1602_RW
#define LCD1602_RW P2_5
#endif

#ifndef LCD1602_EN
#define LCD1602_EN P2_7
#endif

#ifndef LCD1602_DATA
#define LCD1602_DATA P0
#endif

void lcd1602_init(void);
void lcd1602_write_cmd(u8 cmd);
void lcd1602_write_data(u8 data);
void lcd1602_put_char(u8 c);
void lcd1602_put_str(const u8 *str);
void lcd1602_put_i32(i32 n);
void lcd1602_put_u32(u32 n);
void lcd1602_put_i16(i16 n);
void lcd1602_put_u16(u16 n);
void lcd1602_put_i8(i8 n);
void lcd1602_put_u8(u8 n);
void lcd1602_clear(void);
void lcd1602_set_cursor(u8 row, u8 col);

#endif
