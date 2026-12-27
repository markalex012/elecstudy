#include "tft_spi.h"

TFT_dev TFT;

void WriteData(d8)
{
	ACC = d8;
	TFT_CS = 0;
	TFT_DC = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_7;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_6;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_5;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_4;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_3;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_2;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_1;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_0;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_CS = 1;
}

void WriteCommand(d8)
{
	ACC = d8;
	TFT_CS = 0;
	TFT_DC = 0;
	TFT_SCL = 0;
	TFT_SDI = ACC_7;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_6;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_5;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_4;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_3;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_2;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_1;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_0;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_CS = 1;
}    

void WriteData16(unsigned short d16)
{
	TFT_CS = 0;
	TFT_DC = 1;
	TFT_SCL = 0;
	ACC = (unsigned char)(d16 >> 8);
	TFT_SDI = ACC_7;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_6;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_5;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_4;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_3;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_2;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_1;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_0;
	TFT_SCL = 1;
	TFT_SCL = 0;
	ACC = (unsigned char)d16;
	TFT_SDI = ACC_7;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_6;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_5;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_4;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_3;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_2;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_1;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_SDI = ACC_0;
	TFT_SCL = 1;
	TFT_SCL = 0;
	TFT_CS = 1;
}

void TFT_SetParam()
{
   TFT.fontColor = WHITE;
   TFT.fontBackground = BLACK;
   TFT.fontWithbackgrount = 1;
   TFT.fontSize = 3;
	 TFT.x = 0;
	 TFT.y = 0;
}

static void TFT_setAddrWindow(unsigned short x0, unsigned short y0, unsigned short x1, unsigned short y1)
{
	// column address set	- CASET
	WriteCommand(0x2A);
	WriteData(x0 >> 8);
	WriteData(x0);
	WriteData(x1 >> 8);
	WriteData(x1);
	// row address set - RASET
	WriteCommand(0x2B);
	WriteData(y0 >> 8);
	WriteData(y0);
	WriteData(y1 >> 8);
	WriteData(y1);
	// write to RAM - RAMWR
	WriteCommand(0x2C);
}

void TFT_setTextSize(unsigned char fSize)
{
	TFT.fontSize = fSize;
}

void TFT_setText1Color(unsigned short Color)
{
	TFT.fontWithbackgrount = 0;
	TFT.fontColor = Color;
}

void TFT_setText2Color(unsigned short fColor, unsigned short bColor)
{
	TFT.fontWithbackgrount = 1;
	TFT.fontColor = fColor;
	TFT.fontBackground = bColor;
}

void TFT_setCursor(int x, int y)
{
	TFT.x = x;
	TFT.y = y;
}

void TFT_setRotation(unsigned char Direction)
{
	Direction &= 3;
	TFT.rotation = Direction;
	WriteCommand(0x36);
	switch (Direction)
	{
	case 0:
		WriteData(0xA8);
		TFT.width = 320;
		TFT.height = 240;
		break;
	case 1:
		WriteData(0x08);
		TFT.width = 240;
		TFT.height = 320;
		break;
	case 2:
		WriteData(0xC8);
		TFT.width = 240;
		TFT.height = 320;
		break;
	case 3:
		WriteData(0x68);
		TFT.width = 320;
		TFT.height = 240;
		break;
	}
}

void TFT_fillScreen(unsigned short Color)
{
	unsigned short i, j, maxx, maxy;
	unsigned char hi_color, lo_color;
	hi_color = (unsigned char)(Color >> 8);
	lo_color = (unsigned char)Color;
	maxx = TFT.width;
	maxy = TFT.height;
	TFT_setAddrWindow(0, 0, maxx-1, maxy-1);
	TFT_DC = 1;
	TFT_CS = 0;
	for (i=0; i<maxx; i++)
	{
		for (j=0; j<maxy; j++)
		{
			ACC = hi_color;
			TFT_SDI = ACC_7;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_6;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_5;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_4;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_3;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_2;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_1;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_0;
			TFT_SCL = 1;
			TFT_SCL = 0;
			ACC = lo_color;
			TFT_SDI = ACC_7;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_6;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_5;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_4;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_3;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_2;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_1;
			TFT_SCL = 1;
			TFT_SCL = 0;
			TFT_SDI = ACC_0;
			TFT_SCL = 1;
			TFT_SCL = 0;
		}
	}
  TFT_CS = 1;
}

