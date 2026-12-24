# ElecStudy.org — Controlled Development Roadmap (v3.1)

- **Baseline:** Phase 0 complete (2026-12-24T14:15:00+02:00, SHA `7322ec82ea34431dda6eb6e0c1e2908d9d4b0a34`).

## Phase 1 — Design System, Shared Shell & CS-001 Compliance (Next — Awaiting Approval)
1. Extract shared `shared/site-config.js` (CS-001 constants + YouTube/sidebar config) and `shared/shell.js` (reusable sidebar + CS-001 global footer with screen + `@media print` styling).
2. Wire CS-001 footer into `index.html`, `courses/electricity/index.html`, and `courses/electricity/lesson.html`.
3. Fix `index.html` Electricity tile link (`courses/electricity/#chapters`) and localize homepage tile thumbnails so zero assets depend on `elecstudy.org/wp-content/`.
4. Apply owner's 2026-12-24 Electricity UI cleanup: remove empty `תרגול ממבחנים` buttons and clean practice/solution labels (remove `סגנון מייק`, `20 שאלות`, `(4)`).
5. Create automated CS-001 + DF-001 check script and capture desktop/tablet/mobile baseline screenshots.

## Phase 2 — Portal Navigation & CS-001 PDF Stamping
- Stamp CS-001 footer on all 60 ElecStudy-owned Electricity PDFs (preserving 49 third-party exam PDFs untouched).
- Complete site-wide navigation, 404/not-found handling, and searchable course index.

## Phase 3 — Reusable Course Templates
- Generalize `course.js` / `course.css` / `lesson.js` so any course only needs its own `course.json` + `lessons.json` + `materials/<slug>/`.

## Phase 4 — Controlled Course Migration Batches
- **Batch 1 (Core Electronics):** Analog (`תקבילית`), Digital (`ספרתית`), Switching (`מיתוג`).
- **Batch 2 (Microcontrollers — highest archive readiness):** ESP32 MicroPython (21 ch), Arduino Uno (350 sketches), C8051F380, ESP32 Arduino, VHDL.
- **Batch 3 (Programming & Simulation):** C Language, Python, MultiSim & Proteus, Linear Circuits.
- **Batch 4 (Projects, Advanced & Remaining):** Automation/Robotics/Instruments/Projects, Computer Networks, Interesting Circuits, Control, Scratch, Matlab.

## Phase 5–9 — Ecosystem Integration, Content Admin, Full QA & Production Migration
- Phase 5: Port WP PHP tools (`resistor-color-calculator`, `c8051f380-configurator`) to static JS; link external GitHub Pages labs.
- Phase 6: Lightweight JSON content-maintenance workflow & CS-001 PDF generator helper.
- Phase 7: Full functional, educational, visual, RTL/LTR, and CS-001 QA gate.
- Phase 8–9: SiteGround audit, backup, URL redirect map, DNS migration plan (only on explicit owner authorization).
