#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

void main(void){
	PCA0MD &= ~0x40; //WD Disable
	P0MDOUT=0x07; //CEX0 CEX1 CEX2
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P0MDIN=0xFF;
	P1MDIN=0xFF;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x43; //3 PCA outputs
	PCA0MD=0x08;
	PCA0CPM0=0x42;
	PCA0CPM1=0x42;
	PCA0CPM2=0x42;
	PCA0CPL0=0xFF;
	PCA0CPL1=0xFF;
	PCA0CPL2=0xFF;
	PCA0CN=0x40;
	while(1){
		PCA0CPH0=0;   PCA0CPH1=255; PCA0CPH2=255; //Red
		delay_ms(1000);
		PCA0CPH0=255; PCA0CPH1=0;   PCA0CPH2=255; //Green
		delay_ms(1000);
		PCA0CPH0=255; PCA0CPH1=255; PCA0CPH2=0;   //Blue
		delay_ms(1000);
	}
}
