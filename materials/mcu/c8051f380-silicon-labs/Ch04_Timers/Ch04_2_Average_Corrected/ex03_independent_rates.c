/* Task 1: independently toggle LED1 every 250 ms and LED2 every 700 ms.
 * One 1 ms interrupt, two software dividers, no blocking waits.
 * Expected full periods: 500 ms and 1400 ms. */
#include "board.h"
static U16 a = 0, b = 0;
void Timer2_ISR(void) interrupt 5
{
    TMR2CN &= 0x7F;
    if (++a == 250U) { a = 0; led = !led; }
    if (++b == 700U) { b = 0; led2 = !led2; }
}
void main(void)
{
    board_init(); timer2_start_1ms();
    while (1) { }
}
