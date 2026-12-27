#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit swL=P1^0;
sbit swR=P1^1;

void main(void){
	U8 num,i;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P1MDOUT=0; // 0000 0000
	P0MDOUT=0xff; // 1111 1111 8 leds work on "0" 
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	P1=3; ////0000 0011 enable open drain pin
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
	
		XBR1=0x40; //Crossbar Enable
	while(1){
		if(swL==1&&swR==0)
		{
		num=1;
		for(i=0;i<8;i++)
		{
			P0=~num;
			delay_ms(1000);
			num=num<<1;
		}
	}
		if(swL==0&&swR==1)
		{
			num=0x80;
		for(i=0;i<8;i++)
		{
			P0=~num;
			delay_ms(1000);
			num=num>>1;
		}
	}
   }                   
}
//======================================
