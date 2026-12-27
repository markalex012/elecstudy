//Port 0 - P0^0 P0^1 P0^2 PWM ; P0^3 0x11,P0^4 0x12 - analog ; SPI Special Port
//Port 1 - P1^0 SCL, P1^1 SDA; P1^2 0x14, P1^3 0x16, P1^6 0x17, P1^7 0x18 - analog
//Port 2 - Digital In/Out
//Port 3 - TFT Touch SD
//Port 4 - Special Port - keyboard, LCD 16x2 
#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "LCD_Func4bit.h"
#include "functions.h"  //header for all basic and future functions

void main(void){
    PCA0MD    &= ~0x40; //WD Disable
    PCA0MD    = 0x00; 	//WD Disable
	//Out Mode Input  0- Open Drain // Output 1-PushPull 
	P0MDOUT=1; // 0000 0001
	P1MDOUT=1; // 0000 0001
	P2MDOUT=0; // 0000 0000
	P3MDOUT=0; // 0000 0000
	
	P0MDIN=0xff; // 1111 1111  //Analog -0 /Digital -1
	P1MDIN=0xff; // 1111 1111  //Analog -0 /Digital -1

		FLSCL     = 0x90; //Oscillator Init 
    CLKSEL    = 0x03;	
		OSCICN    = 0xC3;
	XBR1=0x40; //Crossbar Enable
	
		lcd_config() ;
    lcd_clr();
    lcd_line(0);
    lcd_char('A');
	delay_ms(5000);
    lcd_str(" Hello ");
		delay_ms(5000);
	  lcd_strln(1," Hello ");
		delay_ms(5000);
		lcd_clr();
		lcd_line(0);
    lcd_int(35);
		delay_ms(5000);
		lcd_line(1);
    lcd_float(3.14);
		delay_ms(5000);
	while(1){
	
		delay_ms(1000);
	   	   
   }                   
}
//======================================
