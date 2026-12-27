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

U8 UART0_Receive9(U8 *bit9)
{
	while(!RI0);
	*bit9=RB80;
	RI0=0;
	return SBUF0;
}

void main(void){
	U8 b9;
	U8 addr;
	U8 data_rx;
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
	SCON0=0xF0; //9-bit + MCE + REN
	TI0=0;
	RI0=0;
	lcd_config();
	lcd_strln(1,"WAIT ADR=51");
	while(1){
		addr=UART0_Receive9(&b9);
		if((b9==1)&&(addr==0x33)){
			MCE0=0; //now allow data frames
			lcd_clr();
			lcd_strln(1,"MY ADDRESS");
			lcd_strln(2,"ADDR 51 HEX");
			data_rx=UART0_Receive9(&b9);
			lcd_clr();
			lcd_line(1);
			lcd_str("DATA:");
			lcd_int(data_rx);
			lcd_strln(2,"SEND ACK");
			UART0_Transmit9('K',0);
			MCE0=1; //back to address filter
		}
	}
}
