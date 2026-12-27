#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

void main(void){
	U16 v0,v1,v2,v3,max_val;
	U8 channel_num;
	PCA0MD &= ~0x40;
	P0MDOUT=0x00;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P4MDOUT=0xFE;
	P0MDIN=0xE7; //P0.3 P0.4 analog
	P1MDIN=0xF3; //P1.2 P1.3 analog
	AMX0N=0x1F;
	ADC0CN=0x80;
	REF0CN=0x08;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x40;
	lcd_config();
	while(1){
		v0=ADC_IN(0x11);
		v1=ADC_IN(0x12);
		v2=ADC_IN(0x14);
		v3=ADC_IN(0x16);
		max_val=v0;
		channel_num=0;
		if(v1>max_val){ max_val=v1; channel_num=1; }
		if(v2>max_val){ max_val=v2; channel_num=2; }
		if(v3>max_val){ max_val=v3; channel_num=3; }
		lcd_clr();
		lcd_line(1);
		lcd_str("MAX CH:");
		lcd_int(channel_num);
		lcd_line(2);
		lcd_str("VAL:");
		lcd_int(max_val);
		delay_ms(300);
	}
}
