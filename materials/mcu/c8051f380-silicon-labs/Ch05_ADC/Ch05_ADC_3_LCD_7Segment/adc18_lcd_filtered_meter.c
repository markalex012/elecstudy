#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

void main(void){
	U16 sample;
	U16 max_val,min_val,final_adc;
	U32 sum;
	U8 i;
	PCA0MD &= ~0x40;
	P0MDOUT=0x00;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P4MDOUT=0xFE;
	P0MDIN=0xFF;
	P1MDIN=0xFB;
	AMX0N=0x1F;
	ADC0CN=0x80;
	REF0CN=0x08;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR1=0x40;
	lcd_config();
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
		final_adc=(U16)((sum-max_val-min_val)/8);
		lcd_clr();
		lcd_line(1);
		lcd_str("AVG:");
		lcd_int(final_adc);
		lcd_line(2);
		lcd_str("MIN:");
		lcd_int(min_val);
		lcd_str(" MAX:");
		lcd_int(max_val);
		delay_ms(300);
	}
}
