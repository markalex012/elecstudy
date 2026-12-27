#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "max7219_matrix.h"

static void max7219_write_byte(U8 value)
{
	U8 i;
	for(i=0;i<8;i++){
		DIN_MX = (value & 0x80) ? 1 : 0;
		CLK_MX = 1;
		delay_us(10);
		CLK_MX = 0;
		value <<= 1;
	}
}

void max7219_send(U8 reg, U8 value)
{
	CS_MX = 0;
	max7219_write_byte(reg);
	max7219_write_byte(value);
	CS_MX = 1;
}

void max7219_init(void)
{
	max7219_send(0x09,0x00);
	max7219_send(0x0A,0x04);
	max7219_send(0x0B,0x07);
	max7219_send(0x0C,0x01);
	max7219_send(0x0F,0x00);
}

void max7219_show(U8 *rows)
{
	U8 i;
	for(i=0;i<8;i++){
		max7219_send(i+1, rows[i]);
	}
}
