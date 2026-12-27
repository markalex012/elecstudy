/* Task 5: B1 starts/pauses; B2 clears/pauses a stopwatch.
 * Both buttons debounced for 20 ms. Reset wins a simultaneous press.
 * Watch elapsed_cs (0..59999 = 0..599.99 s), wraps at 600 seconds.
 * P2=low byte of centiseconds. LED1 ON while running.
 * All state is ISR-owned. Foreground multi-byte reads need an atomic copy. */
#include "board.h"
#include "debounce.h"
volatile U16 elapsed_cs = 0;
static U8 running = 0, sub_ms = 0;
static U8 s1 = 1, s2 = 1, d1 = 0, d2 = 0;
void Timer2_ISR(void) interrupt 5
{
    U8 e1, e2, raw1, raw2;
    TMR2CN &= 0x7F;
    raw1 = button1; raw2 = button2;
    DEBOUNCE(raw1,s1,d1,e1);
    DEBOUNCE(raw2,s2,d2,e2);
    if (e2) { elapsed_cs = 0; sub_ms = 0; running = 0; }
    else if (e1) running = !running;
    else if (running && ++sub_ms == 10U) {
        sub_ms = 0;
        if (++elapsed_cs == 60000U) elapsed_cs = 0;
    }
    led = running ? 0 : 1;
    P2 = (U8)elapsed_cs;
}
void main(void)
{
    board_init(); timer2_start_1ms();
    while (1) { }
}
