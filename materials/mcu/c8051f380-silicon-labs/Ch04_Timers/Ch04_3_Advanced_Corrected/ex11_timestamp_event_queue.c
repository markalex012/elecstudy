/* TASK 11: ISR producer / foreground consumer timestamp ring, 8 entries.
 * P0.2 sampled changes, both levels >=2 ms. Queue stores 7 events maximum.
 * Each event is {U32 ms,U8 level}; data committed before head advances.
 * Full queue drops newest event, increments lost (saturates at 65535).
 * Consumer disables interrupts only during bounded copy/tail update.
 * Foreground exposes last_ms,last_level,processed; P2 shows processed low byte.
 * Normal foreground should not overflow; halt consumer to test overload. */
#include "board.h"
typedef struct { U32 ms; U8 level; } Event;
static volatile Event queue[8];
static volatile U8 head=0,tail=0;
static U8 last=0;
static U32 clock_ms=0;
volatile U16 lost=0;
volatile U32 last_ms=0,processed=0;
volatile U8 last_level=0;
void Timer2_ISR(void) interrupt 5
{
    U8 raw,next;
    TMR2CN &= 0x7F; ++clock_ms; raw=signal_in;
    if(raw!=last) {
        next=(head+1U)&7U;
        if(next==tail) { if(lost<65535U) ++lost; }
        else { queue[head].ms=clock_ms; queue[head].level=raw; head=next; }
        last=raw;
    }
}
void app_poll(void)
{
    U8 saved,available,level=0;
    U32 stamp=0;
    saved=EA; EA=0; available=(tail!=head)?1:0;
    if(available) { stamp=queue[tail].ms; level=queue[tail].level; tail=(tail+1U)&7U; }
    EA=saved;
    if(available) { last_ms=stamp; last_level=level; ++processed; P2=(U8)processed; }
}
void main(void)
{
    board_init(); last=signal_in; timer2_start_1ms();
    while(1) { app_poll(); }
}
