#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"

static void i2c_clock(void)
{
	delay_us(5);
	SCL = 1;
	delay_us(5);
	SCL = 0;
}

void i2c_start(void)
{
	SDA = 1;
	SCL = 1;
	delay_us(5);
	SDA = 0;
	delay_us(5);
	SCL = 0;
}

void i2c_stop(void)
{
	SDA = 0;
	delay_us(5);
	SCL = 1;
	delay_us(5);
	SDA = 1;
	delay_us(5);
}

bit i2c_write(U8 value)
{
	U8 i;
	bit ack;

	for(i=0;i<8;i++){
		SDA = (value & 0x80) ? 1 : 0;
		i2c_clock();
		value <<= 1;
	}

	SDA = 1;
	delay_us(5);
	SCL = 1;
	delay_us(5);
	ack = SDA;
	SCL = 0;
	delay_us(5);
	return ack;
}

U8 i2c_read(bit ack)
{
	U8 i;
	U8 value = 0;

	SDA = 1;
	for(i=0;i<8;i++){
		value <<= 1;
		SCL = 1;
		delay_us(5);
		if(SDA) value |= 0x01;
		SCL = 0;
		delay_us(5);
	}

	SDA = ack ? 0 : 1;
	delay_us(5);
	SCL = 1;
	delay_us(5);
	SCL = 0;
	SDA = 1;
	delay_us(5);
	return value;
}

bit i2c_device_present(U8 addr7)
{
	bit ask;
	i2c_start();
	ask = i2c_write((addr7<<1) | 0x00);
	i2c_stop();
	return !ask;
}

bit i2c_write_reg(U8 addr7, U8 reg, U8 value)
{
	bit ask;
	i2c_start();
	ask = i2c_write((addr7<<1) | 0x00);
	if(!ask) ask = i2c_write(reg);
	if(!ask) ask = i2c_write(value);
	i2c_stop();
	return !ask;
}

bit i2c_read_reg(U8 addr7, U8 reg, U8 *value)
{
	bit ask;
	i2c_start();
	ask = i2c_write((addr7<<1) | 0x00);
	if(!ask) ask = i2c_write(reg);
	if(ask){
		i2c_stop();
		return 0;
	}
	i2c_start();
	ask = i2c_write((addr7<<1) | 0x01);
	if(!ask) *value = i2c_read(0);
	i2c_stop();
	return !ask;
}

bit i2c_read_regs(U8 addr7, U8 reg, U8 *buffer, U8 count)
{
	U8 i;
	bit ask;
	i2c_start();
	ask = i2c_write((addr7<<1) | 0x00);
	if(!ask) ask = i2c_write(reg);
	if(ask){
		i2c_stop();
		return 0;
	}
	i2c_start();
	ask = i2c_write((addr7<<1) | 0x01);
	if(ask){
		i2c_stop();
		return 0;
	}
	for(i=0;i<count;i++){
		buffer[i] = i2c_read(i<(count-1));
	}
	i2c_stop();
	return 1;
}

bit i2c_write_data(U8 addr7, U8 *buffer, U8 count)
{
	U8 i;
	bit ask;
	i2c_start();
	ask = i2c_write((addr7<<1) | 0x00);
	for(i=0; (i<count) && (!ask); i++){
		ask = i2c_write(buffer[i]);
	}
	i2c_stop();
	return !ask;
}
