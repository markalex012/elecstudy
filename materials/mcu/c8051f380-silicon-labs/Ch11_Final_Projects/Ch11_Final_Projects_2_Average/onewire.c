#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "onewire.h"

bit ow_reset(void)
{
	bit presence;
	OW = 0;
	delay_us(500);
	OW = 1;
	delay_us(70);
	presence = !OW;
	delay_us(430);
	return presence;
}

void ow_write_bit(bit b)
{
	OW = 0;
	delay_us(5);
	OW = b ? 1 : 0;
	delay_us(60);
	OW = 1;
	delay_us(5);
}

bit ow_read_bit(void)
{
	bit b;
	OW = 0;
	delay_us(3);
	OW = 1;
	delay_us(10);
	b = OW;
	delay_us(53);
	return b;
}

void ow_write_byte(U8 value)
{
	U8 i;
	for(i=0;i<8;i++){
		ow_write_bit(value & 0x01);
		value >>= 1;
	}
}

U8 ow_read_byte(void)
{
	U8 i;
	U8 value = 0;
	for(i=0;i<8;i++){
		if(ow_read_bit()) value |= (1<<i);
	}
	return value;
}

void ow_read_rom(U8 *rom)
{
	U8 i;
	ow_reset();
	ow_write_byte(0x33);
	for(i=0;i<8;i++){
		rom[i] = ow_read_byte();
	}
}

void ow_match_rom(U8 *rom)
{
	U8 i;
	ow_write_byte(0x55);
	for(i=0;i<8;i++){
		ow_write_byte(rom[i]);
	}
}

void ow_skip_rom(void)
{
	ow_write_byte(0xCC);
}
