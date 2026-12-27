#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions

sbit sw=P1^0;
void main(void){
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
		       //.gfe dcba
	P0=0xc0; //1100 0000 "0"
	delay_ms(1000);
	P0=0xf9;  //1111 1001 "1"
	delay_ms(1000);
  P0=0xa4; //1010 0100 "2"
	delay_ms(1000);
  P0=0xb0; //1011 0000 "3"
	delay_ms(1000);	
	P0=0x99; //1001 1001 "4"
	delay_ms(1000);
	P0=0x92; //10010010 "5"
	delay_ms(1000);
  P0=0x82; //1000 0010 "6"
	delay_ms(1000);
  P0=0xf8;  //1111 1000 "7"
	delay_ms(1000);	
  P0=0x80; //1000 0000 "8"
	delay_ms(1000);
  P0=0x90; //1001 0000 "9"
	delay_ms(1000);		
}
else
{
P1=0xff;
	delay_ms(20);
}	
   }                   
}
//======================================
