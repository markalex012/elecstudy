#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions

sbit led=P0^0;
U16 ch0,ch1;

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x01;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	P1MDIN=0xF3;
		AMX0N=0x1F;
		ADC0CN=0x80;
		REF0CN=0x08;
	XBR1=0x40; //Crossbar Enable
	while(1){
		ch0=0; ch1=0;
		delay_ms(100);
	}
}
