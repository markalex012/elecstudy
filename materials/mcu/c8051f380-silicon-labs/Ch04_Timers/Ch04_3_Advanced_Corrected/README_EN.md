# C8051F380 Advanced Timers / Counters - 12 Labs

This is a separate advanced pack: **12 new tasks with complete solutions**, one Keil uVision Target per task. No foundation examples are counted among these twelve. See `TASKS_EN.md` for assignments and acceptance checks.

## Build and hardware assumptions

Extract the entire archive into a new folder and open `start.uvproj` in Keil uVision with **Keil C51** and **Silicon Labs C8051F380** device support installed. Select the desired ex01..ex12 Target and rebuild. Batch Build can check all twelve. Each Target contains exactly one main function and only its required support modules. HEX generation is enabled with separate Objects/Listing folders. Standard Keil startup is expected; no custom STARTUP.A51 is supplied.

Configure Debug and Utilities for the locally installed Silicon Labs C2 adapter/driver before downloading. The legacy driver path is inherited from the supplied project; driver operation has not been tested here. No F340 simulator selection is asserted. SMALL memory model is used for these compact examples; review the native linker map and stack use after building.

The actual board schematic was not provided. These are explicit connections to reproduce, not verified onboard assignments:

| Signal | Pin | Connection |
|---|---|---|
| LED1 / LED2 | P0.5 / P0.6 | Active LOW; VDD -> resistor -> LED -> pin |
| Button B1 | P0.2 | Switch to GND; released=1, pressed=0; used only in ex07 |
| Sampled signal A | P0.2 | Clean digital input, common GND; replaces B1 in other tasks |
| Quadrature channel B | P0.3 | Second clean digital input, ex06 only |
| T0 external pulses | P0.0 | Clean falling-edge source, ex01 only |
| Numeric output | P2.0..P2.7 | RAW binary output; optional logic analyzer |

Use a resistor for each LED, e.g. 1 kohm at 3.3 V. Match all external signal levels to the MCU datasheet. Disconnect conflicting board hardware. P2 is push-pull; do not connect it to another active bus driver. Active-LOW P2 LEDs show an inverted visual pattern relative to the stored number.

P0.5/P0.6 are push-pull; signal inputs are digital, open-drain with output latches released HIGH. Weak pullups are enabled. Counter routing uses XBR1=0x50 and P0SKIP=0xFE for T0 on P0.0. INT0 in ex02/ex03 is assigned directly by IT01CF to P0.2, independently of Crossbar. P0.2 remains skipped by Crossbar. UART is not enabled.

Changing LED pins requires coordinated changes to board.h sbit declarations and board.c output masks. Never assume a physical connector pin number from the port name alone.

## Timing resources

SYSCLK is nominally 48 MHz from the internal HFO. Flash read timing is configured first. Most tasks use Timer2 16-bit hardware autoreload, interrupt 5, with a 1 ms nominal interval:

```
Timer2 clock = 48 MHz / 12 = 4 MHz
4000 counts = 1 ms
reload = 65536 - 4000 = 0xF060
```

Timer2 TF2H is cleared manually. Timer0 overflow interrupt is vector 1 (ex01); its TF0 is cleared by hardware on vector entry. INT0 edge interrupt is vector 0 (ex03), with IT0=1 and falling-edge polarity. No interrupt priority is raised: same-priority ISRs must remain non-preemptive, especially in ex01/ex03.

Ex02/ex03 set CKCON=0x02: SCA selects SYSCLK/48, so T0/T1 have a 1 MHz clock. **Timer2 still runs at SYSCLK/12**, since its clock selection is independent of the T0/T1 prescaler. Ex02 uses Timer0 Mode1 with GATE0=1 and active-HIGH INT0 polarity. Ex03 uses free-running Timer1 Mode1 and falling-edge INT0 timestamps.

All firmware stays on SFRPAGE=0. If adding code that changes pages, save/select/restore SFRPAGE in each affected ISR. All shared multi-byte values require atomic foreground copies. Volatile prevents certain optimizations; it does not make a 16/32-bit access indivisible on an 8-bit core.

## Task map and expected results

