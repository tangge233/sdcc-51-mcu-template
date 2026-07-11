#ifndef I2C_H
#define I2C_H

#include <mcs51/stc89.h>
#include "utils/types.h"
#include "utils/delay.h"

#ifndef I2C_DELAY_US
#define I2C_DELAY_US 5
#endif

#ifndef I2C_SCL
#define I2C_SCL P2_1
#endif

#ifndef I2C_SDA
#define I2C_SDA P2_0
#endif

void i2c_init(void);
void i2c_start(void);
void i2c_stop(void);
u8 i2c_send_byte(u8 data);
u8 i2c_recv_byte(u8 ack);
u8 i2c_send_buf(const u8 *data, u8 len);
u8 i2c_begin_trans(u8 addr);
void i2c_end_trans(void);

#endif
