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

void UART0_SendString(char text[])
{
	U8 i=0;
	while(text[i]){
		UART0_Transmit(text[i]);
		i++;
	}
}

void main(void){
	char cmd;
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
	lcd_strln(1,"CMD L R S ?");
	while(1){
		cmd=UART0_Receive();
		lcd_clr();
		lcd_strln(1,"COMMAND:");
		lcd_line(2);
		lcd_char(cmd);
		if(cmd=='L') UART0_SendString("LEFT\r\n");
		else if(cmd=='R') UART0_SendString("RIGHT\r\n");
		else if(cmd=='S') UART0_SendString("STOP\r\n");
		else UART0_SendString("UNKNOWN\r\n");
	}
}
