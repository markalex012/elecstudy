# C8051F380 Timers and Counters: Intermediate Lab Pack

## Contents and scope

This package contains **12 complete reference solutions: two foundation examples plus ten more challenging tasks**. Each solution has its own Keil uVision Target. Task statements and acceptance checks are in `TASKS_EN.md`; source files contain short English explanations.

Target MCU: **Silicon Labs C8051F380**, Keil **C51**, SMALL memory model.
Nominal SYSCLK: **48 MHz**, internal HFO selected directly by CLKSEL=0x03.
Timer tick: **48 MHz / 12 = 4 MHz**, 0.25 microseconds, with CKCON=0.

These programs demonstrate embedded timing, not precision instrumentation or safety controls. They are new solutions, not just renamed versions of the five original files.

## Quick start in Keil

1. Extract the whole ZIP to a new directory. Do not merge with old project files.
2. Open `start.uvproj` in uVision with C51 and C8051F380 device support installed.
3. Select one of the twelve Targets, beginning with `ex01` through `ex12`.
4. Run **Project > Rebuild all target files**. Use Batch Build to build all Targets.
5. Check **Options for Target > Device**: Silicon Labs C8051F380.
6. Before downloading, configure **Debug** and **Utilities** for your installed Silicon Labs driver and actual C2 adapter. The project keeps the original legacy Silicon Labs driver path, but removes its unverified F340 DLL arguments. Driver availability and debugger settings must be checked locally.
7. HEX generation is enabled. Each Target uses its own `Objects` and `Listings` subdirectories.

Exactly one example containing `main()` is compiled per Target. Do not add all example files into a single Target. Standard Keil startup is expected; no custom STARTUP.A51 is supplied. If your installation uses custom startup code, check its compatibility separately.

## Required wiring

The actual training-board schematic was not provided. The following are **explicit wiring assumptions**, not a claim about your board. Disconnect conflicting onboard devices before using these pins.

| Signal | MCU port pin | Connection / interpretation |
|---|---|---|
| LED1 | P0.5 | Active LOW: VDD -> series resistor -> LED anode; cathode -> P0.5 |
| LED2 | P0.6 | Same active-LOW connection |
| Button B1 | P0.2 | Normally open button to GND; released=1, pressed=0 |
| Button B2 | P0.3 | Normally open button to GND; released=1, pressed=0 |
| External counter T0 | P0.0 | Clean digital pulses, falling edges counted; common GND |
| External counter T1 | P0.1 | Clean digital pulses, falling edges counted; common GND |
| Binary output bus | P2.0..P2.7 | RAW logic bits; optional logic analyzer or resistor-equipped LEDs |
| Traffic red / amber / green | P2.0 / P2.1 / P2.2 | For ex10 only: active HIGH LEDs, each through a resistor to GND |

Use a resistor for each LED, for example 1 kohm for a modest LED current at 3.3 V. Use logic levels compatible with the MCU and its datasheet; never connect a motor or power load directly to a port pin. The PWM task is an LED demonstration.

P0.5/P0.6 are configured push-pull. P0.0..P0.3 remain open-drain with their latches released HIGH and digital input mode enabled. Internal weak pullups are enabled; external pullups may be added for the buttons if required by the board or wiring.

P2 is push-pull in this package. Ensure it is not connected to another actively driven bus. If the training board has active-LOW P2 LEDs, their visible pattern is the complement of the RAW binary value. The programs do not invert the numeric output.

`counter0_route()` enables only T0 and leaves only P0.0 unskipped: XBR1=0x50, P0SKIP=0xFE.
`counter1_route()` enables only T1 and leaves only P0.1 unskipped: XBR1=0x60, P0SKIP=0xFD.
No UART peripheral is enabled, so P0.5 remains a GPIO in these examples.

To change LED pins, update BOTH the `sbit` declarations in `board.h` and the push-pull mask in `board.c`. To move a counter input, update routing and its matching skip mask. Recheck all board connections after any change.

## Targets and expected behavior

