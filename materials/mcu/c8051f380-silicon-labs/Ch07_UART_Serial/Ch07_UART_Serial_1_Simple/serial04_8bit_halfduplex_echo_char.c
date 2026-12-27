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

char UART0_Receive(void)
{
	while(!RI0);
	RI0=0;
	return SBUF0;
}

void main(void){
	char rx;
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
	SCON0=0x50; //8-bit half duplex
	TI0=0;
	RI0=0;
	lcd_config();
	while(1){
		rx=UART0_Receive();
		UART0_Transmit(rx);
		lcd_clr();
		lcd_strln(1,"RX/TX CHAR");
		lcd_line(2);
		lcd_char(rx);
	}
}
