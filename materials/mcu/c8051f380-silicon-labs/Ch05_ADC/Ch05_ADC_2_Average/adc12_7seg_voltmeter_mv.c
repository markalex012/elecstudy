#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

U8 code seg_cc[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};

void seg4_num_dp(U16 value,U8 dot_digit,U8 loops)
{
	U8 d[4];
	U8 i;
	if(value>9999) value=9999;
	d[0]=value/1000;
	d[1]=(value%1000)/100;
	d[2]=(value%100)/10;
	d[3]=value%10;
	for(i=0;i<loops;i++){
		P1=0x07; P0=seg_cc[d[0]] | (dot_digit==0 ? 0x80 : 0x00); delay_ms(2);
		P1=0x0B; P0=seg_cc[d[1]] | (dot_digit==1 ? 0x80 : 0x00); delay_ms(2);
		P1=0x0D; P0=seg_cc[d[2]] | (dot_digit==2 ? 0x80 : 0x00); delay_ms(2);
		P1=0x0E; P0=seg_cc[d[3]] | (dot_digit==3 ? 0x80 : 0x00); delay_ms(2);
	}
}

void main(void){
	U16 adc_val;
	U16 mv;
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
		adc_val=ADC_IN(0x14);
		mv=(adc_val*2400UL)/1023;
		seg4_num_dp(mv,0,25); //x.xxx V in mV
	}
}
