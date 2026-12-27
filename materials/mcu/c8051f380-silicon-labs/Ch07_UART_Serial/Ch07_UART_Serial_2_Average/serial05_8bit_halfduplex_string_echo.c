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
	char rx;
	U8 index=0;
	char buffer[17];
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
	lcd_strln(1,"TYPE + ENTER");
	while(1){
		rx=UART0_Receive();
		if((rx==13)||(index>=15)){
			buffer[index]=0;
			UART0_SendString("ECHO:");
			UART0_SendString(buffer);
			UART0_SendString("\r\n");
			lcd_clr();
			lcd_strln(1,"RX STRING");
			lcd_strln(2,buffer);
			index=0;
		}
		else{
			buffer[index]=rx;
			index++;
		}
	}
}
