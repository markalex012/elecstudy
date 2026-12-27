#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

void main(void){
	U8 i;
	PCA0MD &= ~0x40; //WD Disable
	P0MDOUT=0x07;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P0MDIN=0xFF;
	P1MDIN=0xFF;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x43;
	PCA0MD=0x08;
	PCA0CPM0=0x42;
	PCA0CPM1=0x42;
	PCA0CPM2=0x42;
	PCA0CPL0=0xFF;
	PCA0CPL1=0xFF;
	PCA0CPL2=0xFF;
	PCA0CN=0x40;
	while(1){
		for(i=0;i<255;i++){
			PCA0CPH0=i;
			PCA0CPH1=255-i;
			PCA0CPH2=255;
			delay_ms(10);
		}
		for(i=0;i<255;i++){
			PCA0CPH0=255;
			PCA0CPH1=i;
			PCA0CPH2=255-i;
			delay_ms(10);
		}
		for(i=0;i<255;i++){
			PCA0CPH0=255-i;
			PCA0CPH1=255;
			PCA0CPH2=i;
			delay_ms(10);
		}
	}
}
