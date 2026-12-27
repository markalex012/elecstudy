/* Task 4: count T0 falling edges during consecutive ~1 s gates.
 * Input 0..20 kHz. Watch measured_hz; P2 shows its RAW low byte.
 * LED1 toggles at each sample. LED2 ON flags a 16-bit overflow.
 * Timer is briefly stopped for a coherent snapshot/reset: dead time exists.
 * Gate boundary has ISR latency/jitter; this is not a calibrated instrument. */
#include "board.h"
volatile U16 measured_hz = 0;
static U16 gate_ms = 0;
void Timer2_ISR(void) interrupt 5
{
    TMR2CN &= 0x7F;
    if (++gate_ms == 1000U) {
        gate_ms = 0;
        TR0 = 0;
        measured_hz = ((U16)TH0 << 8) | TL0;
        led2 = TF0 ? 0 : 1;
        TH0 = 0; TL0 = 0; TF0 = 0;
        TR0 = 1;
        P2 = (U8)measured_hz;
        led = !led;
    }
}
void main(void)
{
    board_init(); counter0_route();
    TMOD = 0x05; TH0 = 0; TL0 = 0; TF0 = 0; TR0 = 1;
    timer2_start_1ms();
    while (1) { }
}
