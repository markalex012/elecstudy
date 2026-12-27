# -*- coding: utf-8 -*-
"""Remove dead links to the old WordPress site (www.elecstudy.org) and non-YouTube
.mp4 videos from the existing course JSON files. Old PDF presentations are re-pointed
to their local copies in materials/<course>/presentations/."""
import json, os, sys, io, re

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8")
R = r"D:\Development\elecstudy"

# Old upload basename -> local relative path (from course dir)
MOVE_PDF = {
    "מקורות_אנרגיה_DC.pdf": "../../materials/electricity/presentations/ch01.pdf",
    "מעגלים_מעורבים.pdf": "../../materials/electricity/presentations/ch02.pdf",
    "משפטי_הרשת.pdf": "../../materials/electricity/presentations/ch03.pdf",
    "אלקטרוסטטיקה_וקיבול.pdf": "../../materials/electricity/presentations/ch04.pdf",
    "מספרים_מרוכבים.pdf": "../../materials/electricity/presentations/ch06.pdf",
    "מעגלי_AC.pdf": "../../materials/electricity/presentations/ch07.pdf",
    "הספקים_בAC.pdf": "../../materials/electricity/presentations/ch08.pdf",
    "מעגלי_תהודה.pdf": "../../materials/electricity/presentations/ch09.pdf",
}

log = []

def clean_list(lst, ctx, is_items=False):
    out = []
    for it in lst:
        if not isinstance(it, dict):
            out.append(it)
            continue
        url = it.get("url", "") or ""
        if "elecstudy.org" in url:
            base = url.rsplit("/", 1)[-1]
            if url.lower().endswith(".mp4"):
                log.append(f"DROP video {ctx}: {it.get('label')} ({base})")
                continue
            if base in MOVE_PDF:
                it["url"] = MOVE_PDF[base]
                log.append(f"REPOINT {ctx}: {it.get('label')} -> {it['url']}")
            else:
                log.append(f"DROP unknown {ctx}: {it.get('label')} ({base})")
                continue
        if url.lower().endswith(".mp4") or url.lower().endswith(".mp4)".replace(")", "")):
            log.append(f"DROP other mp4 {ctx}: {it.get('label')}")
            continue
        out.append(it)
    return out

def clean_dict(d, ctx, drop_empty_keys=()):
    if not isinstance(d, dict):
        return d
    for k, v in list(d.items()):
        if k == "links" and isinstance(v, list):
            d[k] = clean_list(v, ctx)
        elif k == "items" and isinstance(v, list):
            d[k] = clean_list(v, ctx, True)
        elif isinstance(v, dict):
            clean_dict(v, f"{ctx}.{k}")
        elif isinstance(v, list):
            for i, x in enumerate(v):
                if isinstance(x, dict):
                    clean_dict(x, f"{ctx}.{k}[{i}]")
    for ek in drop_empty_keys:
        if ek in d and isinstance(d[ek], list) and len(d[ek]) == 0:
            del d[ek]
    return d

# ---- lessons.json files ----
for c in ["electricity", "digital", "analog", "mitug", "linear-circuits"]:
    fp = os.path.join(R, "courses", c, "lessons.json")
    raw = open(fp, encoding="utf-8").read()
    if "elecstudy.org" not in raw and ".mp4" not in raw:
        continue
    data = json.loads(raw)
    for it in data.get("items", []):
        clean_dict(it, f"{c}/lessons:{it.get('id')}")
        # chapters/solutions must keep links key; only videos drop empty links
        if str(it.get("id", "")).startswith("vid") and "links" in it and not it["links"]:
            del it["links"]
    out = json.dumps(data, ensure_ascii=False, indent=2)
    open(fp, "w", encoding="utf-8", newline="\n").write(out + "\n")
    log.append(f"WROTE {fp}")

# ---- course.json files ----
for c in ["electricity", "digital", "analog", "mitug", "linear-circuits"]:
    fp = os.path.join(R, "courses", c, "course.json")
    raw = open(fp, encoding="utf-8").read()
    if "elecstudy.org" not in raw and ".mp4" not in raw:
        continue
    data = json.loads(raw)
    for ch in data.get("chapters", []):
        clean_dict(ch, f"{c}/course:ch{ch.get('number')}")
        # drop now-empty video wrapper sections if any
        if "videos" in ch and isinstance(ch["videos"], list) and not ch["videos"]:
            del ch["videos"]
        if "items" in ch and all(it.get("kind") != "video" for it in ch.get("items", [])) and "videoItems" in ch:
            del ch["videoItems"]
    for lab in data.get("labs", []) or []:
        clean_dict(lab, f"{c}/course:lab")
    for ex in [data.get("exams")] + (data.get("extraExams") or []):
        if isinstance(ex, dict):
            clean_dict(ex, f"{c}/course:exams")
    out = json.dumps(data, ensure_ascii=False, indent=2)
    open(fp, "w", encoding="utf-8", newline="\n").write(out + "\n")
    log.append(f"WROTE {fp}")

for l in log:
    print(l)
print("LINES", len(log))
