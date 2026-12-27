/* Task 7: software PWM, 20 ms frame (50 Hz), 1 ms resolution.
 * Duty steps: 0,25,50,75,100 percent LED ON-time, B1 advances per press.
 * New duty is latched only at a frame boundary, avoiding midframe glitches.
 * Starts at 50%. Active-low pin has complementary HIGH duty.
 * This is LED PWM, NOT a servo waveform or a motor power driver. */
#include "board.h"
#include "debounce.h"
volatile U8 duty_slots = 10;
static U8 requested = 10, phase = 0, stable = 1, age = 0;
void Timer2_ISR(void) interrupt 5
{
    U8 press, raw;
    TMR2CN &= 0x7F;
    raw = button1;
    DEBOUNCE(raw,stable,age,press);
    if (press) requested = (requested == 20U) ? 0 : requested + 5U;
    if (++phase == 20U) { phase = 0; duty_slots = requested; }
    led = (phase < duty_slots) ? 0 : 1;
}
void main(void)
{
    board_init(); led = 0; timer2_start_1ms();
    while (1) { }
}
