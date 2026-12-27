# Twelve Advanced Assignments

For every assignment submit: timer/resource allocation, register configuration, arithmetic/range proof, algorithm/state diagram, complete source, expected waveform or event timeline, and measured validation. Explain what happens at timeout, overflow and simultaneous events. The matching exNN file is the full reference solution; README_EN.md defines wiring, limits and interpretation.

## 01 - Extend and snapshot an external counter

Extend Timer0 external counting to 32 bits with a software high word. Every 100 ms, publish a coherent count including an overflow whose ISR is still pending. Demonstrate why simply reading a high word and two hardware bytes can fail. State the deliberate blind-time tradeoff of stopping T0 during the snapshot.

Tests: 65534 accepted pulses; 65539 with TF0 pending; another serviced overflow; wrap from 0xFFFFFFFF to zero. Explain why making Timer0 ISR higher priority would invalidate this particular shared-state design.

## 02 - Hardware-gated pulse width

Measure a HIGH pulse on P0.2 using Timer0 hardware GATE and INT0 active-HIGH polarity, with 1 MHz timer clock. Timer2 may supervise acquisition but must not define the measured HIGH interval by software start/stop on its edges.

Tests: 2,10,60 ms HIGH pulses, LOW gaps >=2 ms; boot while HIGH; a pulse longer than timer capacity. Reject invalid measurements and recover after LOW. Explain why resolution differs from accuracy and why rearming constrains the input waveform.

## 03 - Reciprocal frequency and timestamp wrap

Timestamp INT0 falling edges using free-running Timer1 at 1 MHz. Obtain period by unsigned modular subtraction, including a timer wrap. Convert to centihertz in foreground using an atomic snapshot. Invalidate after 60 ms without edges and require re-priming.

Tests: 20,100,500 Hz; one timestamp near 65535 followed by a wrapped timestamp; missing input; out-of-range short interval. Explain why an arbitrarily slow signal cannot be recovered from 16-bit timestamp differences.

## 04 - Complete-cycle HIGH-duty measurement

Use a 1 ms observer to measure a complete rising-to-rising period and the HIGH part of that same cycle. Publish period, HIGH time, validity and HIGH duty in parts per thousand. Keep division outside the ISR and ensure the foreground cannot combine different cycles.

Tests: 100 ms / 25 ms HIGH -> 250 permille; 100 ms / 75 ms -> 750; constant HIGH/LOW -> timeout invalid. Explain sampling quantization and why a constant level is not a measured 0%/100% repeating waveform.

## 05 - Phase-preserving scheduler across clock wrap

Build a cooperative scheduler on a 32-bit millisecond clock with periods 17,113,997 ms. Preserve phase with absolute deadlines. If foreground is late, run each due job once, count the skipped releases and advance its deadline in constant time. Do not use a loop replaying all missed jobs.

Tests: exact deadline; a foreground pause; multiple skipped releases; deadlines on either side of 32-bit wrap. Prove the unsigned half-range comparison condition and explain how it limits admissible lateness.

## 06 - Quadrature transition validation

Decode sampled A/B Gray-code states into a modulo-32-bit position, four counts per complete quadrature cycle. Reject illegal two-bit transitions, record diagnostics and resynchronize. Do not fabricate an intermediate state.

Tests: 00->01->11->10->00 gives +4; reverse gives -4; 00->11 records an error without displacement. Explain aliasing from missed states, the required input-rate bound and why mechanical debounce is a separate problem.

## 07 - Nonblocking pulse-sequence engine

A debounced press launches ON10/OFF20/ON30/OFF40/ON50/OFF60 ms. Execute a table-driven phase engine with bounded ISR work. Reject and count requests received while busy; do not silently queue or restart. Define simultaneous completion/trigger ordering.

Tests: all six durations; total busy time 210 ms; a fresh press while busy; button held through completion; recognized press on the completion tick. Extend the table without introducing blocking waits.

## 08 - Interval jitter statistics

Measure 32 consecutive rising-edge intervals around nominal 100 ms. Publish min/max/mean and fill seven bins: <=97,98,99,100,101,102,>=103 ms. Drop partial blocks on a 2000 ms timeout. Use sufficiently wide accumulators and foreground arithmetic.

Tests: 32 identical intervals, a mixed-jitter block, a maximum accepted interval, timeout mid-block, and recovery. Distinguish a live/current-block histogram from the last published scalar statistics. Propose a double-buffer extension if a permanently frozen common snapshot is required.

## 09 - Fractional-duty temporal PWM

Generate average LED ON-duty 12.5% with 1 ms slots and a 20 ms frame. A single frame cannot represent 2.5 slots: use an error accumulator to distribute 2-slot and 3-slot pulses across frames.

Tests: exactly five ON slots in two complete frames; long-run average; no accumulating arithmetic error. State the frame frequency, superperiod and electrical HIGH-duty for an active-LOW LED. Explain why temporal dithering does not improve within-frame resolution.

## 10 - Adaptive pulse watchdog

Estimate rising-edge period using integer first-order filtering with gain 1/4. Set a missing-activity timeout to three times the estimate. Accept period updates only in 20..500 ms. On alarm, invalidate the prior reference so the first recovery edge cannot train the filter on a stale interval.

Tests: steady 100 ms input, step to 200 ms, input removal, first recovery edge and subsequent valid interval. Describe integer rounding deadband. Explicitly discuss the reference solution's policy that any observed rising edge resets activity age, including an interval rejected by the filter.

## 11 - Timestamp queue between ISR and foreground

Record sampled input changes as {32-bit timestamp, level} in an 8-slot ring buffer with ISR producer and foreground consumer. Commit complete records before publishing head. Reserve one slot to distinguish full/empty. Drop newest on overflow and use a saturating loss counter.

Tests: event order; head/tail wrap; seven queued records; eighth dropped; consumer resume; clock wrap. Explain the ownership of each index, the bounded interrupt-disabled copy and the design changes needed for a second producer.

## 12 - Time-window pulse protocol

Recognize a signal only after four consecutive rising-edge intervals of 90..110 ms. First edge acquires a reference. Unlock on a too-early edge or gap >110 ms; define whether the faulty/new edge becomes the next reference. Count complete valid groups and errors with saturation.

Tests: four 100 ms intervals; 89/90/110/111 ms boundaries; missing edge; recovery; continued valid groups while locked; counter saturation. Show why a simple total edge count cannot implement this temporal protocol.
