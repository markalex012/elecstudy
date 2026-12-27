#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "main.h"

void testColor(void);
void testFont(void);
void testPicture(void);
void testShape(void);

volatile unsigned short m_ms = 0;
volatile unsigned char m_sec = 0;
volatile unsigned char m_min = 0;
volatile unsigned char m_hour = 0;

char buf_prn[40];
int x;
void main(void)
{
	Init_Device();
	initTFT();

	while(1)
	{
				testColor();
				testFont();
				testPicture();
				testShape();
	}
}

void testColor(void)
{
	TFT_fillScreen(RED);
	delay_ms(1000);
	TFT_fillScreen(GREEN);
	delay_ms(1000);	
	TFT_fillScreen(BLUE);
	delay_ms(1000);
	TFT_fillScreen(BLACK);
}

void testFont(void)
{
	TFT_fillScreen(BLACK);
	TFT_print2C(10, 10, "0 degrees", 2, WHITE, BLACK);
	delay_ms(2000);
	TFT_setRotation(1);
	TFT_print2C(10, 10, "90 degrees", 2, WHITE, BLACK);
	delay_ms(2000);
	TFT_setRotation(2);
	TFT_print2C(10, 10, "180 degrees", 2, WHITE, BLACK);
	delay_ms(2000);
	TFT_setRotation(3);
	TFT_print2C(10, 10, "270 degrees", 2, WHITE, BLACK);
	delay_ms(2000);
	
	TFT_setRotation(0);
	TFT_fillScreen(BLACK);

	TFT_print2C(20, 30, "abcd", 1, WHITE, BLACK);
	TFT_print2C(40, 30, "xyz", 2, WHITE, BLACK);
	TFT_printC(20, 60, "2.8' ILI9341 240X320", 2, YELLOW);
	TFT_printC(20, 80, "Test 2022-01-21", 3, GREEN);
	TFT_println("");
	TFT_setTextSize(2);
	TFT_setText1Color(YELLOW);
	TFT_println("ABCDabcd1234");
	TFT_println("~!@#$%^&*()_+{}:<>?/|-+.");
	delay_ms(2000);

}

void testPicture(void)
{
	TFT_fillScreen(BLACK);	
	TFT_DrawBitmap16(100, 90, gImage_ort);
	delay_ms(1000);
}

void testShape(void)
{
	TFT_fillScreen(BLACK);
	TFT_drawRect(10,20,100,100,RED); 
	TFT_fillRect(50,100,80,80,BLUE); 	
	TFT_fillRoundRect(100,150,40,40,10,YELLOW); 	
	TFT_drawCircle(120,120,30,GREEN);
	TFT_fillCircle(120,120,20,WHITE);
	TFT_drawTriangle(110,10,160,200,200,100,RED);
	TFT_fillTriangle(115,15,195,195,220,95,GREEN);
	delay_ms(1000);
}

/********************************************************************
Interrupt service routine of timer 2.
The flag bit is not automatically cleared.
********************************************************************/
void Timer2_ISR(void) interrupt INTERRUPT_TIMER2
{
	TF2H = 0;
	if (m_ms < 1000-1)
		m_ms++;
	else
	{
		m_ms = 0;
		if (m_sec < 60-1)
			m_sec++;
		else
		{
			m_sec = 0;
			if (m_min < 60-1)
				m_min++;
			{
				m_min = 0;
				if (m_hour < 24-1)
					m_hour++;
				else
					m_hour = 0;
			}
		}
	}
}
