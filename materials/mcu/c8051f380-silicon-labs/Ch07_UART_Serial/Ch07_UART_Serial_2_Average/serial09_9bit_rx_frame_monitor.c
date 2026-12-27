#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

U8 frame9;
U8 frame8;

void UART0_Receive9(void)
{
	while(!RI0);
	frame9=RB80;
	frame8=SBUF0;
	RI0=0;
}

void main(void){
	PCA0MD &= ~0x40;
	P0MDOUT=0x10;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P4MDOUT=0xFE;
	P0MDIN=0xFF;
	P1MDIN=0xFF;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR0=0x01;
	XBR1=0x40;
	TMOD=0x20;
	TH1=0x30;
	TL1=0x30;
	TR1=1;
	SCON0=0xD0; //9-bit RX enabled
	RI0=0;
	lcd_config();
	lcd_strln(1,"WAIT 9BIT RX");
	while(1){
		UART0_Receive9();
		lcd_clr();
		lcd_line(1);
		lcd_str("B9:");
		lcd_int(frame9);
		lcd_line(2);
		lcd_str("DAT:");
		lcd_int(frame8);
	}
}
