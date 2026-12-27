#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions

sbit sw=P1^0;
void main(void){
	U16 i ;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P1MDOUT=0; // 0000 0000
	P0MDOUT=0xff; // 1111 1111 8 leds work on "0" 
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	P1=1;//0000 0001 enable open drain pin
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
	
		XBR1=0x40; //Crossbar Enable
	while(1){
		if(sw==1)
		{
		P0=0xfe; //Initial State all leds off
		for(i=0;i<=7;i++)
		{
			delay_ms(1000);
			P0=P0<<1;
			P0=P0|1;
	
		}
		P0=0x7f;
		for(i=0;i<7;i++)
		{
			delay_ms(1000);
			P0=P0>>1;
			P0=P0|0x80;
		}
	delay_ms(1000);
		
	}	  
		else
			P0=0xff;	
   }                   
}
//======================================
