#include "components/lcd1602.h"

static void lcd1602_pulse_en(void)
{
    LCD1602_EN = 1;
    delay_10us(1);
    LCD1602_EN = 0;
    delay_10us(2);
}

void lcd1602_write_cmd(u8 cmd)
{
    LCD1602_RS = 0;
    LCD1602_RW = 0;
    LCD1602_DATA = cmd;
    lcd1602_pulse_en();
}

void lcd1602_write_data(u8 data)
{
    LCD1602_RS = 1;
    LCD1602_RW = 0;
    LCD1602_DATA = data;
    lcd1602_pulse_en();
}

void lcd1602_put_char(u8 c)
{
    lcd1602_write_data(c);
}

void lcd1602_put_str(const u8 *str)
{
    while (*str)
        lcd1602_put_char(*str++);
}

static void lcd1602_put_rev(u8 *buf, u8 len)
{
    while (len--)
        lcd1602_put_char(buf[len]);
}

void lcd1602_put_u32(u32 n)
{
    u8 buf[10];
    u8 i = 0;

    if (n == 0)
    {
        lcd1602_put_char('0');
        return;
    }

    while (n > 0 && i < sizeof(buf))
    {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }

    lcd1602_put_rev(buf, i);
}

void lcd1602_put_i32(i32 n)
{
    if (n < 0)
    {
        lcd1602_put_char('-');
        lcd1602_put_u32((u32)(-n));
    }
    else
    {
        lcd1602_put_u32((u32)n);
    }
}

void lcd1602_put_u16(u16 n)
{
    lcd1602_put_u32(n);
}

void lcd1602_put_i16(i16 n)
{
    lcd1602_put_i32(n);
}

void lcd1602_put_u8(u8 n)
{
    lcd1602_put_u32(n);
}

void lcd1602_put_i8(i8 n)
{
    lcd1602_put_i32(n);
}

void lcd1602_clear(void)
{
    lcd1602_write_cmd(0x01);
    delay_ms(2);
}

void lcd1602_set_cursor(u8 row, u8 col)
{
    u8 addr[] = {0x00, 0x40};
    lcd1602_write_cmd(0x80 | (addr[row] + col));
}

void lcd1602_init(void)
{
    delay_ms(15);

    lcd1602_write_cmd(0x38);
    delay_ms(5);
    lcd1602_write_cmd(0x38);
    delay_ms(5);
    lcd1602_write_cmd(0x38);

    lcd1602_write_cmd(0x38);
    lcd1602_write_cmd(0x08);
    lcd1602_write_cmd(0x01);
    delay_ms(2);
    lcd1602_write_cmd(0x06);
    lcd1602_write_cmd(0x0C);
}
