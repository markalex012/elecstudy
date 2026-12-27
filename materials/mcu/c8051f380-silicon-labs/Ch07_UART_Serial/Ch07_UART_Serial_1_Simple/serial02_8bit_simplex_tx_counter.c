#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

void UART0_Transmit(char dat)
{
	SBUF0=dat;
	while(!TI0);
	TI0=0;
}

void main(void){
	U8 count=0;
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
	SCON0=0x40; //8-bit simplex TX
	TI0=0;
	lcd_config();
	while(1){
		UART0_Transmit('0'+count);
		UART0_Transmit(' ');
		lcd_clr();
		lcd_strln(1,"TX COUNTER");
		lcd_line(2);
		lcd_str("Sent:");
		lcd_char('0'+count);
		count++;
		if(count>9) count=0;
		delay_ms(700);
	}
}
