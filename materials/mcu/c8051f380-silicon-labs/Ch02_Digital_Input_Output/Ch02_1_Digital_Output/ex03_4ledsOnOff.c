#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit led1=P0^0;
sbit led2=P0^1;
sbit led3=P0^2;
sbit led4=P0^3;
void main(void){
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=0xf; // 0000 0000
	P1MDOUT=0; // 0000 1111
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
	P1=0;
		XBR1=0x40; //Crossbar Enable
	while(1){
	led1 = ~led1;
	led2 = ~led1;
	led3 = led1^led2;
	led4 = ~(led1^led2);
		delay_ms(1000);
		
	   	   
   }                   
}
//======================================
