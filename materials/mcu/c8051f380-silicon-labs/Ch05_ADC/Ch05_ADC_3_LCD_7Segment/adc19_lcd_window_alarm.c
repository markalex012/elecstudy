#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

void main(void){
	U16 adc_val;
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
		adc_val=ADC_IN(0x14);
		lcd_clr();
		lcd_line(1);
		lcd_str("ADC:");
		lcd_int(adc_val);
		lcd_line(2);
		if(adc_val<300)
			lcd_str("LOW ZONE");
		else if(adc_val<700)
			lcd_str("SAFE WINDOW");
		else
			lcd_str("HIGH ALERT");
		delay_ms(250);
	}
}
