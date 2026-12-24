# ElecStudy Design System Reference — DF-001 (v1.0)

- **Reference Implementation:** `https://markalex012.github.io/elecstudy/courses/electricity/#chapters`
- **Extracted From:** `style.css?v=6`, `course.css?v=10`, `lesson.css?v=7`, `index.html`, `courses/electricity/index.html`, `course.js?v=11`, `lesson.js?v=10`
- **Audit Date:** 2026-12-24T14:15:00+02:00

## 1. Visual Identity Tokens (Extracted Directly from Source CSS)

- **Primary ink:** `--ink: #321052` (base `#2e134f`)
- **Primary purple accent:** `--purple: #7533a3` (base `#6a2a9b`)
- **Borders / hairlines:** `--line: #ccb8e6` (base `#ded1ed`)
- **Soft lavender surface:** `--paper: #eee4fa` (base `#f4eefb`)
- **Page background:** Pure white `#ffffff` site-wide surface (only `.hero` preserves the purple electronics banner `arduino-banner.png`).
- **Typography:** `system-ui, Arial, sans-serif`, `100%/1.5`, RTL (`lang="he" dir="rtl"`), LTR (`dir="ltr"`) for formulas, code, URLs, and CS-001 copyright footer.
- **Border radii:** Cards `18px` / `1rem`, buttons `0.75rem`, pills `999px`, hero `14px`.

## 2. Layout & Grid Architecture

- **Global Shell (`.layout`):** 2-column CSS Grid — `grid-template-columns: minmax(0, 1fr) clamp(190px, 15.7vw, 265px); gap: 6px; padding: 4px; max-width: 1720px; margin: auto;` (in RTL, `<main>` sits on the right and `<aside>` sits on the left).
- **Responsive breakpoints:**
  - `> 1050px`: 3-column catalog & chapter card grid (`repeat(3, minmax(0, 1fr))`).
  - `<= 1050px`: 2-column grid.
  - `<= 740px`: Single-column layout (`grid-template-columns: 1fr`), sidebar stacked below main content.
  - `<= 480px`: 1-column catalog cards.

## 3. Mandatory Left Sidebar (`<aside>`) — Exact Approved Order

1. **ElecStudy logo** (`.brand` with `Icon.jpg` + `ElecStudy`)
2. **ElectricLab 2036** (`.featured` → `https://markalex012.github.io/electrolab-he/electriclab2036/index.html`)
3. **קורסי AI** (`<details class="side-group">` — 2 prompt-engineering links)
4. **מעבדות אקדמיות** (`<details class="side-group">` — 4 academic lab links)
5. **פרויקטים אישיים** (`<details class="side-group">` — 2 personal project links)
6. **YouTube** (`<details class="side-group">` — channel `@markalex012` + 8 playlists)
7. **תרומה דרך PayPal** (`.button.paypal`)

*Phase 1 Action:* Extract `<aside>` and `<header class="hero">` + new CS-001 `<footer>` into shared reusable JS/HTML components so all pages stay 100% synchronized.

## 4. Golden Reference Course Architecture (`courses/electricity/`)

- **Course Header (`.course-bar`):** Breadcrumbs, metadata pills (`כיתה י״ג`, `סמל 11.9001 · 112 שעות`, `מעבדה 11.9011`, accent `שאלון 711001`), title, subtitle, and official docs row.
- **Resource Tabs (data-driven counters in `course.js`):**
  - `פרקי לימוד` (16) | `מעבדות` (9) | `נוסחאון ומסמכים` (4+4) | `בחינות גמר 711001` (15) | `בגרות תיכון 815381` (12) | `בחינות מה״ט 90711` (22)
- **Chapter Cards:** 3-column RTL grid of expandable `<details>` cards with chapter number, subject SVG icon, title, hours/track badge, subtopics, and typed resource buttons (`lesson`, `pdf`, `video`, `practice`, `solution`).
