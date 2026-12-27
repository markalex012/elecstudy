#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
void show_num(U16 num);
sbit swU=P2^0;
sbit swD=P2^1;
void main(void){
	
	
	U16 i;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=0xff; // 1111 1111
	P1MDOUT=0xf; // 0000 1111
	P2MDOUT=0; //0000 0000
	
	P2=0x3; //0000 0011 enable open drain pin
	
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;

		XBR1=0x40; //Crossbar Enable
	i=0;
	while(1){
		show_num(i);
		if(swU==1&&swD==0&&i<9999)
			i++;
		else 
			if(swU==0&&swD==1&&i>0)
			i--;
	
    
		
}
	}

	void show_num(U16 i)
	{
		U8 j,k;
		U8 arr[]={0x3f, 0x6,0x5b, 0x4f, 0x66,0x6d,0x7d,0x7, 0x7f, 0x6f}; 
		for(k=0;k<5;k++)
		{
		for(j=0;j<10;j++)
			{
			P1=8;
			P0=arr[i/1000];
	delay_ms(20);	
			P1=P1>>1;
				P0=arr[i%1000/100];
			delay_ms(20);	
			P1=P1>>1;
				P0=arr[i%100/10];
			delay_ms(20);
			P1=P1>>1;
				P0=arr[i%10];
			delay_ms(20);
	    } 
			
		}
	}
//======================================
