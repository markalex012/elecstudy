# ElecStudy.org — Phase 0 Current State Audit

- **Project ID:** 005 | **Date:** 2026-12-24T14:15:00+02:00 | **Lead Agent:** Google Antigravity
- **Git Baseline:** Branch `main`, SHA `7322ec82ea34431dda6eb6e0c1e2908d9d4b0a34`, clean working tree prior to Phase 0 docs.

## 1. New Website (`D:\Development\elecstudy`)
- **Total files:** 525 (153.43 MB, excluding `.git`).
- **HTML pages:** 3 (`index.html`, `courses/electricity/index.html`, `courses/electricity/lesson.html`).
- **Shared assets:** `style.css`, `course.css`, `lesson.css`, `course.js`, `lesson.js`, `tiles.js`, `arduino-banner.png`, `hero.jpg`, `Icon.jpg`.
- **Electricity course data:** `course.json` (16 chapters, 9 labs, 4 officialDocs, 4 formulas, 15× 711001, 12× 815381, 22× 90711), `lessons.json`, 17 solution/video packs in `courses/electricity/solutions/`, and 109 PDFs in `materials/electricity/`.
- **Key findings:**
  1. `index.html` Electricity tile still links to `https://elecstudy.org/electricity/` instead of `courses/electricity/#chapters`.
  2. All 22 homepage tile thumbnails hotlink `https://elecstudy.org/wp-content/uploads/2026/04/*.jpg`.
  3. Sidebar markup is copy-pasted across all 3 HTML files.
  4. **0 / 3** HTML pages and **0 / 60** ElecStudy-owned PDFs include the mandatory CS-001 copyright footer.
  5. Owner requested (2026-12-24 09:50) removing empty `תרגול ממבחנים` placeholders and simplifying practice/solution button labels (removing `סגנון מייק`, `20 שאלות`, `(4)`) — queued for Phase 1 immediately upon authorization.

## 2. Local Archives & Ecosystem
- **`D:\Development\www.elecstudy.org`:** 2,796 files (4.60 GB) across 13 top-level folders (mirrors OneDrive archive 1:1). Strongest ready-to-migrate trees: `Microcontrollers` (2,523 files — Arduino 350 sketches, C8051F380, ESP32 Arduino, ESP32 MicroPython 21 chapters), `אל-קה_תקבילית` (51 files), `אל-קה_ספרתית` (36 files), `מערכות_ספרתיות` (10 folders), `MultiSim` (44), `Proteus` (78), `שפות_תכנות` (19).
- **`D:\ElecStudy`:** 2,043 files (1.40 GB) — valuable supplementary exams (`Exams`: 60), syllabi (`Silabuses`: 51), projects (`Projects`: 436), `CodeAndHardware` (433), `תרגילים בבקרים` (281), plus third-party teacher folders requiring copyright clearance.
- **`D:\My_Books` (engineering folders only):** 169,258 files (63.7 GB) — private library, **do not publish**.
- **`VibeCoding`:** 24 ElecStudy-related projects & WordPress PHP plugins discovered (`electriclab-github`, 4 academic labs, 3 prompt-engineering courses, `sensor_book_atlas`, `servo_anatomy`, and 6 WP PHP plugins needing static JS porting or replacement before Phase 8).
