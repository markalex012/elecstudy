#ifndef ONEWIRE_H
#define ONEWIRE_H

#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

sbit OW = P1^2;

bit ow_reset(void);
void ow_write_bit(bit b);
bit ow_read_bit(void);
void ow_write_byte(U8 value);
U8 ow_read_byte(void);
void ow_read_rom(U8 *rom);
void ow_match_rom(U8 *rom);
void ow_skip_rom(void);

#endif
