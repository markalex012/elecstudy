/* Task 10: tachometer, 2 pulses/revolution, T1 input P0.1.
 * 1 s gate; rpm = pulse_count*30. Supported input 0..200 Hz (0..6000 RPM).
 * LED1 ON at RPM>=3000; OFF at RPM<=2400; hold state in between.
 * LED2 ON indicates overflow/out-of-range. Invalid sample forces LED1 OFF.
 * Watch rpm and sample_valid. P2 shows RAW rpm/30 low byte.
 * Brief counter-stop dead time, +/-1 edge and oscillator error apply.
 * Sampling quantum: 30 RPM. This is an educational indicator, not safety control. */
#include "board.h"
volatile U16 rpm = 0;
volatile U8 sample_valid = 0;
static U16 gate_ms = 0;
static U8 high_speed = 0;
void Timer2_ISR(void) interrupt 5
{
    U16 pulses;
    TMR2CN &= 0x7F;
    if (++gate_ms == 1000U) {
        gate_ms = 0; TR1 = 0;
        pulses = ((U16)TH1 << 8) | TL1;
        sample_valid = (!TF1 && pulses <= 200U) ? 1 : 0;
        TH1 = 0; TL1 = 0; TF1 = 0; TR1 = 1;
        if (sample_valid) {
            rpm = pulses * 30U;
            if (rpm >= 3000U) high_speed = 1;
            else if (rpm <= 2400U) high_speed = 0;
        } else { rpm = 0; high_speed = 0; }
        led = high_speed ? 0 : 1;
        led2 = sample_valid ? 1 : 0;
        P2 = (U8)pulses;
    }
}
void main(void)
{
    board_init(); counter1_route();
    TMOD = 0x50; TH1 = 0; TL1 = 0; TF1 = 0; TR1 = 1;
    timer2_start_1ms();
    while (1) { }
}
