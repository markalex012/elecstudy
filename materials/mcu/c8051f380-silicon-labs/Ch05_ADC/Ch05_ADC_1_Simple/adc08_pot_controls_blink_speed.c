#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit led=P0^0;

void main(void){
	U16 state;
	U16 delay_time;
	PCA0MD    &= ~0x40; //WD Disable
	P0MDOUT=0x01;
	P1MDOUT=0x00;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;
	P0MDIN=0xFF;
	P1MDIN=0xFB; //P1.2 analog
	AMX0N     = 0x1F;
	ADC0CN    = 0x80;
	REF0CN    = 0x08;
	FLSCL     = 0x90;
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;
	XBR1=0x40;
	while(1){
		state=ADC_IN(0x14);
		P2=(unsigned char)(state>>2);
		delay_time=50+(state>>1); //50..561 ms
		led=~led;
		delay_ms(delay_time);
	}
}