void TFT_begin()
{	
    TFT_CS = 1;
    delay_ms(50);
    WriteCommand(0x11);
    delay_ms(10);
    WriteCommand(0xCF);
    WriteData(0x00);
    WriteData(0xC3);
    WriteData(0x30);
    WriteCommand(0xED);
    WriteData(0x64);
    WriteData(0x03);
    WriteData(0x12);
    WriteData(0x81);
    WriteCommand(0xE8);
    WriteData(0x85);
    WriteData(0x10);
    WriteData(0x79);
    WriteCommand(0xCB);
    WriteData(0x39);
    WriteData(0x2C);
    WriteData(0x00);
    WriteData(0x34);
    WriteData(0x02);
    WriteCommand(0xF7);
    WriteData(0x20);
    WriteCommand(0xEA);
    WriteData(0x00);
    WriteData(0x00);
    WriteCommand(0xC0);
    WriteData(0x03);
    WriteCommand(0xC1);
    WriteData(0x11);
    WriteCommand(0xC5);
    WriteData(0x14);
    WriteData(0x46);
    WriteCommand(0xC7);
    WriteData(0xD0);
    WriteCommand(0x36);
    WriteData(0x08);
    WriteCommand(0x3A);
    WriteData(0x55);
    WriteCommand(0xB1);
    WriteData(0x00);
    WriteData(0x13);
    WriteCommand(0xB6);
    WriteData(0x0A);
    WriteData(0xA2);
    WriteCommand(0xF6);
    WriteData(0x01);
    WriteData(0x30);
    WriteCommand(0xF2);
    WriteData(0x00);
    WriteCommand(0x26);
    WriteData(0x01);
    WriteCommand(0xE0);
    WriteData(0x0F);
    WriteData(0x3F);
    WriteData(0x2F);
    WriteData(0x0C);
    WriteData(0x10);
    WriteData(0x0A);
    WriteData(0x53);
    WriteData(0xD5);
    WriteData(0x40);
    WriteData(0x0A);
    WriteData(0x13);
    WriteData(0x03);
    WriteData(0x08);
    WriteData(0x03);
    WriteData(0x00);
    WriteCommand(0xE1);
    WriteData(0x00);
    WriteData(0x00);
    WriteData(0x10);
    WriteData(0x03);
    WriteData(0x0F);
    WriteData(0x05);
    WriteData(0x2C);
    WriteData(0xA2);
    WriteData(0x3F);
    WriteData(0x05);
    WriteData(0x0E);
    WriteData(0x0C);
    WriteData(0x37);
    WriteData(0x3C);
    WriteData(0x0F);
    WriteCommand(0x11);
    delay_ms(20);
    WriteCommand(0x29);
    delay_ms(100);
    TFT_SetParam();
    TFT_setRotation(0);
    TFT_fillScreen(BLACK);
    TFT_setTextSize(2);
    TFT_setText2Color(WHITE, BLACK);
}

void initTFT()
{
    PCA0MD   &= ~0x40;
    PCA0MD    = 0x00;
    FLSCL     = 0x90;
    CLKSEL    = 0x03;
    OSCICN    = 0xC3;
    P3MDOUT   = 0xB9;
    ACC       = XBR1;
    ACC      |= 0x40;
    ACC      &= 0x7F;
    XBR1      = ACC;
    delay_ms(5);
    P3MDOUT   = 0xBB;
    TFT_begin();
}
void printNumI(int num) {
    
	 int j = 0,k,i = 0;
    int is_negative = 0;
	char str[20]; 
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    // Handle negative numbers
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }

    // Convert each digit of the number to a character and store it in the string
    while (num != 0) {
        str[i++] = num % 10 + '0';
        num /= 10;
    }

    // Add a minus sign if the number was negative
		if(is_negative == 1)
   str[i++]='-'; 
    // Reverse the string
     for (k = 0; k < i / 2; k++) {
        char temp = str[ k];
        str[k] = str[i - k - 1];
        str[i - k - 1] = temp;
    }
    // Add null terminator
    str[i] = '\0';
		TFT_print(str);
}

