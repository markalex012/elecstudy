#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "onewire.h"
#include "ds18b20.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
S16 temp10; static S16 tmin=1000; static S16 tmax=-500; char line1[17]; char line2[17];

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
		if(ds18b20_read_temp10(&temp10)){
	if(temp10<tmin) tmin=temp10;
	if(temp10>tmax) tmax=temp10;
	sprintf(line1,"MIN=%d.%1d C",tmin/10,tmin%10);
	sprintf(line2,"MAX=%d.%1d C",tmax/10,tmax%10);
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,line2);
	led=0;
}
else{
	led=1;
}
delay_ms(400);
	}
}
