#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"

sbit led=P0^5;
U8 frame[3]; U8 data[6];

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
		frame[0]=0xAC;
frame[1]=0x33;
frame[2]=0x00;
i2c_write_data(I2C_ADDR_AHT10,frame,3);
delay_ms(100);
if(i2c_read_regs(I2C_ADDR_AHT10,0x00,data,6)){
	if((data[1] & 0x80)==0) led=0;
	else led=1;
}
else{
	led=1;
}
delay_ms(250);
	}
}