void printNumF(float num,int precision)
{
	char str[20]; 
	int length = 0,i,digit;	
	float fractional_part;
	int integer_part = (int)num;
	printNumI(integer_part); 
    // Add the decimal point
    str[length] = '.';
    length++;

    // Convert the fractional part to a string
    fractional_part = fabs(num - integer_part);
    for (i = 0; i < precision; i++) {
        fractional_part *= 10;
        digit = (int)fractional_part;
        str[length + i] = digit + '0';
        fractional_part -= digit;
    }

    // Add null terminator
    str[length + precision] = '\0';
		TFT_print(str);
}

void printNumB(U8 num)
{
	 char binaryString[9];
    int mask = 0x80; // Mask to check each bit in the integer
    int i;
    for (i = 0; i < 8; i++) {
        if ((num & mask) == 0) {
            binaryString[i] = '0';
        } else {
            binaryString[i] = '1';
        }
        mask >>= 1; // Shift the mask to the right by 1 bit
    }    
		binaryString[i] = '\0'; // Null-terminate the string
		TFT_print(binaryString);
}

void printNumH(U8 num)
{
char hexChars[] = "0123456789ABCDEF";
char hexString[3];
int start = 0;
    int end ;
    char temp;
    // Initialize variables
    int remainder, quotient;
    int i = 0;

    quotient = num;

    // Convert decimal value to hexadecimal string
    do {
        remainder = quotient % 16;  // Get the remainder when dividing by 16
        hexString[i++] = hexChars[remainder];  // Map the remainder to a hexadecimal character
        quotient = quotient / 16;  // Update the quotient
    } while (quotient != 0);

    // Add null terminator
    hexString[i] = '\0';

    // Reverse the string
     start = 0;
     end = i - 1;
     
    while (start < end) {
        temp = hexString[start];
        hexString[start] = hexString[end];
        hexString[end] = temp;
        start++;
        end--;
    }
		TFT_print(hexString);
}

void TFT_drawPixel(int x, int y, unsigned short Color)
{
//	if((x<0)||(y<0)||(x>=TFT.width)||(y>=TFT.height)) return;
	TFT_setAddrWindow(x, y, x, y);
	WriteCommand(0x2C);
	WriteData16(Color);
}

void TFT_drawLine(int x1, int y1, int x2, int y2, unsigned short color)
{
	int step, dx, dy, err, ystep;
	step = (abs(y2 - y1) > abs(x2 - x1));
	if (step)
	{
		swap(x1, y1);
		swap(x2, y2);
	}
	if (x1 > x2)
	{
		swap(x1, x2);
		swap(y1, y2);
	}
	dx = x2 - x1;
	dy = abs(y2 - y1);
	err = dx / 2;
	if (y1 < y2) 
		ystep = 1;
	else 
		ystep = -1;
	for (; x1<=x2; x1++)
	{
		if (step) 
			TFT_drawPixel(y1, x1, color);
		else 
			TFT_drawPixel(x1, y1, color);
		err -= dy;
		if (err < 0)
		{
		  y1 += ystep;
		  err += dx;
		}
	}
}

void TFT_drawFastVLine(int x, int y, int h, unsigned short Color)
{
	int i;
	TFT_setAddrWindow(x, y, x, y + h);
	TFT_DC = 1;
	for (i=0; i<h; i++)
		WriteData16(Color);
}

void TFT_drawFastHLine(int x, int y, int w, unsigned short Color)
{
	int i;
	TFT_setAddrWindow(x, y, x + w, y);
	TFT_DC = 1;
	for (i=0; i<w; i++)
		WriteData16(Color);
}

