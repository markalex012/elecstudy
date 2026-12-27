#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"


sbit led=P0^5;
U8 pos=0x20;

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

	
	XBR1=0x40; //Crossbar Enable
	while(1){
		i2c_write_reg(I2C_ADDR_PCA9685,0x00,0x20);
i2c_write_reg(I2C_ADDR_PCA9685,0x06,0x00);
i2c_write_reg(I2C_ADDR_PCA9685,0x07,0x00);
i2c_write_reg(I2C_ADDR_PCA9685,0x08,pos);
i2c_write_reg(I2C_ADDR_PCA9685,0x09,0x01);
pos = (pos==0x20) ? 0x40 : 0x20;
led = ~led;
delay_ms(800);
	}
}
