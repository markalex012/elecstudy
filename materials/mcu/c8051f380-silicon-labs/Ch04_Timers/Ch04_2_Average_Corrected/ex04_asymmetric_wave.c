/* Task 2: LED ON for 200 ms, OFF for 800 ms, repeating.
 * Active-low electrical output: LOW 20%, HIGH 80%, period 1 second.
 * LED starts ON before the timebase starts. */
#include "board.h"
static U16 phase = 0;
void Timer2_ISR(void) interrupt 5
{
    TMR2CN &= 0x7F;
    if (++phase == 1000U) phase = 0;
    led = (phase < 200U) ? 0 : 1;
}
void main(void)
{
    board_init(); led = 0; timer2_start_1ms();
    while (1) { }
}
