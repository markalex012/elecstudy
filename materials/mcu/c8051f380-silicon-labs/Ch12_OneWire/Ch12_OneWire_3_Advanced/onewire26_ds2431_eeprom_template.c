#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "onewire.h"
#include "ds18b20.h"


sbit led=P0^5;
U8 byte1;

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
		if(ow_reset()){
	ow_skip_rom();
	ow_write_byte(0xF0);
	byte1 = ow_read_byte();
	P2=byte1;
	led=0;
}
else{
	led=1;
}
delay_ms(300);
	}
}
