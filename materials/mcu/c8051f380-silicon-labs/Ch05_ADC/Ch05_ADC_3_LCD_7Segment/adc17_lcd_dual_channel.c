#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

void main(void){
	U16 ch1,ch2,diff;
	PCA0MD &= ~0x40;
	P0MDOUT=0x00;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P4MDOUT=0xFE;
	P0MDIN=0xFF;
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
		ch1=ADC_IN(0x14);
		ch2=ADC_IN(0x16);
		lcd_clr();
		lcd_line(1);
		lcd_str("A:");
		lcd_int(ch1);
		lcd_str(" B:");
		lcd_int(ch2);
		lcd_line(2);
		if(ch1>ch2){
			diff=ch1-ch2;
			lcd_str("A>B by ");
		}
		else{
			diff=ch2-ch1;
			lcd_str("B>A by ");
		}
		lcd_int(diff);
		delay_ms(300);
	}
}
