#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit led=P0^5;
void main(void){
    PCA0MD    &= ~0x40; //WD Disable
    	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=0x20; // 0010 0000
	P1MDOUT=0; // 0000 0000
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	
			FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;

		XBR1=0x40; //Crossbar Enable
	while(1){
	led=~led;
		delay_ms(1000);
		
	   	   
   }                   
}
//======================================
