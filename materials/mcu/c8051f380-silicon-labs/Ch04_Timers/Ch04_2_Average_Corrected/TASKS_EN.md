# Ten Intermediate Tasks: Timers and Counters

Use a C8051F380 at nominal SYSCLK=48 MHz in Keil C51. Follow the wiring in README_EN.md. Examples 01 and 02 are foundations; tasks below correspond to examples 03..12. Each provided .c file is a complete reference solution. Try solving the task before reading it.

## Task 1 - Two independent rates (ex03)

Use a single Timer2 1 ms interrupt to toggle LED1 every 250 ms and LED2 every 700 ms. Do not use blocking delays or a second hardware timer. Neither channel may reset the other's elapsed-time counter.

Acceptance: complete periods are 500 ms and 1400 ms; both LEDs toggle together after 3500 ms. Explain why a toggle interval and a complete period differ.

Extension: change the intervals to 125 and 333 ms without changing the timer reload.

## Task 2 - Asymmetric signal (ex04)

Generate a repeating 1 s cycle: LED1 ON for 200 ms and OFF for 800 ms. Start with LED ON. Use a software phase counter driven by Timer2; no delay functions.

Acceptance: at the MCU pin, LOW lasts 200 ms and HIGH lasts 800 ms. State both LED ON-duty and electrical HIGH-duty.

Extension: preserve the 1 s period but increase ON-duty to 35%.

## Task 3 - External divide-by-N counter (ex05)

Configure Timer0 as an 8-bit autoreload external counter. Toggle LED1 after every 100 falling edges on P0.0 using its overflow interrupt. Calculate the initial TH0/TL0 values and explicitly route T0 through Crossbar.

Acceptance: preload 0x9C; after 100 pulses output toggles once; after 200 it returns to its initial state. A 1 kHz input produces a 5 Hz complete output waveform. Use a generator, not a raw mechanical button.

Extension: choose N=125 and derive the resulting output frequency at a 2 kHz input.

## Task 4 - Frequency measurement by a gate (ex06)

Count falling edges using Timer0 Mode1 counter while Timer2 defines a nominal 1 s gate. Freeze the counter briefly, take a coherent two-byte snapshot, clear it and restart. Publish the result in volatile measured_hz and its low byte on P2. Indicate overflow separately.

Acceptance: at 1000 Hz input, measured_hz is approximately 1000 and P2 approximately 0xE8. Test 0 Hz and a second known frequency within 0..20 kHz. Identify quantization error and dead time.

Extension: make the gate 500 ms and explain the new frequency resolution and scaling.

## Task 5 - Debounced stopwatch (ex07)

B1 starts or pauses a centisecond stopwatch. B2 clears the reading and pauses it. Both buttons require 20 ms debounce; holding a button must not repeat its event. Reset wins simultaneous recognized presses. Wrap at 600 seconds.

Acceptance: elapsed_cs advances by 100 per nominal second while running, stays fixed while paused, resets to zero on B2, and wraps from 59999 to 0. P2 displays only the low byte, not decimal digits.

Extension: add an atomic foreground read of elapsed_cs and explain why volatile is insufficient by itself.

## Task 6 - Retriggerable one-shot (ex08)

A recognized B1 press turns LED1 ON for 3000 ms. A fresh press during that interval restarts the whole interval. Holding B1 must not keep the output ON indefinitely. Begin with the LED OFF.

Acceptance: LED is OFF before the trigger, ON for 3000 timer ticks after recognition, and retriggers correctly after a debounced release/press.

Extension: turn it into a non-retriggerable one-shot and compare the traces.

## Task 7 - Frame-latched software PWM (ex09)

Generate LED PWM using a 20-slot frame, each slot 1 ms. Start at 50% LED ON-duty. Each recognized B1 press advances by 25 percentage points, wrapping after 100% to 0%. Latch a changed duty only at the next frame boundary.

Acceptance: frame frequency is nominally 50 Hz. ON slots per frame are 0,5,10,15 or 20. At the active-LOW LED pin, HIGH-duty is the complement of LED ON-duty. At 0% and 100% there must be no unwanted one-slot pulse.

Extension: explain the tradeoff between PWM frequency and duty resolution when the interrupt rate is fixed.

## Task 8 - Traffic-light state machine (ex10)

Drive active-HIGH red/amber/green LEDs on P2.0/P2.1/P2.2 using a timed finite-state machine: RED 3000 ms, RED+AMBER 1000 ms, GREEN 4000 ms, AMBER 1000 ms. No blocking delays.

Acceptance: output sequence is 0x01,0x03,0x04,0x02; complete cycle 9 s; all other P2 bits remain LOW.

Extension: add an all-red transition without changing the 1 ms timebase.

## Task 9 - Missing-pulse alarm (ex11)

Use Timer0 as an external counter and inspect its low byte every millisecond. If it has not changed for 500 samples, turn alarm LED1 ON. A newly observed count change clears the alarm and restarts the timeout. LED2 indicates observed activity.

Acceptance: a clean 10 Hz input keeps the alarm OFF; removing it lights the alarm approximately 500 ms after the last observed pulse; a new pulse clears it. Allow the same grace period after startup. Restrict the source to 0..100 Hz.

Extension: explain how comparing only a low byte can miss activity at high pulse rates and design a more general detector.

## Task 10 - Tachometer with hysteresis (ex12)

Use Timer1 external counting on P0.1 and a nominal 1 s Timer2 gate. The sensor provides 2 pulses per revolution. Publish RPM and a sample-valid flag. Turn a high-speed indicator ON at >=3000 RPM and OFF at <=2400 RPM; keep its previous state between these thresholds.

Acceptance: 100 pulses/gate -> 3000 RPM and indicator ON; 90 -> 2700 and hold previous state; 80 -> 2400 and OFF. An invalid sample (overflow or >200 pulses/gate) sets the fault LED, clears RPM and switches the high-speed indicator OFF. Supported input is 0..200 Hz.

Extension: change the sensor to 4 pulses/revolution and recalculate scaling and resolution.

## Suggested student submission for each task

Submit a register configuration table, preload/divider calculations, source code, expected waveform or state timeline, measured result, and a short explanation of timing limits. Distinguish hardware counting from software event counting and name the timer actually doing the work.
