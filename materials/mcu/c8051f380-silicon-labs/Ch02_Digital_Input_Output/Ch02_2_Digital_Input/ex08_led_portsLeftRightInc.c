#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions

sbit sw0=P1^0;
sbit sw1=P1^1;
void main(void){
	bit flag=0;
	U8 num,i;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P1MDOUT=0; // 0000 0000
	P0MDOUT=0xff; // 1111 1111 8 leds work on "1" 
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	P1=3; //OpenDrain on works on LOW
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
	
		XBR1=0x40; //Crossbar Enable
	while(1){
if(sw0==0)
{
		num=1;
		for(i=0;i<8;i++)
		{
			P0=num;
			delay_ms(1000);
			num=num<<1|1;
		}
}
if(sw1==0)
{
			num=0xff;
		for(i=0;i<8;i++)
		{
			P0=num;
			delay_ms(1000);
			num=num>>1;
		}
}
   }                   
}
//======================================
