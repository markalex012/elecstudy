/* TASK 08: interval jitter histogram and min/max/mean over 32 intervals.
 * P0.2 clean rising edges, nominal 100 ms period; each level >=2 ms.
 * Bins: <=97,98,99,100,101,102,>=103 ms. 1 ms sampling resolution.
 * Ignore first edge; after 2000 ms without edge drop partial block and re-prime.
 * Histogram is the current block (cleared on edge after publication).
 * Published mean_x100/min_ms/max_ms are valid until next timeout or block.
 * Mean is computed in foreground from a coherent published sum. */
#include "board.h"
static U16 elapsed=0,minimum=65535U,maximum=0;
static U32 sum=0;
static U8 last=0,primed=0,count=0,clear_bins=0;
volatile U8 histogram[7]={0,0,0,0,0,0,0};
volatile U16 min_ms=0,max_ms=0;
volatile U32 mean_x100=0;
volatile U32 published_sum=0;
volatile U8 block_valid=0;
void Timer2_ISR(void) interrupt 5
{
    U8 raw,bin,i;
    TMR2CN &= 0x7F; raw=signal_in;
    if(elapsed<2000U) ++elapsed;
    if(raw&&!last) {
        if(primed && elapsed<2000U) {
            if(clear_bins) { for(i=0;i<7U;++i) histogram[i]=0; clear_bins=0; }
            bin=(elapsed<=97U)?0:((elapsed>=103U)?6:(U8)(elapsed-97U));
            ++histogram[bin]; sum+=elapsed;
            if(elapsed<minimum) minimum=elapsed;
            if(elapsed>maximum) maximum=elapsed;
            if(++count==32U) {
                published_sum=sum; min_ms=minimum; max_ms=maximum; block_valid=1;
                count=0; sum=0; minimum=65535U; maximum=0; clear_bins=1;
            }
        }
        primed=1; elapsed=0;
    }
    last=raw;
    if(elapsed>=2000U) { primed=0; count=0; sum=0; minimum=65535U; maximum=0; block_valid=0; clear_bins=1; }
}
void app_poll(void)
{
    U8 saved,ok;
    U32 s;
    saved=EA; EA=0; s=published_sum; ok=block_valid; EA=saved;
    mean_x100=ok?(s*100UL/32UL):0;
}
void main(void)
{
    board_init(); last=signal_in; timer2_start_1ms();
    while(1) { app_poll(); }
}