| Target | Advanced concept | Baseline result |
|---|---|---|
| ex01_extended_counter32 | Overflow extension + pending flag snapshot | After 65539 accepted pulses, total_pulses=65539; continues beyond 16 bits |
| ex02_hardware_gated_width | Hardware GATE and polarity | A 10 ms HIGH pulse gives width_us about 10000; P2 about 10 |
| ex03_reciprocal_frequency | Timestamp wrap + atomic publication | 100 Hz input gives period_us about 10000 and frequency_cHz about 10000 |
| ex04_duty_cycle_meter | Complete-cycle measurement | 100 ms period / 25 ms HIGH -> period_ms about 100, duty_permille about 250 |
| ex05_wrap_safe_scheduler | Modular deadlines and missed releases | LED1 job every 17 ms; LED2 every 113 ms; P2 increment every 997 ms |
| ex06_quadrature_decoder | Gray-code transition validation | 00->01->11->10->00 adds 4; reverse subtracts 4 |
| ex07_pulse_sequence_engine | Timed sequence with overload policy | ON10/OFF20/ON30/OFF40/ON50/OFF60 ms; busy for 210 ms |
| ex08_jitter_statistics | Block statistics + histogram | 32 intervals of 100 ms -> min=max=100, mean_x100=10000, center bin=32 |
| ex09_fractional_frame_pwm | Temporal error diffusion | Alternating 2/3 ON slots in 20-slot frames -> average 12.5% ON-duty |
| ex10_adaptive_pulse_watchdog | Filtered timeout and recovery | At estimated 100 ms period alarm after 300 quiet ms; adapts to changed period |
| ex11_timestamp_event_queue | ISR/foreground ring-buffer handoff | Timestamped changes consumed in order; 8-slot ring holds 7 records |
| ex12_windowed_pulse_validator | Timed acquisition and lock loss | Four successive 90..110 ms intervals lock; bad/late interval unlocks |

Variables named in each source are suitable for debugger Watch. P2 carries only the stated low byte; it is not a decimal display driver. Stopping or single-stepping affects timing and may lose events.

## Ranges, resolution and failure behavior

**Ex01:** external input up to 20 kHz. Timer2 samples every 100 ms and briefly stops T0 for a coherent snapshot. This introduces blind time: pulses arriving during the stop are not accepted. If an overflow has occurred but Timer0 ISR has not yet run, Timer2 consumes TF0 and increments the extension itself. Do not permit ISR nesting or multiple unserviced 16-bit wraps. total_pulses wraps modulo 2^32; it is a count of accepted pulses, not a lossless hardware counter under arbitrary traffic.

**Ex02:** HIGH width 2..60 ms, LOW gap >=2 ms. Hardware gate determines counting, while a 1 ms observer detects completion/rearms. The first pulse must be preceded by a sampled LOW; a HIGH present at boot is not measured. Validity is false during a newly observed pulse and after overflow/out-of-range width. Short pulses or insufficient gaps may be missed; 1 us count resolution is not a guarantee of 1 us absolute accuracy.

**Ex03:** 20..500 Hz, periods 2000..50000 us. Modular subtraction allows one T1 wrap between edge timestamps, but requires period <65536 us. Timestamp reads use high-low-high verification; at 1 MHz the second high/low read must complete well inside 256 us. First edge only primes the measurement. Sixty quiet Timer2 ticks clear validity and require re-priming. Software edge timestamps include ISR entry latency/jitter. Foreground conversion publishes a recent snapshot, not a simultaneous hardware capture. No debounce is applied.

**Ex04:** period 10..1000 ms; both HIGH/LOW levels >=2 ms. All edges are sampled at 1 ms intervals. high_ms/period_ms refer to the last completed valid-or-invalid cycle; consult valid before interpreting. After 2000 ms without a rising edge, validity clears. duty_permille is zero when invalid, so the validity flag is essential. Endpoint 0/100% duty cannot be measured as a repeating complete cycle.

**Ex05:** all deadline intervals and lateness must be <2^31 ms. The scheduler runs each overdue job once, counts skipped releases, and advances to the first future phase-aligned deadline. It does not replay missed output transitions. A stalled foreground therefore creates extended output states. Clock rollover occurs after approximately 49.7 days; unsigned modular arithmetic handles it within the stated half-range condition.

**Ex06:** <=100 clean transitions/s, every Gray state held >=2 ms. This is sampled decoding, not hardware capture; multiple transitions between samples can be lost. Illegal two-bit jumps resynchronize without moving position. Unsigned position is modulo 2^32; reverse from zero is 0xFFFFFFFF. invalid_transitions wraps at 65536.

