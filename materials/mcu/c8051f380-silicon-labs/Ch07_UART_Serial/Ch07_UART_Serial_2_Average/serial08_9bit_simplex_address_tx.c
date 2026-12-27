#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

void UART0_Transmit9(U8 dat,U8 bit9)
{
	TB80=bit9;
	SBUF0=dat;
	while(!TI0);
	TI0=0;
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
	SCON0=0xC0; //9-bit transmit
	TI0=0;
	lcd_config();
	while(1){
		UART0_Transmit9(0x33,1); //address
		UART0_Transmit9('A',0);  //data
		UART0_Transmit9('1',0);  //data
		lcd_clr();
		lcd_strln(1,"9BIT TX");
		lcd_strln(2,"ADR33 DAT A1");
		delay_ms(1000);
	}
}
