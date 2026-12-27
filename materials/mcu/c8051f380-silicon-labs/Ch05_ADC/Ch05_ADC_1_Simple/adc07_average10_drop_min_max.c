#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit led=P0^0;

void main(void){
	U16 sample;
	U16 max_val,min_val,final_adc;
	U32 sum;
	U8 i;
	PCA0MD    &= ~0x40; //WD Disable
	P0MDOUT=0x01;
	P1MDOUT=0x00;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;
	P0MDIN=0xFF;
	P1MDIN=0xFB; //P1.2 analog
	AMX0N     = 0x1F;
	ADC0CN    = 0x80;
	REF0CN    = 0x08;
	FLSCL     = 0x90;
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;
	XBR1=0x40;
	while(1){
		sum=0;
		max_val=0;
		min_val=1023;
		for(i=0;i<10;i++){
			sample=ADC_IN(0x14);
			if(sample>max_val) max_val=sample;
			if(sample<min_val) min_val=sample;
			sum+=sample;
			delay_ms(10);
		}
		sum=sum-max_val-min_val;
		final_adc=(U16)(sum/8);
		P2=(unsigned char)(final_adc>>2);
		if(final_adc>512)
			led=1;
		else
			led=0;
		delay_ms(100);
	}
}
