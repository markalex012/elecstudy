#ifndef __TFT_SPI_H
#define __TFT_SPI_H

#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include <stdio.h>
#include "math.h"
#include "timer3_delay.h"
#include "fonts.h"

sbit TFT_SCL   = P3^0;
sbit TFT_SDI   = P3^1;
sbit TFT_SDO   = P3^2;
sbit TFT_DC    = P3^3;
sbit TFT_CS    = P3^4;
sbit TFT_RESET = P3^5;

#define up2down        1
#define down2up		     2
#define right2left     3
#define left2right	   4
/*
#define U8   unsigned char
#define U16  unsigned int
#define U32  unsigned long
#define S8   char
#define S16  int
#define S32  long	
*/
#define WHITE         	 0xFFFF
#define BLACK         	 0x0000	  
#define BLUE             0x001F  
#define BRED             0XF81F
#define GRED             0XFFE0
#define GBLUE            0X07FF
#define RED           	 0xF800
#define MAGENTA       	 0xF81F
#define GREEN         	 0x07E0
#define CYAN          	 0x7FFF
#define YELLOW        	 0xFFE0
#define BROWN            0XBC40 
#define BRRED            0XFC07 
#define GRAY             0X8430
#define DARKBLUE      	 0X01CF	
#define LIGHTBLUE      	 0X7D7C	
#define GRAYBLUE       	 0X5458 
#define LIGHTGREEN     	 0X841F 
#define LGRAY            0XC618 
#define LGRAYBLUE        0XA651 
#define LBBLUE           0X2B12 
#define BLUE2            0x051F
#define PINK             0xF81F
#define NAVY             0x000F      /*   0,   0, 128 */
#define DARKGREEN        0x03E0      /*   0, 128,   0 */
#define DARKCYAN         0x03EF      /*   0, 128, 128 */
#define MAROOM           0x7800      /* 128,   0,   0 */
#define PURPLE           0x780F      /* 128,   0, 128 */
#define OLIVE            0x7BE0      /* 128, 128,   0 */
#define LIGHTGREY        0xC618      /* 192, 192, 192 */
#define DARKGREY         0x7BEF      /* 128, 128, 128 */
#define ORANGE           0xFD20      /* 255, 165,   0 */
#define GREENYELLOW      0xAFE5      /* 173, 255,  47 */

#define swap(a,b) {unsigned short t=a; a=b; b=t;}

typedef struct
{
	unsigned short width;
	unsigned short height;
	unsigned short fontColor;
	unsigned short fontBackground;
	unsigned char fontWithbackgrount;
	unsigned char fontSize;
	unsigned char rotation;
	int x;
	int y;
} TFT_dev;

typedef struct
{
	unsigned char en;
	int x1;
	int y1;
	int x2;
	int y2;
} BTN_dev;

void setPrint(U8 target);// 0-TFT , 1- uart

/**********************************************************/
void TFT_print(char *s);
void TFT_println(char *s);
void TFT_printC(int x, int y, char *s, unsigned char fSize, 
	unsigned short fColor);
void TFT_print2C(int x, int y, char *s, unsigned char fSize, 
	unsigned short fColor, unsigned short bColor);
void TFT_printCenter(int x, int y, char *s, unsigned char fSize,
	unsigned short fColor, unsigned short bColor);

void initTFT();
void TFT_begin(void);
void TFT_fillScreen(unsigned short Color);
void TFT_setRotation(unsigned char Direction);
void TFT_setText1Color(unsigned short  fColor);
void TFT_setText2Color(unsigned short  fColor, unsigned short bColor);
void printNumB(U8 num);
void printNumH(U8 num);
void printNumI(int num);
void printNumF(float num,int precision);
void Int2Bin(U16 num,char str[]);
void TFT_setTextSize(U8 fontSize);
void TFT_setCursor(int x, int y);
void TFT_drawPixel(int x, int y, unsigned short Color);
void TFT_drawLine(int x1, int y1, int x2, int y2, unsigned short Color);
void TFT_drawRect(int x, int y, int w, int h, unsigned short Color);
void TFT_fillRect(int x, int y, int w, int h, unsigned short Color);
void TFT_drawCircle(int CenterCircleX, int CenterCircleY, int Radius, unsigned short Color);
void TFT_drawFastVLine(int x, int y, int h, unsigned short Color);
void TFT_drawFastHLine(int x, int y, int w, unsigned short Color);
void TFT_fillCircle(int CenterCircleX, int CenterCircleY, int Radius, unsigned short Color);
void TFT_drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3, unsigned short Color);
void TFT_fillTriangle(int x1, int y1, int x2, int y2, int x3, int y3, unsigned short Color);
void TFT_fillCircleHelper(int x0, int y0, int r, U8 cornername, int delta, unsigned short Color);
void TFT_fillRoundRect(int x, int y, int w, int h, int r, unsigned short Color);
void TFT_DrawBitmap16(int x, int y, char *bitmap);

#endif /* __TFT_SPI_H */
