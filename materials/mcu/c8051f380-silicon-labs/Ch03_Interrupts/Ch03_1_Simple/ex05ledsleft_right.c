#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit sw0=P0^3;
sbit sw1=P0^7;
unsigned char state;

void main(void){
	
	  PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P1MDOUT=0xff; // 0000 0001 led work on "0"
	P0MDOUT=0; // 0000 0000   
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
		XBR1=0x40; //Crossbar Enable
	P0=0x88; //1000 1000 enable open drain pin
	TMOD=5;
	IT01CF = 0x73; //0111 0011
	IE=0x85;
	state=1; //work on low
	while(1);
	
}    
void Int0() interrupt 0
 {
	 EA=0;
delay_ms(500); //debounce
    if(state!=0x80)
state=state<<1;
P1=~state;		
EA=1;	 
 }
 
void Int1() interrupt 2
 {
	 EA=0;
delay_ms(500); //debounce
    if(state!=0x1)
state=state>>1;
P1=~state;		
EA=1;	 
 }
//======================================
