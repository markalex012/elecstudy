#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions


void main(void){
	int i,j;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=0xff; // 1111 1111
	P1MDOUT=3;
	P0=0;
	
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;

		XBR1=0x40; //Crossbar Enable
	while(1){
		       //.gfe dcba
	for(i=0;i<100;i++)
		{
			for(j=0;j<100;j++)
			{
				P1=0x1;
				P0=i%10;
				delay_ms(4);
				P1=0x2;
				P0=i/10;
				delay_ms(4);
			}
		}
			   	   
   }                   
}
//======================================
