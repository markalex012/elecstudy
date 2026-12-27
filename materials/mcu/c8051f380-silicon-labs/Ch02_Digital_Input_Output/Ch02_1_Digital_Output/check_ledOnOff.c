#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions



void main(void){
	bit flag=0;
	U8 num,i;
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
		P0MDOUT=0xff; //1-out 0 -input 1111 1111
		XBR1=0x40; //Crossbar Enable
	while(1)
		{
			num=1;
				for(i=0;i<8;i++)
			{
				P0=~num;
				delay_ms(1000);
				num=num<<1;
			}
			num=0x80; //1000 0000
				for(i=0;i<8;i++)
			{
				P0=~num;
				delay_ms(1000);
				num=num>>1;
			}
			
   }                   
}
//======================================




