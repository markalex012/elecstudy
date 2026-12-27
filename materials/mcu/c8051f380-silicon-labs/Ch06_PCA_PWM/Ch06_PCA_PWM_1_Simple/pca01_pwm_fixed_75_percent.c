#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

void main(void){
	PCA0MD &= ~0x40; //WD Disable
	P0MDOUT=0x01; //P0.0 = CEX0
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P0MDIN=0xFF;
	P1MDIN=0xFF;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x41; //Crossbar + CEX0
	PCA0MD=0x08; //PCA clock = SYSCLK
	PCA0CPM0=0x42; //8-bit PWM
	PCA0CPL0=0xFF;
	PCA0CPH0=64; //75% duty
	PCA0CN=0x40;
	while(1);
}
