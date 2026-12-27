#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions


void main(void){
	U8 arr[]={0x3f, 0x6,0x5b, 0x4f, 0x66,0x6d,0x7d,0x7, 0x7f, 0x6f}; 
	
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
		P1=0xfe;
		
	   for(i=0;i<=9;i++)
		{
			
			P0=arr[i];
			delay_ms(500);	
			
		}
		P1=P1<<1|1;
	//	P1=0xfd;
	   for(i=0;i<=9;i++)
		{
			
			P0=arr[i];
			delay_ms(500);	
			
		}
		P1=P1<<1|1;
	//	P1=0xfb;
	   for(i=0;i<=9;i++)
		{
			
			P0=arr[i];
			delay_ms(500);	
			
		}
		P1=P1<<1|1;
	//	P1=0x7;
	   for(i=0;i<=9;i++)
		{
			
			P0=arr[i];
			delay_ms(500);	
			
		}
/*		
		   for(i=0;i<10000;i++)
		{
			for(j=0;j<10;j++)
			{
			P1=8;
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
		*/
}
	}
//======================================
