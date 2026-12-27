#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit led=P0^0;
sbit sw= P1^0;
void main(void){
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=1; // 0000 0001
	P1MDOUT=0; // 0000 0000
	P1=1;//enable open drain pin
	
			FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;

		XBR1=0x40; //Crossbar Enable
	while(1){
		if(sw==0)
		{
	led=~led;
		delay_ms(500);
		}
	   	   
   }                   
}
//======================================
