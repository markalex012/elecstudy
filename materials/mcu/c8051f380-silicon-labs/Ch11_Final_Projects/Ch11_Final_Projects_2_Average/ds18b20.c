#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "onewire.h"
#include "ds18b20.h"

static bit ds18b20_start_convert(void)
{
	if(!ow_reset()) return 0;
	ow_skip_rom();
	ow_write_byte(0x44);
	return 1;
}

bit ds18b20_read_raw(S16 *raw)
{
	U8 lsb, msb;
	if(!ds18b20_start_convert()) return 0;
	delay_ms(750);
	if(!ow_reset()) return 0;
	ow_skip_rom();
	ow_write_byte(0xBE);
	lsb = ow_read_byte();
	msb = ow_read_byte();
	*raw = ((S16)msb<<8) | lsb;
	return 1;
}

bit ds18b20_read_temp10(S16 *temp10)
{
	S16 raw;
	if(!ds18b20_read_raw(&raw)) return 0;
	*temp10 = (raw * 10) / 16;
	return 1;
}

bit ds18b20_read_rom(U8 *rom)
{
	if(!ow_reset()) return 0;
	ow_read_rom(rom);
	return 1;
}

bit ds18b20_read_temp10_match_rom(U8 *rom, S16 *temp10)
{
	U8 lsb, msb;
	S16 raw;
	if(!ow_reset()) return 0;
	ow_match_rom(rom);
	ow_write_byte(0x44);
	delay_ms(750);
	if(!ow_reset()) return 0;
	ow_match_rom(rom);
	ow_write_byte(0xBE);
	lsb = ow_read_byte();
	msb = ow_read_byte();
	raw = ((S16)msb<<8) | lsb;
	*temp10 = (raw * 10) / 16;
	return 1;
}

bit ds18b20_set_resolution(U8 cfg)
{
	if(!ow_reset()) return 0;
	ow_skip_rom();
	ow_write_byte(0x4E);
	ow_write_byte(75);
	ow_write_byte(70);
	ow_write_byte(cfg);
	return 1;
}
