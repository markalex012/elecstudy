#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "dotmatrix_parallel.h"

sbit led=P0^5;
U8 heart[8]={0x66,0xFF,0xFF,0xFF,0x7E,0x3C,0x18,0x00}; U8 blank[8]={0,0,0,0,0,0,0,0}; bit flag=0;

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x00;
	P2MDOUT=0xFF;
	P3MDOUT=0xFF;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	
	XBR1=0x40; //Crossbar Enable
	while(1){
		if(flag) matrix_parallel_show(heart);
else matrix_parallel_show(blank);
flag = ~flag;
delay_ms(80);
	}
}
