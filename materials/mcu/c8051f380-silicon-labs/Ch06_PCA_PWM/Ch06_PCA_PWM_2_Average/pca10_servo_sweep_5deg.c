#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

void pulse(U16 width_us)
{
	U16 width;
	width=-4*width_us;
	PCA0CPL0=width;
	PCA0CPH0=width>>8;
}

void main(void){
	U16 angle;
	U16 width_us;
	PCA0MD &= ~0x40; //WD Disable
	P0MDOUT=0x01; //servo on CEX0
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P0MDIN=0xFF;
	P1MDIN=0xFF;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x41;
	PCA0MD=0x00;
	PCA0CPM0=0xC2;
	PCA0CN=0x40;
	while(1){
		for(angle=0;angle<=180;angle=angle+5){
			width_us=1000+((U32)angle*1000UL)/180;
			pulse(width_us);
			delay_ms(200);
		}
		for(angle=180;angle>=5;angle=angle-5){
			width_us=1000+((U32)angle*1000UL)/180;
			pulse(width_us);
			delay_ms(200);
		}
	}
}
