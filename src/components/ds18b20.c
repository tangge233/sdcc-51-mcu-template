#include "components/ds18b20.h"

bool ds18b20_init(void)
{
    return ow_reset();
}

bool ds18b20_start_convert(void)
{
    if (ow_reset())
        return 1;
    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_CONVERT_T);
    return 0;
}

i16 ds18b20_read_temp_raw(void)
{
    u8 lsb, msb;
    if (ow_reset())
        return 0;
    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_READ_SP);
    lsb = ow_read_byte();
    msb = ow_read_byte();
    return (i16)((i16)msb << 8) | lsb;
}

bool ds18b20_read_sp(u8 *buf)
{
    u8 i;
    if (ow_reset())
        return 1;
    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_READ_SP);
    for (i = 0; i < 9; i++)
        buf[i] = ow_read_byte();
    return 0;
}

bool ds18b20_write_sp(u8 th, u8 tl, u8 config)
{
    if (ow_reset())
        return 1;
    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_WRITE_SP);
    ow_write_byte(th);
    ow_write_byte(tl);
    ow_write_byte(config);
    return 0;
}
