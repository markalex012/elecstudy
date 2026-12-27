#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"

void ssd1306_send_command(U8 cmd)
{
	i2c_start();
	if(!i2c_write((I2C_ADDR_SSD1306<<1) | 0x00)){
		i2c_write(0x00);
		i2c_write(cmd);
	}
	i2c_stop();
}

void ssd1306_send_data(U8 data)
{
	i2c_start();
	if(!i2c_write((I2C_ADDR_SSD1306<<1) | 0x00)){
		i2c_write(0x40);
		i2c_write(data);
	}
	i2c_stop();
}

void ssd1306_basic_init(void)
{
	ssd1306_send_command(0xAE);
	ssd1306_send_command(0xA8);
	ssd1306_send_command(0x3F);
	ssd1306_send_command(0x20);
	ssd1306_send_command(0x00);
	ssd1306_send_command(0xAF);
}

void bh1750_start_continuous(void)
{
	U8 data[1];
	data[0] = 0x10;
	i2c_write_data(I2C_ADDR_BH1750, data, 1);
}

bit at24c02_write_byte(U8 memAddr, U8 value)
{
	bit ask;
	i2c_start();
	ask = i2c_write((I2C_ADDR_AT24C02<<1) | 0x00);
	if(!ask) ask = i2c_write(memAddr);
	if(!ask) ask = i2c_write(value);
	i2c_stop();
	delay_ms(10);
	return !ask;
}

bit at24c02_read_byte(U8 memAddr, U8 *value)
{
	bit ask;
	i2c_start();
	ask = i2c_write((I2C_ADDR_AT24C02<<1) | 0x00);
	if(!ask) ask = i2c_write(memAddr);
	if(ask){
		i2c_stop();
		return 0;
	}
	i2c_start();
	ask = i2c_write((I2C_ADDR_AT24C02<<1) | 0x01);
	if(!ask) *value = i2c_read(0);
	i2c_stop();
	return !ask;
}

bit pcf8574_write(U8 value)
{
	U8 data[1];
	data[0] = value;
	return i2c_write_data(I2C_ADDR_PCF8574, data, 1);
}

bit pcf8574_read(U8 *value)
{
	bit ask;
	i2c_start();
	ask = i2c_write((I2C_ADDR_PCF8574<<1) | 0x01);
	if(!ask) *value = i2c_read(0);
	i2c_stop();
	return !ask;
}
