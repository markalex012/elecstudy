#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"

sbit led=P0^5;
U8 data[2];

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
		bh1750_start_continuous();
delay_ms(180);
if(i2c_read_regs(I2C_ADDR_BH1750,0x00,data,2)){
	if(data[0]>0x10) led=0;
	else led=1;
}
else{
	led=1;
}
delay_ms(200);
	}
}
