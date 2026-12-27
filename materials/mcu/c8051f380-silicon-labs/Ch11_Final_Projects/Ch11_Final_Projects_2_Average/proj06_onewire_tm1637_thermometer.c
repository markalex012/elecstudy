#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "onewire.h"
#include "ds18b20.h"
#include "tm1637_7seg.h"

sbit led=P0^5;
S16 temp10; U16 shown;

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x03;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	setBrightness(0x0f);
	XBR1=0x40; //Crossbar Enable
	while(1){
		if(ds18b20_read_temp10(&temp10)){
	if(temp10<0) shown=0;
	else shown=(U16)temp10;
	writedigits(shown,1);
	led=0;
}
else{
	led=1;
}
delay_ms(400);
	}
}
