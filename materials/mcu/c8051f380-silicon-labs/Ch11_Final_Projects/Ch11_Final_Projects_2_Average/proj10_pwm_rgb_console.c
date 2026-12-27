#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
U8 level=0;

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x00;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	lcd_config();
	XBR1=0x40; //Crossbar Enable
	while(1){
		lcd_clr();
lcd_strln(1,"RGB DEMO");
if(level<85) lcd_strln(2,"RED MODE");
else if(level<170) lcd_strln(2,"GREEN MODE");
else lcd_strln(2,"BLUE MODE");
level += 40;
P2 = level;
led = ~led;
delay_ms(300);
	}
}
