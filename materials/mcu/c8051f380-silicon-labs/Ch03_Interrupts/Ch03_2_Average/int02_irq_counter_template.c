#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions

sbit led=P0^5;
volatile U8 counter=0;
void INT0_ISR(void) interrupt 0 { counter++; }

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	IT01CF=0x07;
		TCON=0x01;
		IE=0x81;
	XBR1=0x40; //Crossbar Enable
	while(1){
		delay_ms(200);
	}
}
