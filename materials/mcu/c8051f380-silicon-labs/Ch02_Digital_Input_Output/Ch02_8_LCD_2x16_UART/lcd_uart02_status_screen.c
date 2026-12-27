#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
#include "LCD_Func4bit.h"
sbit led=P0^5;


void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x00;
	P2MDOUT=0x00;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	XBR0=0x01; //UART0
	XBR1=0x40; //Crossbar Enable
	while(1){
		lcd_config();`r`n`t`tlcd_clr();`r`n`t`tlcd_strln(1,"SERIAL READY");`r`n`t`tlcd_strln(2,"9600 8BIT");`r`n`t`tdelay_ms(1000);
	}
}
