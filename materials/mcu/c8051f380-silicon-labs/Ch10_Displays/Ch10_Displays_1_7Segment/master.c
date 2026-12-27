#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"  //header for all basic and future functions
#include "tm1637_7seg.h"
//#include <C8051F380.h>



void main(void){
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 

P3MDOUT = 0x03;
	P1MDOUT = 0xFF;   // Make P1.0 (DIO) and P1.1 (CLK) push-pull
	XBR1 = 0x40;       // Enable crossbar
PCA0MD &= ~0x40;   // Disable watchdog timer (optional)

	
		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
	
	
	TMOD = 0x1;
	setBrightness(0x8E);
	clearDisplay();
	while(1)
	{
		//clearDisplay();
	
		display_digit(0, 8);
		
		display_digit(3, 1);
		delay_ms(500);
		clearDisplay();
		delay_ms(500);
		writedigits(1245, 0);
		delay_ms(500);
		clearDisplay();
	}
}