#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "LCD_Func4bit.h"
#include "onewire.h"
#include "ds18b20.h"
#include "tm1637_7seg.h"

sbit led=P0^5;
S16 temp10; char line1[17]; U16 shown;

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x03;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	lcd_config(); setBrightness(0x0f);
	XBR1=0x40; //Crossbar Enable
	while(1){
		if(ds18b20_read_temp10(&temp10)){
	sprintf(line1,"TEMP=%d.%1d C",temp10/10,temp10%10);
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,"DUAL DISPLAY ");
	shown = (temp10<0)?0:(U16)temp10;
	writedigits(shown,1);
	led=0;
}
else{
	led=1;
}
delay_ms(400);
	}
}