void TFT_drawRect(int x, int y, int w, int h, unsigned short Color)
{
	int x1, y1, x2, y2;
	x1 = x;
	y1 = y;
	x2 = x + w;
	y2 = y + h;
	TFT_drawLine(x1, y1, x2, y1, Color);
	TFT_drawLine(x2, y1, x2, y2, Color);
	TFT_drawLine(x1, y1, x1, y2, Color);
	TFT_drawLine(x1, y2, x2, y2, Color);
}

void TFT_fillRect(int x, int y, int w, int h, unsigned short Color)
{
	unsigned short i, j;
	int x1, y1, x2, y2;
	x1 = x;
	y1 = y;
	x2 = x + w - 1;
	y2 = y + h - 1;
	//if((x1 >= TFT.width) || (y1 >= TFT.height) || (x2 >= TFT.width) || (y2 >= TFT.height)) return;
	//if(x1 > x2) swap(x1, x2);
	//if(y1 > y2) swap(y1, y2);
	TFT_setAddrWindow(x1, y1, x2, y2);
	TFT_DC = 1;
	for (i=0; i<w; i++)
		for (j=0; j<h; j++)
			WriteData16(Color);
}

void TFT_drawCircle(int CenterCircleX, int CenterCircleY, int Radius, unsigned short Color)
{
	int f = 1 - Radius;
	int ddF_x = 1;
	int ddF_y = - 2 * Radius;
	int x = 0;
	int y = Radius;
	TFT_drawPixel(CenterCircleX, CenterCircleY + Radius, Color);
	TFT_drawPixel(CenterCircleX, CenterCircleY - Radius, Color);
	TFT_drawPixel(CenterCircleX + Radius, CenterCircleY, Color);
	TFT_drawPixel(CenterCircleX - Radius, CenterCircleY, Color);
	while (x < y)
	{
		if (f >= 0)
		{
			y--;
			ddF_y += 2;
			f += ddF_y;
		}
		x++;
		ddF_x += 2;
		f += ddF_x;
		TFT_drawPixel(CenterCircleX + x, CenterCircleY + y, Color);
		TFT_drawPixel(CenterCircleX - x, CenterCircleY + y, Color);
		TFT_drawPixel(CenterCircleX + x, CenterCircleY - y, Color);
		TFT_drawPixel(CenterCircleX - x, CenterCircleY - y, Color);
		TFT_drawPixel(CenterCircleX + y, CenterCircleY + x, Color);
		TFT_drawPixel(CenterCircleX - y, CenterCircleY + x, Color);
		TFT_drawPixel(CenterCircleX + y, CenterCircleY - x, Color);
		TFT_drawPixel(CenterCircleX - y, CenterCircleY - x, Color);
	}
}

void TFT_drawCircleHelper(int x0, int y0, int r, unsigned char cornername, unsigned short Color)
{
  int f = 1 - r;
  int ddF_x = 1;
  int ddF_y = -2 * r;
  int x = 0;
  int y = r;

  while (x<y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f     += ddF_y;
    }
    x++;
    ddF_x += 2;
    f     += ddF_x;
    if (cornername & 0x4) {
      TFT_drawPixel(x0 + x, y0 + y, Color);
      TFT_drawPixel(x0 + y, y0 + x, Color);
    } 
    if (cornername & 0x2) {
      TFT_drawPixel(x0 + x, y0 - y, Color);
      TFT_drawPixel(x0 + y, y0 - x, Color);
    }
    if (cornername & 0x8) {
      TFT_drawPixel(x0 - y, y0 + x, Color);
      TFT_drawPixel(x0 - x, y0 + y, Color);
    }
    if (cornername & 0x1) {
      TFT_drawPixel(x0 - y, y0 - x, Color);
      TFT_drawPixel(x0 - x, y0 - y, Color);
    }
  }
}

