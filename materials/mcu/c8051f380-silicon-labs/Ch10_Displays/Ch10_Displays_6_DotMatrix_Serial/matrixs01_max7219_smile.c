#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "max7219_matrix.h"

sbit led=P0^5;
U8 frame[8]={0x3C,0x42,0xA5,0x81,0xA5,0x99,0x42,0x3C};

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x07;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	max7219_init();
	XBR1=0x40; //Crossbar Enable
	while(1){
		max7219_show(frame); delay_ms(200);
	}
}
