#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "tm1637_7seg.h"
//#include "functions.h"

//initsys :PCA0MD = 0x00;		P3MDOUT = 0x03;  

sbit DATA	= P3^1;
sbit CLOCK = P3^0;

const unsigned char NUMBERS[10] = {0x3F , 0x06 , 0x5B , 0x4F , 0x66 , 0x6D , 0x7D , 0x07 , 0x7F , 0x6F};


void startXfer() //__naked
{
	CLOCK = 1;
	DATA = 1;
	delay_us(5);
	DATA = 0;
	CLOCK = 0;
	delay_us(5);
	//__asm__("ret");
}

void stopXfer() //__naked
{
	CLOCK = 0;
	DATA = 0;
	delay_us(5);
	CLOCK = 1;
	DATA = 1;
	delay_us(5);
	//__asm__("ret");
}

unsigned char writeByte(unsigned char value)
{
	unsigned char i;

	for (i = 0; i < 8; i++) {
		CLOCK = 0;
		delay_us(5);
		if (value & 0x01)
			DATA = 1;
		else
			DATA = 0;
		delay_us(5);
		CLOCK = 1;
		delay_us(5);
		value >>= 1;
	}
	CLOCK = 0;
	delay_us(5);
	DATA = 1;
	CLOCK = 1;
	delay_us(5);
	return DATA;
}
void setBrightness(unsigned char val)
{
	startXfer();
	writeByte(val);
	stopXfer();
}
void writedigits(unsigned int number, unsigned char colon)
{
 unsigned char digits[4];
    
    digits[0] = NUMBERS[(number / 1000) % 10];       // Thousands
    digits[1] = NUMBERS[(number / 100) % 10];        // Hundreds
    digits[2] = NUMBERS[(number / 10) % 10];         // Tens
    digits[3] = NUMBERS[number % 10];                // Units

    // Add colon if requested
    if (colon) {
        digits[1] |= 0x80; // Set the colon bit on the 2nd digit (typical position)
    }

    // Send data to TM1637
    startXfer();
    writeByte(0x40);  // Set auto-increment mode
    stopXfer();

    startXfer();
    writeByte(0xC0);  // Start address
    writeByte(digits[0]);
    writeByte(digits[1]);
    writeByte(digits[2]);
    writeByte(digits[3]);
    stopXfer();}
void display_digit(unsigned char position, unsigned char value)
{
    startXfer();                         
    writeByte(0x44);                     
    stopXfer();                          

    startXfer();
    writeByte(0xC0 | (position & 0x03)); 
    writeByte(NUMBERS[value]);                    
    stopXfer();                          
}

void display_all(const unsigned char digits[4]) {
  char i;  
	startXfer();
	writeByte(0x40); // Command: auto-increment mode
	stopXfer();
	startXfer();
	writeByte(0xC0); // Start at address 0
	for (i = 0; i < 4; i++) 
	{
		writeByte(digits[i]);
	}
	stopXfer();
}

void clearDisplay(void) 
{
	char clear[4] = {0x00,0x00,0x00,0x00};
	display_all(clear);
}
