#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

U8 code seg_cc[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};

void seg4_num(U16 value,U8 loops)
{
	U8 d0,d1,d2,d3;
	U8 i;
	if(value>9999) value=9999;
	d0=value/1000;
	d1=(value%1000)/100;
	d2=(value%100)/10;
	d3=value%10;
	for(i=0;i<loops;i++){
		P1=0x07; P0=seg_cc[d0]; delay_ms(2);
		P1=0x0B; P0=seg_cc[d1]; delay_ms(2);
		P1=0x0D; P0=seg_cc[d2]; delay_ms(2);
		P1=0x0E; P0=seg_cc[d3]; delay_ms(2);
	}
}

void main(void){
	U16 sample;
	U16 min_val,max_val,span;
	U8 i;
	PCA0MD &= ~0x40;
	P0MDOUT=0xff;
	P1MDOUT=0x0f;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P0MDIN=0xff;
	P1MDIN=0xfb; //P1.2 analog
	AMX0N=0x1f;
	ADC0CN=0x80;
	REF0CN=0x08;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x40;
	while(1){
		min_val=1023;
		max_val=0;
		for(i=0;i<20;i++){
			sample=ADC_IN(0x14);
			if(sample<min_val) min_val=sample;
			if(sample>max_val) max_val=sample;
			delay_ms(5);
		}
		span=max_val-min_val;
		seg4_num(span,25);
	}
}
