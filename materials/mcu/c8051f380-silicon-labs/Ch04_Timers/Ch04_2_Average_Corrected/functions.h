#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include "mcu_regs.h"
/* Blocking APPROXIMATE delays; own Timer3, require SYSCLK=48 MHz.
 * Call from main only. Timer3 must not be used by another module/ISR.
 * Both accept 0..65535. A zero argument returns without touching Timer3.
 * Runtime and interrupt overhead make actual delays longer. */
void delay_us(U16 us);
void delay_ms(U16 ms);
#endif
