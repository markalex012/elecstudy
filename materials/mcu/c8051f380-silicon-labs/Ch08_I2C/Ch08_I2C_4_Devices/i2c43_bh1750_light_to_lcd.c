#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
U8 data[2]; char line1[17]; char line2[17];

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
if(i2c_read_regs(I2C_ADDR_BH1750,0x00,data,2)){
	sprintf(line1,"LIGHT %02X %02X",data[0],data[1]);
	if(data[0] > 0x10) sprintf(line2,"ROOM IS BRIGHT ");
	else sprintf(line2,"ROOM IS DARK   ");
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,line2);
	led = (data[0] > 0x10) ? 0 : 1;
}
else{
	lcd_clr();
	lcd_strln(1,"BH1750 ERROR");
	lcd_strln(2,"CHECK SENSOR");
	led = 1;
}
delay_ms(400);
	}
}
