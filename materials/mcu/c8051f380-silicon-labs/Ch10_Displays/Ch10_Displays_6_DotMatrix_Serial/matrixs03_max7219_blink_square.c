#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "max7219_matrix.h"

sbit led=P0^5;
U8 onf[8]={0xFF,0x81,0x81,0x81,0x81,0x81,0x81,0xFF}; U8 offf[8]={0,0,0,0,0,0,0,0}; bit flag=0;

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
		if(flag) max7219_show(onf);
else max7219_show(offf);
flag=~flag;
delay_ms(300);
	}
}
