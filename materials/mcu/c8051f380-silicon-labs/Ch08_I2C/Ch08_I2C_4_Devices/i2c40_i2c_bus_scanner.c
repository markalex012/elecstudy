#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"


sbit led=P0^5;
U8 addr;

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
		for(addr=0x08; addr<0x78; addr++){
	if(i2c_device_present(addr)){
		P2 = addr;
		led = 0;
		delay_ms(250);
		led = 1;
		delay_ms(250);
	}
}
delay_ms(500);
	}
}
