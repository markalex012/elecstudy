#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "onewire.h"
#include "ds18b20.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
U8 rom1[8]={0x28,0,0,0,0,0,0,0}; U8 rom2[8]={0x28,0,0,0,0,0,0,0}; S16 t1; S16 t2; char line1[17]; char line2[17];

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
		if(ds18b20_read_temp10_match_rom(rom1,&t1) && ds18b20_read_temp10_match_rom(rom2,&t2)){
	sprintf(line1,"T1=%d.%1dC",t1/10,t1%10);
	sprintf(line2,"T2=%d.%1dC",t2/10,t2%10);
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,line2);
	led=0;
}
else{
	led=1;
}
delay_ms(500);
	}
}
