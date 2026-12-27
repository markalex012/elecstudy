#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "i2c_soft.h"
#include "i2c_devices.h"

sbit led=P0^5;
U8 i; U8 pattern=0x01;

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

	
	XBR1=0x40; //Crossbar Enable
	while(1){
		ssd1306_basic_init();
ssd1306_send_command(0xB0);
ssd1306_send_command(0x00);
ssd1306_send_command(0x10);
for(i=0;i<32;i++){
	ssd1306_send_data(pattern);
}
pattern = (pattern<<1);
if(pattern==0) pattern=0x01;
delay_ms(400);
	}
}
