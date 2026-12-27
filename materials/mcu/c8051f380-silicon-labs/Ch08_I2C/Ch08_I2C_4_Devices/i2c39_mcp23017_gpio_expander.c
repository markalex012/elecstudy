#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"

sbit led=P0^5;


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
		i2c_write_reg(I2C_ADDR_MCP23017,0x00,0x00);
i2c_write_reg(I2C_ADDR_MCP23017,0x12,0x55);
led=0;
delay_ms(300);
i2c_write_reg(I2C_ADDR_MCP23017,0x12,0xAA);
led=1;
delay_ms(300);
	}
}
