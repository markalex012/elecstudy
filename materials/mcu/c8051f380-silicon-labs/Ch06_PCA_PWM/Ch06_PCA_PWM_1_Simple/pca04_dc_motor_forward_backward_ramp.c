#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
sbit Ain0=P2^4;
sbit Ain1=P2^5;
sbit Bin0=P2^6;
sbit Bin1=P2^7;

void main(void){
	U8 i;
	PCA0MD &= ~0x40; //WD Disable
	P0MDOUT=0x01;
	P1MDOUT=0x00;
	P2MDOUT=0xF0;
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
		Ain0=0; Ain1=1; Bin0=0; Bin1=1;
		for(i=220;i>40;i=i-20){
			PCA0CPH0=i;
			delay_ms(400);
		}
		for(i=40;i<220;i=i+20){
			PCA0CPH0=i;
			delay_ms(400);
		}
		Ain0=1; Ain1=0; Bin0=1; Bin1=0;
		for(i=220;i>40;i=i-20){
			PCA0CPH0=i;
			delay_ms(400);
		}
		for(i=40;i<220;i=i+20){
			PCA0CPH0=i;
			delay_ms(400);
		}
	}
}
