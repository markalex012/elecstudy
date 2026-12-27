#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "onewire.h"
#include "ds18b20.h"


sbit led=P0^5;
S16 t[10]; S16 tmin=10000; S16 tmax=-10000; S32 sum=0; U8 i;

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
		sum=0; tmin=10000; tmax=-10000;
for(i=0;i<10;i++){
	ds18b20_read_temp10(&t[i]);
	sum += t[i];
	if(t[i]<tmin) tmin=t[i];
	if(t[i]>tmax) tmax=t[i];
}
sum = sum - tmin - tmax;
P2 = (U8)((sum/8) & 0xFF);
led=0;
delay_ms(300);
	}
}
