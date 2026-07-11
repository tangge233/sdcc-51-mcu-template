#include "components/ds1302.h"

static void ds1302_write_byte(u8 dat)
{
	for (u8 i = 0; i < 8; i++)
	{
		DS1302_IO = dat & 0x01; /* LSB first */
		dat >>= 1;
		DS1302_SCLK = 1; /* rising edge → DS1302 latches data */
		delay_10us(1);
		DS1302_SCLK = 0; /* pull low, prepare next bit */
		delay_10us(1);
	}
}

static u8 ds1302_read_byte(void)
{
	u8 dat = 0;
	DS1302_IO = 1; /* release bus */
	for (u8 i = 0; i < 8; i++)
	{
		dat >>= 1;
		if (DS1302_IO)
			dat |= 0x80; /* sample while SCLK low (DS1302 output on falling edge) */
		DS1302_SCLK = 1; /* rising edge */
		delay_10us(1);
		DS1302_SCLK = 0; /* falling edge → DS1302 outputs next bit */
		delay_10us(1);
	}
	return dat;
}

void ds1302_write_reg(u8 addr, u8 value)
{
	DS1302_CE = 0;
	delay_10us(1);
	DS1302_SCLK = 0; /* SCLK low before raising CE */
	delay_10us(1);
	DS1302_CE = 1;
	delay_10us(1);

	ds1302_write_byte(addr);
	ds1302_write_byte(value);

	// DS1302_CE = 0; // IO low will make ds18b20 unsable
	delay_10us(1);
	DS1302_IO = 0;
}

u8 ds1302_read_reg(u8 addr)
{
	u8 dat;

	DS1302_CE = 0;
	delay_10us(1);
	DS1302_SCLK = 0; /* SCLK low before raising CE */
	delay_10us(1);
	DS1302_CE = 1;
	delay_10us(1);

	ds1302_write_byte(addr | 0x01);
	DS1302_IO = 1; /* release bus, let DS1302 drive */
	delay_10us(1); /* bus turnaround */

	dat = ds1302_read_byte();

	// DS1302_CE = 0; // IO low will make ds18b20 unsable
	delay_10us(1);
	DS1302_SCLK = 1; /* restore idle high */
	delay_10us(1);
	DS1302_IO = 0; /* make IO low so ds1302 can work */
	delay_10us(1);

	return dat;
}

void ds1302_init(void)
{
	DS1302_CE = 1; // release IO to make other components work
	DS1302_SCLK = 0;
	DS1302_IO = 0;
}

void ds1302_read_burst(u8 *buf)
{
	DS1302_CE = 0;
	delay_10us(1);
	DS1302_SCLK = 0;
	delay_10us(1);
	DS1302_CE = 1;
	delay_10us(1);

	ds1302_write_byte(DS1302_CLOCK_BURST | 0x01);
	DS1302_IO = 1;
	delay_10us(1);

	for (u8 i = 0; i < 8; i++)
	{
		buf[i] = ds1302_read_byte();
	}

	// DS1302_CE = 0; // IO low will make ds18b20 unsable
	delay_10us(1);
	DS1302_SCLK = 1;
	delay_10us(1);
	DS1302_IO = 0;
	delay_10us(1);
}

void ds1302_write_burst(const u8 *buf)
{
	DS1302_CE = 0;
	delay_10us(1);
	DS1302_SCLK = 0;
	delay_10us(1);
	DS1302_CE = 1;
	delay_10us(1);

	ds1302_write_byte(DS1302_CLOCK_BURST);

	for (u8 i = 0; i < 8; i++)
	{
		ds1302_write_byte(buf[i]);
	}

	// DS1302_CE = 0; // IO low will make ds18b20 unsable
	delay_10us(1);
	DS1302_IO = 0;
}
