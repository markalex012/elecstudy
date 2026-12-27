#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#define usec 8  // delay clk 1/2T
// Fin = 48MHz / 12 = 4MHz
// Fout = 4MHz / 4000  = 1000Hz; T = 1ms
sbit SCL=P1^0;
sbit SDA=P1^1;



// Starts I2C serial transfer
void i2c_start(void){
	SDA=1;
	SCL=1;
	delay_us(usec);
	SDA=0;
	delay_us(usec);
	SCL=0;
}

// Stops I2C serial transfer 
void i2c_stop(void){
	SDA=0;
	SCL=1;
	delay_us(usec);
	SDA=1;
	delay_us(usec);
}


bit i2c_writebyte(U8 outchar){
    bit ack;
	U8 i;
	// Write 8 bits 
   for(i=0;i<8;i++)	{
	     outchar=outchar<<1;
           SDA=CY;
  	      delay_us(usec);
		SCL=1;
		delay_us(usec); 
		SCL=0; 	
	}

	delay_us(usec);
	// Get ACK bit 
	SDA=1;
	SCL=1;
	delay_us(usec);
	ack=SDA;	
	SCL=0;
	delay_us(usec);
	return(ack);	
}


U8 i2c_readbyte(bit ask_master) {
	U8 i2cData=0,i;

	SDA=1;
	for(i=7 ; i!=0xff ; i--){
		SCL=1; 
		delay_us(usec);  
		//bit7_i2c=SDA;
		if(SDA)
  		 i2cData|=1<<i;
		SCL=0;  
		delay_us(usec);
	}

	// Acknowledge sender if this is not the last byte. 
	SDA=ask_master;
	delay_us(usec);
	SCL=1;
	delay_us(usec); 
	SCL=0;
	delay_us(usec);
	return(i2cData);
}

void delay_ms(unsigned short ms)
{
	while (ms > 0)
	{
    TMR3CN = 0;
		TMR3H = 0xF0;
		TMR3L = 0x60;
    TMR3CN |= 0x04;
    do
		{
			ACC = TMR3CN;
		} while (~ACC_7);
		ms--;
	}
  TMR3CN = 0;
}

// Fin = 48MHz / 12 = 4MHz
// Fout = 4MHz / (us * 4); T = 1us
void delay_us(unsigned short us)
{
	TMR3CN = 0;
	us <<= 2;
	us = 0x10000 - us;
	TMR3H = (unsigned char)(us >> 8);
	TMR3L = (unsigned char)us;
	TMR3CN |= 0x04;
	do
	{
		ACC = TMR3CN;
	} while (~ACC_7);
	TMR3CN = 0;
}
