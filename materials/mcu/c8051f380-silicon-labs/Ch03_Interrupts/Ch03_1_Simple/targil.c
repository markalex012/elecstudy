#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions

void main(void){
	unsigned char state,i;
	  PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P1MDOUT=0x1f; // 0001 1111 led work on "1"
	
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	//48 MHz internal
		OSCICN    = 0xC3;
	
		XBR1=0x40; //Crossbar Enable
	
	P1=0;
	while(1)
	{

		
		state=0x1; //0000 0001
		for(i=0; i<4; i++)
		{
			P1=state;  //state=0000 0001
			delay_ms(1000);
			state=state<<1;
			
		}
		state=0x80; //1000 0000
		for(i=0; i<4; i++)
		{
			P1=state;  //state=1000 0000
			delay_ms(1000);
			state=state>>1;
			
		}
	}
	
}    


//======================================
