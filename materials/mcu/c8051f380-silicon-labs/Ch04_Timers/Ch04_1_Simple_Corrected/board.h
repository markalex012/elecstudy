#ifndef BOARD_H
#define BOARD_H
#include "mcu_regs.h"
/* Hardware assumption from the original examples: active-low LED on P1.0.
 * Change BOTH this declaration and P1MDOUT in board.c for another LED pin. */
sbit led = P1^0;
void board_init(void);
#endif
