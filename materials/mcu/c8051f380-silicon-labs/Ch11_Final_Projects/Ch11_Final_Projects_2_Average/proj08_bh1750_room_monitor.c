#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "LCD_Func4bit.h"
#include "i2c_soft.h"
#include "i2c_devices.h"

sbit led=P0^5;
U8 lux[2]; char line1[17];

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

	lcd_config(); bh1750_start_continuous();
	XBR1=0x40; //Crossbar Enable
	while(1){
		delay_ms(180);
if(i2c_read_regs(I2C_ADDR_BH1750,0x00,lux,2)){
	sprintf(line1,"LIGHT %02X %02X",lux[0],lux[1]);
	lcd_clr();
	lcd_strln(1,line1);
	if(lux[0]>0x10) lcd_strln(2,"BRIGHT ROOM");
	else lcd_strln(2,"DARK ROOM  ");
	led=(lux[0]>0x10)?0:1;
}
else{
	led=1;
}
delay_ms(400);
	}
}
