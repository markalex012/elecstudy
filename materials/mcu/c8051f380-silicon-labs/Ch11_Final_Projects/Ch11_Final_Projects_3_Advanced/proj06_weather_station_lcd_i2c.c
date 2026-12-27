#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "LCD_Func4bit.h"
#include "i2c_soft.h"
#include "i2c_devices.h"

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
	sprintf(line1,"BME ID=%02X",id);
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,"WEATHER NODE");
	led=0;
}
else{
	lcd_clr();
	lcd_strln(1,"BME280 ERROR");
	lcd_strln(2,"CHECK SENSOR");
	led=1;
}
delay_ms(500);
	}
}
