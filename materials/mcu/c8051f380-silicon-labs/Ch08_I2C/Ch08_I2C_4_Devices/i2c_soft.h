#ifndef I2C_SOFT_H
#define I2C_SOFT_H

#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

sbit SCL = P1^0;
sbit SDA = P1^1;

void i2c_start(void);
void i2c_stop(void);
bit  i2c_write(U8 value);
U8   i2c_read(bit ack);
bit  i2c_device_present(U8 addr7);
bit  i2c_write_reg(U8 addr7, U8 reg, U8 value);
bit  i2c_read_reg(U8 addr7, U8 reg, U8 *value);
bit  i2c_read_regs(U8 addr7, U8 reg, U8 *buffer, U8 count);
bit  i2c_write_data(U8 addr7, U8 *buffer, U8 count);

#endif