void TFT_fillCircleHelper(int x0, int y0, int r, unsigned char cornername, int delta, unsigned short Color)
{
	int f = 1 - r;
  int ddF_x = 1;
  int ddF_y = -2 * r;
  int x = 0;
  int y = r;

  while (x<y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f     += ddF_y;
    }
    x++;
    ddF_x += 2;
    f     += ddF_x;

    if (cornername & 0x1) {
      TFT_drawFastVLine(x0 + x, y0 - y, 2 * y + 1 + delta, Color);
      TFT_drawFastVLine(x0 + y, y0 - x, 2 * x + 1 + delta, Color);
    }
    if (cornername & 0x2) {
      TFT_drawFastVLine(x0 - x, y0 - y, 2 * y + 1 + delta, Color);
      TFT_drawFastVLine(x0 - y, y0 - x, 2 * x + 1 + delta, Color);
    }
  }
}

void TFT_fillCircle(int x0, int y0, int r, unsigned short Color)
{
	TFT_drawFastVLine(x0, y0 - r, 2 * r + 1, Color);
  TFT_fillCircleHelper(x0, y0, r, 3, 0, Color);
}

void TFT_fillRoundRect(int x, int y, int w, int h, int r, unsigned short Color)
{
	TFT_fillRect(x + r, y, w - 2 * r, h, Color);
	TFT_fillCircleHelper(x + w - r - 1, y + r, r, 1, h - 2 * r - 1, Color);
	TFT_fillCircleHelper(x + r        , y + r, r, 2, h - 2 * r - 1, Color);
}

void TFT_drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3, unsigned short Color)
{
  TFT_drawLine(x1, y1, x2, y2, Color);
  TFT_drawLine(x2, y2, x3, y3, Color);
  TFT_drawLine(x3, y3, x1, y1, Color);
}

void TFT_fillTriangle(int x1, int y1, int x2, int y2, int x3, int y3, unsigned short Color)
{
  int a, b, y, last;
  int dx12, dy12, dx13, dy13, dx23, dy23, sa, sb;

  // Sort coordinates by Y order (y3 >= y2 >= y1)
  if (y1 > y2)
	{
    swap(y1, y2); 
		swap(x1, x2);
  }
  if (y2 > y3)
	{
    swap(y3, y2);
		swap(x3, x2);
  }
  if (y1 > y2)
	{
    swap(y1, y2);
		swap(x1, x2);
  }

  if(y1 == y3)
	{ 
		// Handle awkward all-on-same-line case as its own thing
    a = b = x1;
    if(x2 < a)
      a = x2;
    else if (x2 > b)
			b = x2;
    if (x3 < a)
      a = x3;
    else if (x3 > b)
			b = x3;
    TFT_drawFastHLine(a, y1, b - a + 1, Color);
    return;
  }

	dx12 = x2 - x1;
	dy12 = y2 - y1;
	dx13 = x3 - x1;
	dy13 = y3 - y1;
	dx23 = x3 - x2;
	dy23 = y3 - y2;
	sa   = 0;
	sb   = 0;

  // For upper part of triangle, find scanline crossings for segments
  // 0-1 and 0-2.  If y1=y2 (flat-bottomed triangle), the scanline y1
  // is included here (and second loop will be skipped, avoiding a /0
  // error there), otherwise scanline y1 is skipped here and handled
  // in the second loop...which also avoids a /0 error here if y0=y1
  // (flat-topped triangle).
  if (y2 == y3)
		last = y1;   // Include y1 scanline
  else
		last = y2 - 1; // Skip it

  for(y = y1; y <= last; y++) {
    a   = x1 + sa / dy12;
    b   = x1 + sb / dy13;
    sa += dx12;
    sb += dx13;
    /* longhand:
    a = x1 + (x2 - x1) * (y - y1) / (y2 - y1);
    b = x1 + (x3 - x1) * (y - y1) / (y2 - y1);
    */
    if (a > b) swap(a,b);
    TFT_drawFastHLine(a, y, b - a + 1, Color);
  }

  // For lower part of triangle, find scanline crossings for segments
  // 0-2 and 1-2.  This loop is skipped if y1=y2.
  sa = dx23 * (y - y2);
  sb = dx13 * (y - y1);
  for(; y <= y3; y++) {
    a   = x2 + sa / dy23;
    b   = x1 + sb / dy13;
    sa += dx23;
    sb += dx13;
    /* longhand:
    a = x2 + (x3 - x2) * (y - y2) / (y3 - y2);
    b = x1 + (x3 - x1) * (y - y1) / (y3 - y1);
    */
    if(a > b) swap(a,b);
    TFT_drawFastHLine(a, y, b - a + 1, Color);
  }
}

