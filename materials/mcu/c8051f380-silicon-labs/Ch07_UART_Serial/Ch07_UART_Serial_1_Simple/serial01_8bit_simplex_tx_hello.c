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

void UART0_SendString(char text[])
{
	U8 i=0;
	while(text[i]){
		UART0_Transmit(text[i]);
		i++;
	}
}

void main(void){
	PCA0MD &= ~0x40;
	P0MDOUT=0x10; //TX0 push-pull on P0.4
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;
	P4MDOUT=0xFE; //LCD
	P0MDIN=0xFF;
	P1MDIN=0xFF;
	FLSCL=0x90;
	CLKSEL=0x03;
	OSCICN=0xC3;
	XBR0=0x01; //UART0 on crossbar
	XBR1=0x40;
	TMOD=0x20; //Timer1 mode2
	TH1=0x30;
	TL1=0x30;
	TR1=1;
	SCON0=0x40; //8-bit, transmit only
	TI0=0;
	lcd_config();
	while(1){
		lcd_clr();
		lcd_strln(1,"TX HELLO");
		lcd_strln(2,"UART0 8BIT");
		UART0_SendString("HELLO\r\n");
		delay_ms(1000);
	}
}
