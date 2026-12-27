#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit swL=P1^0;
sbit swR=P1^1;

void main(void){
	U16 i ;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P1MDOUT=0; // 0000 0000
	
	P0MDOUT=0xff; // 1111 1111 8 leds work on "1" 
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
	
		XBR1=0x40; //Crossbar Enable
	P1=0x3; //0000 0011 enable open drain pin
	P0=0;
	while(1){
		if(swL==1&&swR==0)
		{
			P0=1; //Initial State
		for(i=0;i<7;i++)
		{
			delay_ms(1000);
			P0=P0<<1;
	
		}
	}
		else if(swR==1&&swL==0)
		{
			P0=0x80; //Initial State
		for(i=0;i<7;i++)
		{
			delay_ms(1000);
			P0=P0>>1;
	
		}
	}
		else if(swL==1&&swR==1)
		{	
			P0=0xff;
			delay_ms(300);
			P0=0x0;
			delay_ms(300);
	   	   
   } 
		else
		{
			P0=0x0;
			delay_ms(300);
		}
 }	 
}
//======================================
