#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions

void main(void){
	U16 val0,val1,val2,val3,max_val;
	U8 channel_num;
	PCA0MD    &= ~0x40; //WD Disable
	P0MDOUT=0x00;
	P1MDOUT=0x00;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;
	P0MDIN=0xE7; //P0.3 and P0.4 analog
	P1MDIN=0xF3; //P1.2 and P1.3 analog
	AMX0N     = 0x1F;
	ADC0CN    = 0x80;
	REF0CN    = 0x08;
	FLSCL     = 0x90;
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;
	XBR1=0x40;
	while(1){
		val0=ADC_IN(0x11); //P0.3
		val1=ADC_IN(0x12); //P0.4
		val2=ADC_IN(0x14); //P1.2
		val3=ADC_IN(0x16); //P1.3
		max_val=val0;
		channel_num=0;
		if(val1>max_val){
			max_val=val1;
			channel_num=1;
		}
		if(val2>max_val){
			max_val=val2;
			channel_num=2;
		}
		if(val3>max_val){
			max_val=val3;
			channel_num=3;
		}
		P2=(1<<channel_num);
		delay_ms(100);
	}
}
