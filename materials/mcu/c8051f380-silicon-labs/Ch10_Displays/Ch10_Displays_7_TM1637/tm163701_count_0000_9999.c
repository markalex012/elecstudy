#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "tm1637_7seg.h"

sbit led=P0^5;
U16 value=0;

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x03;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	setBrightness(0x0f);
	XBR1=0x40; //Crossbar Enable
	while(1){
		writedigits(value,0);
value++;
if(value>9999) value=0;
delay_ms(150);
	}
}
