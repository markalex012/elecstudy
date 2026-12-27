#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit LED1=P0^0;
sbit LED2=P0^1;
sbit sw1=P1^0;
sbit sw2=P1^1;
void main(void){
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=3; // 0000 0011
	P1MDOUT=0; // 0000 0000
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	P1=0x3; //0000 0011 enable open drain pin
	FLSCL     = 0x90; //Oscillator Init 
    	CLKSEL    = 0x03;	
	OSCICN    = 0xC3;
P0=0;
	XBR1=0x40; //Crossbar Enable
	while(1)
		{
			if(sw1==0)
			{
	LED1 = 1;
delay_ms(500);
LED1 = 0;
delay_ms(500);
			}
			if(sw2==0)
			{
LED2 = 1;
delay_ms(500);
LED2 = 0;
delay_ms(500);	
			}				
   }                   
}
//======================================
