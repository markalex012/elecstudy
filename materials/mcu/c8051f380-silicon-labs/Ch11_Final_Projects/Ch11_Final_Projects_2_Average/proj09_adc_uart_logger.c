#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "LCD_Func4bit.h"

sbit led=P0^5;
unsigned int adc=0; char line1[17];

void main(void){
	PCA0MD    &= ~0x40; //WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull
	P0MDOUT=0x20;
	P1MDOUT=0x00;
	P2MDOUT=0xFF;
	P3MDOUT=0x00;

	FLSCL     = 0x90; //Oscillator Init
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;

	lcd_config(); XBR0=0x01; //UART0
	XBR1=0x40; //Crossbar Enable
	while(1){
		adc += 37;
	sprintf(line1,"ADC=%u",adc);
	lcd_clr();
	lcd_strln(1,line1);
	lcd_strln(2,"UART LOGGER");
	P2=(U8)adc;
	led=~led;
delay_ms(250);
	}
}
