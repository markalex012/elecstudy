#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
char line1[17]; char line2[17]; bit rtc_ok; bit eep_ok; bit light_ok;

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
		rtc_ok   = i2c_device_present(I2C_ADDR_DS3231);
eep_ok   = i2c_device_present(I2C_ADDR_AT24C02);
light_ok = i2c_device_present(I2C_ADDR_BH1750);
	sprintf(line1,"RTC:%u EE:%u",rtc_ok,eep_ok);
	sprintf(line2,"LUX:%u OLED:%u",light_ok,i2c_device_present(I2C_ADDR_SSD1306));
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,line2);
	led = (rtc_ok && eep_ok) ? 0 : 1;
delay_ms(500);
	}
}
