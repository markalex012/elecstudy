#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit led=P0^0;

void main(void){
	U16 ch1,ch2,diff;
	PCA0MD    &= ~0x40; //WD Disable
	P0MDOUT=0x01;
	P1MDOUT=0x00;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;
	P0MDIN=0xFF;
	P1MDIN=0xF3; //P1.2 and P1.3 analog
	AMX0N     = 0x1F;
	ADC0CN    = 0x80;
	REF0CN    = 0x08;
	FLSCL     = 0x90;
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;
	XBR1=0x40;
	while(1){
		ch1=ADC_IN(0x14); //P1.2
		ch2=ADC_IN(0x16); //P1.3
		if(ch1>ch2){
			led=1;
			diff=ch1-ch2;
		}
		else{
			led=0;
			diff=ch2-ch1;
		}
		P2=(unsigned char)(diff>>2);
		delay_ms(100);
	}
}
