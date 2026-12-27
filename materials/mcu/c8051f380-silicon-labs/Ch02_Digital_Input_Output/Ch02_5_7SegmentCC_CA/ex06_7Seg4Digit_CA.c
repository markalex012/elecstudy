#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions


void main(void){
	U8 arr[]={0xc0, 0xf9, 0xa4,  0xb0, 0x99, 0x92, 0x82, 0xf8, 0x80, 0x90};
  U16 i,j;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=0xff; // 1111 1111
	P1MDOUT=0xf; // 0000 1111
	
	
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;

		XBR1=0x40; //Crossbar Enable
	while(1){
		      for(i=0;i<=9;i++)
		{
			
			
		}
		/*
		{
		for(i=0;i<10000;i++)
		{
			for(j=0;j<10;j++)
			{
			P1=0xf7;
			P0=arr[i]/1000;
	delay_ms(20);	
			P1=P1>>1;
				P0=arr[i]%1000/100;
			delay_ms(20);	
			P1=P1>>1;
				P0=arr[i]%100/10;
			delay_ms(20);
			P1=P1>>1;
				P0=arr[i]%10;
			delay_ms(20);
	    } 
   }   
	   
		}	*/		
   }                   
}
//======================================
