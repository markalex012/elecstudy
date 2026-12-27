#ifndef BOARD_H
#define BOARD_H
#include "mcu_regs.h"
/* Explicit board assumptions: P0.5/P0.6 LEDs, active LOW, series resistors.
 * P0.2/P0.3 buttons to GND, active LOW. Inputs have weak internal pullups.
 * External pulse inputs: T0=P0.0, T1=P0.1, clean digital signals, common GND.
 * P2 is a RAW binary bus, not a multiplexed display driver. */
sbit led = P0^5;
sbit led2 = P0^6;
sbit button1 = P0^2;
sbit button2 = P0^3;
void board_init(void);
void timer2_start_1ms(void);
void counter0_route(void);
sbit signal_in = P0^2;
sbit channel_b = P0^3;
#endif
