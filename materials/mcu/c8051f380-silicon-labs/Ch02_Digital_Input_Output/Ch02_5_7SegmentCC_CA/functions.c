#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
// Fin = 48MHz / 12 = 4MHz
// Fout = 4MHz / 4000  = 1000Hz; T = 1ms

void seg_func(unsigned short state)
{
	P0=state;
	delay_ms(1000);
		P0=0;
	delay_ms(100);
}
void delay_ms(unsigned short ms)
{
	while (ms > 0)
	{
    TMR3CN = 0;
		TMR3H = 0xF0;
		TMR3L = 0x60;
    TMR3CN |= 0x04;
    do
		{
			ACC = TMR3CN;
		} while (~ACC_7);
		ms--;
	}
  TMR3CN = 0;
}

// Fin = 48MHz / 12 = 4MHz
// Fout = 4MHz / (us * 4); T = 1us
void delay_us(unsigned short us)
{
	TMR3CN = 0;
	us <<= 2;
	us = 0x10000 - us;
	TMR3H = (unsigned char)(us >> 8);
	TMR3L = (unsigned char)us;
	TMR3CN |= 0x04;
	do
	{
		ACC = TMR3CN;
	} while (~ACC_7);
	TMR3CN = 0;
}
