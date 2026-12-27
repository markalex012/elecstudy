#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
U8 sec; U8 min; U8 hour; char line1[17]; char line2[17];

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
		if(i2c_read_reg(I2C_ADDR_DS3231,0x00,&sec) && i2c_read_reg(I2C_ADDR_DS3231,0x01,&min) && i2c_read_reg(I2C_ADDR_DS3231,0x02,&hour)){
	sprintf(line1,"H=%02bX M=%02bX",hour,min);
	sprintf(line2,"S=%02bX RTC OK ",sec);
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,line2);
	led = 0;
}
else{
	lcd_clr();
	lcd_strln(1,"RTC NOT FOUND");
	lcd_strln(2,"CHECK WIRING");
	led = 1;
}
delay_ms(500);
	}
}
