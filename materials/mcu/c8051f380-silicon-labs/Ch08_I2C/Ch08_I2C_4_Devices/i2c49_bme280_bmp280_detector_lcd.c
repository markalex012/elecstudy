#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
U8 id; char line1[17];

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
		if(i2c_read_reg(I2C_ADDR_BME280,0xD0,&id)){
	sprintf(line1,"CHIP ID=%02X",id);
	lcd_clr();
	lcd_strln(1,line1);
	if(id==0x60) lcd_strln(2,"BME280 READY");
	else if(id==0x58) lcd_strln(2,"BMP280 READY");
	else lcd_strln(2,"UNKNOWN CHIP ");
	led = 0;
}
else{
	lcd_clr();
	lcd_strln(1,"BME/BMP ERROR");
	lcd_strln(2,"CHECK SENSOR");
	led = 1;
}
delay_ms(500);
	}
}
