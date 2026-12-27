#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions


void main(void){
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=0xff; // 1111 1111
	
	
	
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;

		XBR1=0x40; //Crossbar Enable
	while(1){
		       //.gfe dcba
	P0=0;
	delay_ms(100);	
	P0=0x3f; //0011 1111 "0"
	delay_ms(1000);
		P0=0;
	delay_ms(100);
		
	P0=0x6;  //0000 0110 "1"
	delay_ms(1000);
		P0=0;
	delay_ms(100);
		
  P0=0x5b; //0101 1011 "2"
	delay_ms(1000);
		P0=0;
	delay_ms(100);
		
  P0=0x4f; //0100 1111 "3"
	delay_ms(1000);	
		P0=0;
	delay_ms(100);
	P0=0x66; //0110 0110 "4"
	delay_ms(1000);
	P0=0;
	delay_ms(100);
	
	P0=0x6d; //0110 1101 "5"
	delay_ms(1000);
	P0=0;
	delay_ms(100);
	
  P0=0x7d; //0111 1101 "6"
	delay_ms(1000);
	P0=0;
	delay_ms(100);
	P0=0;
	delay_ms(100);
	
  P0=0x7;  //0000 0111 "7"
	delay_ms(1000);	
	P0=0;
	delay_ms(100);
	
  P0=0x7f; //0111 1111 "8"
	delay_ms(1000);
	P0=0;
	delay_ms(100);
	
  P0=0x6f; //0110 1111 "9"
	delay_ms(1000);		
	   	   
   }                   
}
//======================================
