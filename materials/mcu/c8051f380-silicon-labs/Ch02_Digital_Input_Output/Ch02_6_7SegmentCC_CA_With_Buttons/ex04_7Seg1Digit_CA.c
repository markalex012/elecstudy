#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions

sbit sw=P1^0;
void main(void){
	U8 arr[]={0xc0, 0xf9, 0xa4,  0xb0, 0x99, 0x92, 0x82, 0xf8, 0x80, 0x90};
  U8 i;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=0xff; // 1111 1111
	P1MDOUT=0;
	P1=1;  //0000 0001 enable open drain pin
	
	
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;

		XBR1=0x40; //Crossbar Enable
	while(1){
		if(sw==1)
		{
		      for(i=0;i<=9;i++)
		{
		P1=arr[i];
			delay_ms(1000);
	   
		}		
	}
else
{
P1=0xff;
	delay_ms(100);
}	
   }                   
}
//======================================