void TFT_DrawBitmap16(int x, int y, char *bitmap)
{
	int ix, iy, addr = 0;
	unsigned short cl, w, h;
	w = 113;
	h = 47;
	TFT_setAddrWindow(x, y, x + w - 1, y + h - 1);
	TFT_DC = 1;
  for (iy=0; iy<h; iy++)
    for (ix=0; ix<w; ix++)
		{
			cl = (bitmap[addr]<<8) | bitmap[addr+1];
			WriteData16(cl);
			addr += 2;
		}
}

int drawChar(int x, int y, char ch)
{
	unsigned char i, j, line, fSize, fWidth, fHeight;
	unsigned short cl, bg;
  if((x >= TFT.width)          || // Clip right
     (y >= TFT.height)         || // Clip bottom
     ((x + 5 * fSize - 1) < 0) || // Clip left
     ((y + 8 * fSize - 1) < 0))   // Clip top
    return 0;
	if ((ch<0x20) || (ch>0x80))
    return 0;
	else
		ch -= 0x20;
	fSize = TFT.fontSize;
	cl = TFT.fontColor;
	bg = TFT.fontBackground;
	fWidth = Font8.width;
	fHeight = Font8.height;
  for (i=0; i<fHeight; i++ )
	{
    line = Font8.table[(ch * 8) + i];
    for (j=0; j<fWidth; j++)
		{
      if (line & 0x80)
			{
        if (fSize == 1) 
          TFT_drawPixel(x + j, y + i, cl);
        else
          TFT_fillRect(x +(j * fSize), y + (i * fSize), fSize, fSize, cl);
      }
			else if (bg != cl)
			{
        if (fSize == 1) 
          TFT_drawPixel(x + j, y + i, bg);
        else
          TFT_fillRect(x + j * fSize, y + i * fSize, fSize, fSize, bg);
      };
      line <<= 1;
    }
  }
	return x + fWidth*fSize;
}

void TFT_print2C(int x, int y, char *s, unsigned char fSize, 
	unsigned short fColor, unsigned short bColor)
{
	TFT.fontSize = fSize;
	TFT.fontColor = fColor;
	TFT.fontBackground = bColor;
	while(*s)
	{
		x = drawChar(x, y, *s++);
	}
}

void TFT_printC(int x, int y, char *s, unsigned char fSize, 
	unsigned short fColor)
{
	TFT.fontSize = fSize;
	TFT.fontColor = fColor;
	while(*s)
	{
		x = drawChar(x, y, *s++);
	}
}

void TFT_print(char *s)
{
	int x, y;
	x = TFT.x;
	y = TFT.y;
	while(*s)
	{
		x = drawChar(x, y, *s++);
	}
	TFT.x = x;
	TFT.y = y;
}

void TFT_println(char *s)
{
	int x, y;
	x = TFT.x;
	y = TFT.y;
	while(*s)
	{
		x = drawChar(x, y, *s++);
	}
	TFT.x = x;
	TFT.y = y + Font8.height*TFT.fontSize;
}

int len(char *s)
{
	int quantity=0;
	while (*s)
	{
		s++;
		quantity++;
	}
	return quantity;
}

void TFT_printCenter(int x, int y, char *s, unsigned char fSize,
	unsigned short fColor, unsigned short bColor)
{
	TFT.fontSize = fSize;
	TFT.fontColor = fColor;
	TFT.fontBackground = bColor;
	x = (TFT.width - len(s) * Font8.width * TFT.fontSize)/2;
	while(*s)
	{
		x = drawChar(x, y, *s++);
	}
}

