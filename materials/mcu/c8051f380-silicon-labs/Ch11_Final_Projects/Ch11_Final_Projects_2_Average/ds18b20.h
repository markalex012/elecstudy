#ifndef DS18B20_H
#define DS18B20_H

#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "onewire.h"

bit ds18b20_read_raw(S16 *raw);
bit ds18b20_read_temp10(S16 *temp10);
bit ds18b20_read_rom(U8 *rom);
bit ds18b20_read_temp10_match_rom(U8 *rom, S16 *temp10);
bit ds18b20_set_resolution(U8 cfg);

#endif
