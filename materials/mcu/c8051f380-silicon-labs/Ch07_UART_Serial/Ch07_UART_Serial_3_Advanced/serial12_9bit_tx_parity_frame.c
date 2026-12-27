#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

U8 EvenParity(U8 dat)
{
	U8 i;
	U8 ones=0;
	for(i=0;i<8;i++){
		if(dat&(1<<i)) ones++;
	}
	return (ones&1);
}

void UART0_Transmit9(U8 dat,U8 bit9)
{
	TB80=bit9;
	SBUF0=dat;
	while(!TI0);
	TI0=0;
}

void main(void){
	U8 tx8='A';
	U8 tx9;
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
	SCON0=0xC0; //9-bit TX
	TI0=0;
	lcd_config();
	while(1){
		tx9=EvenParity(tx8);
		UART0_Transmit9(tx8,tx9);
		lcd_clr();
		lcd_line(1);
		lcd_str("TX DATA:");
		lcd_char(tx8);
		lcd_line(2);
		lcd_str("PARITY:");
		lcd_int(tx9);
		tx8++;
		if(tx8>'Z')
			tx8='A';
		delay_ms(1000);
	}
}
