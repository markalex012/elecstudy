#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit swL=P0^2;
sbit led=P1^0;

void main(void){
	bit flag=0;
	  PCA0MD    &= ~0x40; //Whatchdog Disable
  //Out Mode Input  0- Open Drain // Output 1-PushPull 
	P1MDOUT=0; // 0000 0000 
	P0MDOUT=0; // 0000 0000   
	P2MDOUT=0xff; // 1111 1111
	P3MDOUT=0; // 0000 0000
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
		XBR1=0x40; //Crossbar Enable
	P0=3; //0000 0011 enable open drain pin
	TMOD=1;
	IT01CF = 0x02;
	IE=0x81;
	led=1; //work on low
	while(1);
	
}    
void Int0() interrupt 0
 {
	 EA=0;
delay_ms(50); //debounce
    led = ~led;  
EA=1;	 
 }

//======================================
