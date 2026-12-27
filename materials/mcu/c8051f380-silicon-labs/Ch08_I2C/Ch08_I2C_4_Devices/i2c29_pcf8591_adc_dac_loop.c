#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"

sbit led=P0^5;
U8 data[2]; U8 adc;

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
		data[0]=0x40;
data[1]=0x00;
i2c_write_data(I2C_ADDR_PCF8591,data,2);
if(i2c_read_regs(I2C_ADDR_PCF8591,0x40,data,2)){
	adc=data[1];
	P2=adc;
}
led=~led;
delay_ms(150);
	}
}
