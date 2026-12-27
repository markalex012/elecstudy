#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include <stdio.h>
#include "functions.h" 
/*
01	Clear display screen
02	Return home
04	Decrement cursor (shift cursor to left)
06	Increment cursor (shift cursor to right)
05	Shift display right
07	Shift display left
08	Display OFF, cursor OFF
OC	Display ON, cursor OFF
0E	Display ON, cursor blinking
0F	LCD ON, cursor ON
28  FOUR_BIT_MODE  2 lines and 5x7 matrix      
38	EIGHT_BIT_MODE 2 lines and 5x7 matrix
3C	Activate second line
80	Force cursor to beginning of first line
83	Cursor line 1 position 3
C0	Force cursor to beginning of second line
C1	Jump to second line, position 1
C2	Jump to second line, position 2
*/
// D7 4.7 D6 4.6  D5 4.5 D4 4.4 E 4.3 R/W 4.2 RS 4.1 0 4.0  
#define Set_LCD_RS() P4|=0x02
#define Clear_LCD_RS() P4&=(~0x02)

#define Set_LCD_RW() P4|=0x04
#define Clear_LCD_RW() P4&=(~0x04)

#define Set_LCD_EN() P4|=0x08
#define Clear_LCD_EN() P4&=(~0x08)
xdata char str[16];

void send_command (char cmd)
{
	P4=P4&0x0f|cmd&0xf0;
	Clear_LCD_RS();
	Clear_LCD_RW();
	Set_LCD_EN();
	delay_ms(1);
	Clear_LCD_EN();
	delay_ms(2);
	P4=P4&0x0f|cmd<<4;
	Set_LCD_EN();
	delay_ms(1);
	Clear_LCD_EN();
	delay_ms(5);
}

void send_data (unsigned char dat)
{
	P4=P4&0x0f|dat&0xf0;
	Set_LCD_RS();
	Clear_LCD_RW();
	Set_LCD_EN();
	delay_ms(1);
	Clear_LCD_EN();
	delay_ms(2);
	P4=P4&0x0f|dat<<4;
	Set_LCD_EN();
	delay_ms(1);
	Clear_LCD_EN();
	delay_ms(5);
}

void lcd_config()
{
	delay_ms(20);
	send_command(0x2);
	send_command(0x28);
	send_command(0x0c);
	send_command(0x06);
	send_command(0x01);
	send_command(0x80);
	delay_ms(20); 
}
void lcd_clr()
{
	send_command(0x01);
	delay_ms(10);                     
	send_command(0x80);
	delay_ms(10);
}
void lcd_line(char line_number)
{
	switch(line_number)
	{
	case 1:
		send_command(0x80);  
		break;
	case 2:
		send_command(0xc0);  	
		break;
	}
	delay_us(50);
}
void lcd_char(char character)
{
	send_data(character);
	delay_us(50);
}
void lcd_str(char text[])
{
	int i=0;
	while(text[i] && (i<16))
	{
		send_data(text[i]);
		delay_us(50);
		i++;
	}
}
void lcd_strln(unsigned char line_number,char text[])
{
	lcd_line(line_number);
	lcd_str(text);
}
void lcd_int(int num)
{
	sprintf(str,"%d ",num);
	lcd_str(str);
}
void lcd_float(float num)
{
	sprintf(str,"%f ",num);
	lcd_str(str);
}
