# ElecStudy — handover after the 2026-12-24 night session

Status at 22:55 (quota exhausted on both model pools). Everything below is on `main` unless marked otherwise.

## Done and published
- Electricity course: 16 chapters, 22 practice packs (20 problems each) with Mike-style solutions, labs, exams.
- Analog (11.9003): 7 lessons + 7 labs (11.9007) + 7 exams 711001 with 28 solutions + 19 presentations.
- Magalim Elektronim (כיתה י״ד, 139 שעות, 9 פרקים, שאלון 711003): course shell, 9 lessons (6 existing + 3 new: ch1, ch5, ch9), 7 labs, practice + solution packs (chapters 2,3,4,6,7,8).
- Homepage DF-001, CS-001 footer, sidebar with 3 tracks.

## Not finished (re-run these, nothing was saved by the failed agents)
1. Analog practice PDFs + solutions, ch1..ch7 (20 problems each).
   - On disk but NOT validated and NOT wired: `courses/analog/solutions/ch01-solutions.json`, `ch06-solutions.json` (untracked).
   - Their practice PDFs (`materials/analog/practice/chNN-practice.pdf`) do not exist.
2. Magalim Elektronim: 9 lessons (`courses/linear-circuits/lessons.json`), 7 labs (`materials/linear-circuits/labs/`), practice+solution packs for ch2,3,4,6,7,8 (ch1, ch5, ch9 pending).
3. Wire each finished pack into `courses/<course>/course.json` (kind: practice / solution) and bump `?v=` in the course `index.html`.

## Rules to keep
- Hebrew UI, Russian chat. No "סגנון מייק" / "(20 שאלות)" in labels. No "(מקור: ...)" tags.
- Every owner-made PDF page carries the CS-001 footer. Verify with pymupdf.
- Every numeric answer verified in Python. Every SVG parsed with xml.etree.
- Run `python tools/check_phase1.py` before each push. `git push` needs BypassSandbox.

## Lessons about quota
- Parallel subagents each re-read PDFs as images and write 200-300 KB JSON; this drained both pools.
- Prefer deterministic Python generators over LLM-written JSON, and 2-3 agents at a time, not 9.
- Start a fresh conversation for the next session; this one carries ~600K tokens of context.
