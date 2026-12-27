/* Reference B: Timer2 hardware autoreload, 1 ms nominal period.
 * Task: toggle LED every 500 ticks, without delay_ms(). */
#include "board.h"
static U16 ticks = 0;
void Timer2_ISR(void) interrupt 5
{
    TMR2CN &= 0x7F;
    if (++ticks == 500U) { ticks = 0; led = !led; }
}
void main(void)
{
    board_init();
    timer2_start_1ms();
    while (1) { }
}
