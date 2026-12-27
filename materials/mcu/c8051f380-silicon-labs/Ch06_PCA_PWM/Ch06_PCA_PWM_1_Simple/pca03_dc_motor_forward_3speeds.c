#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
sbit Ain0=P2^4;
sbit Ain1=P2^5;
sbit Bin0=P2^6;
sbit Bin1=P2^7;

void main(void){
	PCA0MD &= ~0x40; //WD Disable
	P0MDOUT=0x01; //PWM to motor enable
	P1MDOUT=0x00;
	P2MDOUT=0xF0; //direction pins
	P3MDOUT=0x00;
	P0MDIN=0xFF;
	P1MDIN=0xFF;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x41;
	PCA0MD=0x08;
	PCA0CPM0=0x42;
	PCA0CPL0=0xFF;
	PCA0CPH0=255;
	PCA0CN=0x40;
	Ain0=0; Ain1=1;
	Bin0=0; Bin1=1;
	while(1){
		PCA0CPH0=192; //25%
		delay_ms(2000);
		PCA0CPH0=128; //50%
		delay_ms(2000);
		PCA0CPH0=64; //75%
		delay_ms(2000);
	}
}
