#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"

U8 UART0_Receive9(U8 *bit9)
{
	while(!RI0);
	*bit9=RB80;
	RI0=0;
	return SBUF0;
}

U8 EvenParity(U8 dat)
{
	U8 i;
	U8 ones=0;
	for(i=0;i<8;i++){
		if(dat&(1<<i)) ones++;
	}
	return (ones&1);
}

void main(void){
	U8 rx8;
	U8 rx9;
	U8 parity_calc;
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
	lcd_strln(1,"9BIT PARITY RX");
	lcd_strln(2,"WAIT FRAME");
	while(1){
		rx8=UART0_Receive9(&rx9);
		parity_calc=EvenParity(rx8);
		lcd_clr();
		lcd_line(1);
		lcd_str("D:");
		lcd_int(rx8);
		lcd_str(" P:");
		lcd_int(rx9);
		lcd_line(2);
		if(rx9==parity_calc)
			lcd_str("FRAME OK");
		else
			lcd_str("PARITY ERROR");
	}
}