All times are nominal unless explicitly described as approximate. Interrupt output edges include ISR latency and jitter.

| Example | Category | Result / test input |
|---|---|---|
| 01 | Foundation: Timer3 blocking helper | LED1 toggles approximately every 100 ms; complete period about 200 ms |
| 02 | Foundation: T2 1 ms autoreload IRQ | LED1 toggles every 500 ticks; complete period nominally 1 s |
| 03 | Task 1: independent rates | LED1 toggles every 250 ms, LED2 every 700 ms; complete periods 500/1400 ms |
| 04 | Task 2: asymmetric waveform | LED1 ON 200 ms, OFF 800 ms; P0.5 LOW duty 20%, HIGH duty 80% |
| 05 | Task 3: external pulse divider | T0 counts 100 falling edges per output toggle; 1 kHz input -> output complete-wave frequency 5 Hz |
| 06 | Task 4: frequency gate | 1 kHz on T0 -> `measured_hz` about 1000, P2 about 232 (0xE8); LED1 toggles each sample |
| 07 | Task 5: stopwatch | B1 starts/pauses; B2 clears and pauses. `elapsed_cs` is centiseconds; wraps after 600 s |
| 08 | Task 6: retriggerable one-shot | Stable B1 press turns LED1 ON for 3 s; another press restarts the interval |
| 09 | Task 7: LED PWM | 50 Hz nominal; starts at 50% LED ON time. B1 cycles 75%,100%,0%,25%,50% |
| 10 | Task 8: traffic FSM | RED 3 s -> RED+AMBER 1 s -> GREEN 4 s -> AMBER 1 s, repeating |
| 11 | Task 9: missing-pulse detector | With 10 Hz on T0, alarm LED1 stays OFF; removing input lights it after about 500 ms |
| 12 | Task 10: tachometer | 100 Hz on T1 with 2 pulses/revolution -> about 3000 RPM; alarm ON at >=3000, OFF at <=2400 |

LED toggle interval is HALF of a complete square-wave period. Ex05 divides input frequency by 200 for a complete output waveform, because each half-cycle consumes 100 falling edges.

### Measurement ranges and limitations

- Ex05: intended teaching range 1..1000 Hz, clean digital pulses. One Timer0 ISR must be serviced for every 100 input edges.
- Ex06: intended range 0..20 kHz. Each measurement gate is approximately 1 s, with a short blind interval while the counter is stopped/reset. Expect edge quantization, oscillator error and gate-boundary jitter. TF0 sets LED2 ON on overflow; that sample is invalid and its numeric value is only the wrapped remainder.
- Ex11: intended range 0..100 Hz, sampled every millisecond. It compares the low counter byte. Do not use high-rate input: a multiple of 256 pulses between reads could alias to no change. At startup, a 500 ms grace interval is allowed. TF0 is unused; low-byte changes are enough at the stated rate.
- Ex12: intended range 0..200 Hz, 2 pulses/revolution, nominal 0..6000 RPM. One pulse per gate is 30 RPM. Samples above 200 pulses or with TF1 set are invalid: `sample_valid=0`, rpm=0, LED2 ON and high-speed indicator OFF. Counter-stop dead time also applies here.

The first gate in ex06/ex12 includes a short setup interval before T2 starts. Later gates have short counter-reset dead time. For calibrated measurement, use hardware gating/capture or account for the measured gate time.

## Timing architecture and arithmetic

`board.c` performs common initialization; read it together with each example. `timebase.c` starts Timer2 in 16-bit autoreload mode:

```
f_timer = 48,000,000 / 12 = 4,000,000 Hz
N = 4,000,000 * 0.001 = 4000
reload = 65536 - 4000 = 61536 = 0xF060
```

Timer2 hardware reloads both bytes on overflow. The Timer2 ISR uses `interrupt 5` and clears TF2H in software. TF2LEN is disabled; the low-byte flag is not an interrupt source in this configuration. Timer0 uses `interrupt 1` in ex05; TF0 is cleared by hardware on vectoring to the ISR.

