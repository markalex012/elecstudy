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
	char rx,tx;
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
	SCON0=0x50;
	TI0=0;
	RI0=0;
	lcd_config();
	while(1){
		rx=UART0_Receive();
		if((rx>='0')&&(rx<='8')) tx=rx+1;
		else if(rx=='9') tx='0';
		else tx='?';
		UART0_Transmit(tx);
		lcd_clr();
		lcd_strln(1,"IN OUT");
		lcd_line(2);
		lcd_char(rx);
		lcd_str(" -> ");
		lcd_char(tx);
	}
}
