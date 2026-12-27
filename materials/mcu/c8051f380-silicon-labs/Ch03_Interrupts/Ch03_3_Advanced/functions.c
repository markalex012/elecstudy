#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

void delay_us(U16 us)
{
	U16 i;
	while(us--){
		for(i=0;i<4;i++);
	}
}

void delay_ms(U16 ms)
{
	while(ms--){
		delay_us(1000);
	}
}