**Ex07:** button debounce is 20 consecutive changed samples. Holding B1 does not repeat events. Each recognized press during busy is rejected and counted (16-bit wrap). At a sequence completion and recognized press in the same tick, completion occurs first and a new sequence may start. Durations are in ticks; no blocking wait is used.

**Ex08:** nominal 100 ms input; both levels >=2 ms; accepted intervals below 2000 ms. The current seven-bin histogram is cleared on the next accepted interval after a published block, while published min/max/sum remain available. Thus histogram and published statistics are not a permanently frozen common snapshot. block_valid clears on timeout, dropping any partial block. mean_x100 is U32 to cover the full accepted interval range without truncation.

**Ex09:** 1 ms slots, 20 ms frame, two-frame superperiod 40 ms. Average ON-time is 12.5%, but individual frame duties are 10% and 15%. This is temporal dithering with deliberate low-frequency modulation, not improved within-frame timing resolution. Active-LOW electrical HIGH-duty averages 87.5%. It may visibly flicker and is not a motor driver.

**Ex10:** rising-edge periods 20..500 ms; both levels >=2 ms. Integer IIR rounds corrections toward zero, so the estimate may settle within 3 ms of the input period. Any observed rising edge resets the activity age, even if its period is outside the filter range; only in-range intervals update the estimate. After timeout, first edge clears the alarm and re-primes without learning from the stale interval. This is an activity monitor, not a validated safety watchdog.

**Ex11:** sampled transitions need both levels >=2 ms. Full queue drops the newest event; lost saturates at 65535. With normal fast foreground execution it should not fill. Raw mechanical inputs create multiple records. clock_ms and processed wrap modulo 2^32. A future second producer or consumer requires a new concurrency design.

**Ex12:** clean levels >=2 ms. First rising edge primes; each 90..110 ms interval advances progress. Four valid intervals form a group; subsequent groups can be counted while locked. A gap >110 ms unlocks once and drops acquisition. A too-early edge is an error and becomes the new timing reference. Errors/good_frames saturate at 65535. Window boundaries have 1 ms sampling uncertainty.

## Support modules and delay helpers

board.c initializes ports, watchdog, clocks and timers. timebase.c starts Timer2; route0.c routes T0. mcu_regs.h is a **project-local subset** of the device definitions in C51 syntax, including the additional INT0 controls and U32 type. Do not include a second device/SFR header alongside it.

Corrected functions.c/functions.h are included for reuse, but advanced Targets deliberately do not link or call blocking delay helpers. delay_us and delay_ms accept U16 arguments 0..65535. Zero returns without modifying T3; microsecond requests split into <=16000 us chunks to avoid 16-bit multiplication overflow. Delays take exclusive ownership of Timer3, leave it stopped and are not reentrant. They preserve caller SFRPAGE, T3 CKCON bits and ET3 mask, but do not restore the old Timer3 count/mode. Require SYSCLK=48 MHz; actual delay includes setup, polling and interrupt overhead. Do not call from an ISR.

## Validation and its limits

`VALIDATION.txt` records: all 12 Target dependencies, one main per Target, transformed C90 syntax checks, and executable host boundary tests using actual transformed firmware for all twelve examples. Covered cases include pending overflow, 32-bit wrap, valid/invalid pulse widths, reciprocal wrap/timeout, duty publication, skipped releases, invalid Gray transitions, sequence rejection, histogram publication, PWM slot totals, adaptive recovery, queue overflow/order and timed lock loss.

Host tests replace SFR/bit declarations with ordinary independent volatile variables, replace U32 with uint32_t, remove ISR attributes, and inject timer/edge events manually. They do not emulate pin latches, Crossbar, hardware GATE, overflow flag clearing, electrical timing, or interrupt priority. Gate/counter timing values are injected, not physically measured.

**Native Keil C51 compile/link, linker memory/stack checks, ISR worst-case execution time and physical-board tests have not been performed.** No HEX or claim of a successful native build is supplied. Measure ISR duration and confirm it is comfortably below 1 ms, especially in the measurement/publication tasks. Overflow flags cannot queue multiple missed events. Do not add slow I/O or delay calls inside ISRs.

## Sources

Silicon Labs C8051F38x Data Sheet Rev.1.5, sections 15/16/19/20/26, including SFR addresses, IT01CF polarity, GATE behavior and Timer2 clock selection:
https://www.silabs.com/documents/public/data-sheets/C8051F38x.pdf

Clock/interrupt definitions were also checked against the supplied 711911 formula sheet. The algorithms, task statements and solutions are newly written for this pack.
