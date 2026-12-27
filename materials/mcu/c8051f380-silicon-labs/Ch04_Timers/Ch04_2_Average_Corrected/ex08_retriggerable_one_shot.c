/* Task 6: every DEBOUNCED B1 press lights LED for 3 seconds.
 * A new press restarts the interval; holding B1 does not retrigger.
 * LED initially OFF. Twenty ms debounce precedes trigger recognition. */
#include "board.h"
#include "debounce.h"
static U16 remaining_ms = 0;
static U8 stable = 1, age = 0;
void Timer2_ISR(void) interrupt 5
{
    U8 press, raw;
    TMR2CN &= 0x7F;
    raw = button1;
    DEBOUNCE(raw,stable,age,press);
    if (press) remaining_ms = 3000U;
    else if (remaining_ms != 0) --remaining_ms;
    led = remaining_ms ? 0 : 1;
}
void main(void)
{
    board_init(); timer2_start_1ms();
    while (1) { }
}
