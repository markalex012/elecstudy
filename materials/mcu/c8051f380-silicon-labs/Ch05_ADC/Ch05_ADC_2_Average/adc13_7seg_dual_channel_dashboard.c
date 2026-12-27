#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

U8 code seg_cc[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};

void seg4_digits(U8 a,U8 b,U8 c,U8 d,U8 loops)
{
	U8 i;
	for(i=0;i<loops;i++){
		P1=0x07; P0=seg_cc[a]; delay_ms(2);
		P1=0x0B; P0=seg_cc[b]; delay_ms(2);
		P1=0x0D; P0=seg_cc[c]; delay_ms(2);
		P1=0x0E; P0=seg_cc[d]; delay_ms(2);
	}
}

void main(void){
	U16 ch1,ch2;
	U8 p1h,p1l,p2h,p2l;
	PCA0MD &= ~0x40;
	P0MDOUT=0xff;
	P1MDOUT=0x0f;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P0MDIN=0xff;
	P1MDIN=0xf3; //P1.2 P1.3 analog
	AMX0N=0x1f;
	ADC0CN=0x80;
	REF0CN=0x08;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x40;
	while(1){
		ch1=(ADC_IN(0x14)*99UL)/1023;
		ch2=(ADC_IN(0x16)*99UL)/1023;
		p1h=ch1/10; p1l=ch1%10;
		p2h=ch2/10; p2l=ch2%10;
		seg4_digits(p1h,p1l,p2h,p2l,25);
	}
}
