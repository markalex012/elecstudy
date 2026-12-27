#ifndef MAX7219_MATRIX_H
#define MAX7219_MATRIX_H

#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"

sbit DIN_MX  = P1^0;
sbit CS_MX   = P1^1;
sbit CLK_MX  = P1^2;

void max7219_send(U8 reg, U8 value);
void max7219_init(void);
void max7219_show(U8 *rows);

#endif
