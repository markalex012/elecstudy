#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
sbit Red=P0^0;
sbit Yellow=P0^1;
sbit Green=P0^2;
sbit sw0=P1^0;
void main(void){
	U16 i ;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P1MDOUT=0; // 0000 0000
	P0MDOUT=0x7; // 0000 0111
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	
			FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
	P1=0x1;// 0000 0001 work on 0 //0000 1xxx enable open drain pin
		XBR1=0x40; //Crossbar Enable
	while(1){
		if(sw0==1)
		{
	Red=0;
	delay_ms(4000);
	Yellow=0;
	delay_ms(1000);
	Red=1;
	Yellow=1;
	delay_ms(500);
	Green=0;
	delay_ms(4000);
	for(i=0;i<5;i++)
		{
			Green=0;
			delay_ms(500);
			Green=1;
			delay_ms(500);
		}
		Yellow=0;
	delay_ms(1000);
		Yellow=1;
	delay_ms(500);
	}
		else
		{
			for(i=0;i<5;i++)
			{
			Yellow=0;
	delay_ms(300);
		Yellow=1;
	delay_ms(300);
			}
		}
		
	   	   
   }                   
}
//======================================