All provided application code stays on SFRPAGE=0. Functions accessing paged timer registers depend on that rule. If new code changes SFRPAGE, save/select/restore it inside every affected ISR.

ISR work must finish well before the next 1 ms overflow. Timer overflow flags do not queue multiple missed events. Do not add blocking delays, printing or slow communication in an ISR. Breakpoints and single-stepping disrupt timing. Scope measurements are required to establish actual worst-case ISR execution time on the C51 build.

Button algorithms require 20 consecutive one-millisecond samples different from the stable state. A held button generates only one press event. Timing starts from the **recognized** press, not from the first mechanical contact. Stopwatch reset has priority over start/pause if both presses are recognized together.

Shared debug variables are volatile. Their state is owned by the ISR. A future foreground reader of a 16-bit variable must copy it atomically, for example:

```c
U8 saved_ea;
U16 local_copy;
saved_ea = EA;
EA = 0;
local_copy = elapsed_cs;
EA = saved_ea;
```

Keep the critical section short. Volatile alone does not make a multi-byte access atomic.

## Support files

- `board.h`, `board.c`: wiring assumptions and common setup.
- `timebase.c`: Timer2 1 ms autoreload initialization, linked only where needed.
- `route0.c`, `route1.c`: explicit external counter routing, linked only where needed.
- `debounce.h`: per-button debounce macro; used by ex07/ex08/ex09.
- `mcu_regs.h`: project-local C51 SFR subset, **not the complete Silicon Labs device header**. Includes the additional Timer2 registers and ET2 needed here. Do not include another SFR/device header alongside it. More peripherals require more definitions or a consistent migration to the complete vendor header.
- `functions.h`, `functions.c`: corrected Timer3 delay helpers, linked in ex01 only. Other examples do not use blocking delays.

### Delay helper contract

`delay_us(U16 us)` and `delay_ms(U16 ms)` each accept 0..65535; zero returns without touching Timer3. Microsecond requests are split into chunks of at most 16000 us, so multiplying a chunk by four fits in 16 bits. A direct overflow-flag test replaces ACC manipulation.

These helpers require SYSCLK=48 MHz. They explicitly select Timer3 SYSCLK/12 and preserve its CKCON clock-selection bits, the caller's SFRPAGE and ET3 mask. They take exclusive ownership of Timer3, replace its mode/count/reload, and leave it stopped. They do NOT preserve a previously running Timer3 job. Call them from foreground code only; do not share Timer3 with another module or call the helpers reentrantly.

Delay time includes function/setup/polling overhead and any other interrupts; short microsecond delays have significant relative error. These helpers are unsuitable for calibrated pulse widths.

## Validation performed

See `VALIDATION.txt`. Checks include all 12 Target source lists and local includes, one main per Target, distinct output directories, transformed ISO C90 syntax, executable host tests of all 11 ISR-based examples, debounce/timing boundaries, PWM duty counts, counter snapshots, missing-pulse recovery, RPM hysteresis and invalid samples. Every 0..65535 microsecond argument was checked for arithmetic overflow/chunk accounting, and the actual transformed helper was tested for zero-input behavior.

Host tests replace SFR and bit declarations with independent ordinary volatile variables and invoke ISRs manually. They do not emulate the MCU, pin latches, Crossbar, hardware overflow or automatic TF0 clearing. C51-only declarations and ISR calling conventions are not validated by GCC.

**Native Keil C51 compilation/linking and physical-board execution have not been performed.** No HEX or build-success claim is supplied. After building locally, verify the C2 driver and wiring, measure waveforms, check ISR duration, and test counters with a known pulse source.

## Documentation basis

Silicon Labs C8051F38x Data Sheet, Rev.1.5: SFR map/Table 15.2; interrupts; oscillator/Flash timing; Crossbar; Timer0/1 and Timer2/3.
https://www.silabs.com/documents/public/data-sheets/C8051F38x.pdf

Also cross-checked against the supplied 711911 formula sheet for CKCON, TMOD, TCON and interrupt numbering.
