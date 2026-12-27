#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "LCD_Func4bit.h"
#include "i2c_soft.h"
#include "i2c_devices.h"
#include "onewire.h"
#include "ds18b20.h"

sbit led=P0^5;
S16 temp10; U8 sec; char line1[17]; char line2[17];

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
		if(ds18b20_read_temp10(&temp10) && i2c_read_reg(I2C_ADDR_DS3231,0x00,&sec)){
	sprintf(line1,"T=%d.%1dC S=%02bX",temp10/10,temp10%10,sec);
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,"I2C+1WIRE OK ");
	led=0;
}
else{
	lcd_clr();
	lcd_strln(1,"SENSOR ERROR");
	lcd_strln(2,"CHECK BUSES ");
	led=1;
}
delay_ms(500);
	}
}
