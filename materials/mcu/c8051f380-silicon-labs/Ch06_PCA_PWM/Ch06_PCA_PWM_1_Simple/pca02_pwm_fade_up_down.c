#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

void main(void){
	U8 i;
	PCA0MD &= ~0x40; //WD Disable
	P0MDOUT=0x01;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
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
	while(1){
		for(i=0;i<255;i++){
			PCA0CPH0=255-i;
			delay_ms(10);
		}
		for(i=255;i>0;i--){
			PCA0CPH0=255-i;
			delay_ms(10);
		}
	}
}
