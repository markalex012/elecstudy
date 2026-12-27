#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
U8 value; char line1[17];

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
		at24c02_write_byte(0x20,0x5A);
if(at24c02_read_byte(0x20,&value)){
	sprintf(line1,"EEPROM=%02X",value);
	lcd_clr();
	lcd_strln(1,line1);
	if(value==0x5A) lcd_strln(2,"SAVE OK");
	else lcd_strln(2,"SAVE FAIL");
	led = (value==0x5A) ? 0 : 1;
}
else{
	lcd_clr();
	lcd_strln(1,"EEPROM ERROR");
	lcd_strln(2,"CHECK 24C02");
	led = 1;
}
delay_ms(500);
	}
}
