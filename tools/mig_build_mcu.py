# -*- coding: utf-8 -*-
"""Build course.json + index.html for the 4 MCU courses (C8051F380, Arduino, ESP32 Arduino IDE, ESP32 MicroPython)."""
import os, re
from mig_common import course_page, write, write_json

R = r"D:\Development\elecstudy"
MCU = os.path.join(R, "materials", "mcu")

KINDS = {
    ".pdf": "pdf", ".docx": "doc", ".doc": "doc", ".xlsx": "doc", ".xls": "doc", ".pptx": "doc",
    ".rar": "archive", ".zip": "archive",
    ".c": "code", ".h": "code", ".ino": "code", ".py": "code", ".txt": "code",
    ".uvproj": "code", ".uvopt": "code", ".hex": "code",
    ".md": "link",
}


def kind_of(name):
    return KINDS.get(os.path.splitext(name)[1].lower(), "doc")


def url(src, rel):
    return "../../materials/mcu/" + src + "/" + rel.replace(os.sep, "/")


def build_page(slug, course, title, desc, hero, alt, h1, v=1):
    course["slug"] = slug
    d = os.path.join(R, "courses", slug)
    write_json(os.path.join(d, "course.json"), course)
    write(os.path.join(d, "index.html"), course_page(
        slug=slug, title=title, meta_desc=desc, hero_img=hero, hero_alt=alt, hero_h1=h1,
        version=v, lessons=False))


def ch_num(folder):
    return int(folder[2:4])


def norm_title(folder):
    """Ch01_Basics_C8051F380 -> 'Basics C8051F380'"""
    s = re.sub(r"^Ch\d+_", "", folder)
    s = s.replace("_", " ").strip()
    s = s.replace("PCA PWM", "PCA/PWM").replace("EEPROM NVS", "EEPROM/NVS").replace("Dual Core", "Dual-Core")
    return s


def is_noise(name):
    low = name.lower()
    if low == "readme.md":
        return True
    if "validation" in low or "readme_" in low or "tasks_" in low:
        return True
    if name in ("functions.c", "functions.h", "board.c", "board.h", "debounce.h", "mcu_regs.h",
                "timebase.c", "route0.c", "route1.c", "LCD_Func4bit.c", "LCD_Func4bit.h",
                "i2c_soft.c", "i2c_soft.h", "i2c_devices.c", "i2c_devices.h"):
        return True
    return False


def list_files(p):
    return sorted(f for f in os.listdir(p) if os.path.isfile(os.path.join(p, f)) and not is_noise(f))


def file_items(src, rel_dir, label_prefix):
    """All files directly in a directory as tile items."""
    p = os.path.join(MCU, src, *rel_dir.split("/"))
    items = []
    for f in list_files(p):
        rel = (rel_dir + "/" + f) if rel_dir else f
        items.append({"kind": kind_of(f), "label": f"{label_prefix} {os.path.splitext(f)[0].replace('_', ' ')}", "url": url(src, rel)})
    return items


def folder_items(src, ch_folder, sub_folder, label_prefix, max_examples=None):
    """Files inside a subfolder: docs/archives first, then examples."""
    p = os.path.join(MCU, src, ch_folder, sub_folder)
    items = []
    if not os.path.isdir(p):
        return items
    files = list_files(p)
    docs = [f for f in files if f.lower().endswith((".pdf", ".docx", ".doc", ".rar", ".zip"))]
    ex = [f for f in files if f not in docs and f.lower().endswith((".c", ".h", ".ino", ".py", ".uvproj", ".uvopt"))]
    for f in docs:
        rel = f"{ch_folder}/{sub_folder}/{f}"
        items.append({"kind": kind_of(f), "label": f"{label_prefix} — {os.path.splitext(f)[0]}", "url": url(src, rel)})
    if max_examples is not None:
        ex = ex[:max_examples]
    for f in ex:
        if f.lower().endswith((".h", ".uvopt", ".uvproj")):
            continue
        rel = f"{ch_folder}/{sub_folder}/{f}"
        items.append({"kind": "code", "label": os.path.splitext(f)[0], "url": url(src, rel)})
    return items


def subfolders(p):
    return sorted(d for d in os.listdir(p) if os.path.isdir(os.path.join(p, d)) and not d.startswith("."))


def chapter_lead_from_readme(p):
    rc = os.path.join(p, "README.md")
    if not os.path.exists(rc):
        return "", []
    txt = open(rc, encoding="utf-8").read()
    lead = ""
    m = re.search(r"##\s*Purpose\s*\n(.+)", txt)
    if m:
        lead = m.group(1).strip()
    else:
        m = re.search(r"##\s*Goal\s*\n((?:-\s*.+\n?)+)", txt)
        if m:
            lead = " • ".join(x.lstrip("- ").strip() for x in m.group(1).strip().splitlines())
    return lead, txt


def readme_sections(txt, names=("Typical Pins", "Libraries", "What To Connect", "Notes", "Quick Advice")):
    subs = []
    for n in names:
        m = re.search(r"##\s*" + re.escape(n) + r"\s*\n((?:-?.*\n?)+?)(?=\n## |\Z)", txt)
        if m:
            body = " ".join(x.strip().lstrip("- ").strip() for x in m.group(1).strip().splitlines() if x.strip())
            if body:
                subs.append(f"{n}: {body[:220]}")
    return subs


# ============================================================ C8051F380
def build_c8051():
    src = "c8051f380-silicon-labs"
    base = os.path.join(MCU, src)
    titles = {
        1: "יסודות C8051F380 (Silicon Labs): Keil uVision ודוגמת פרויקט",
        2: "קלט ופלט ספרתי — לדים, לחצנים, 7 סגמנט ו-LCD",
        3: "פסיקות חיצוניות (External Interrupts)",
        4: "טיימרים ומונים (Timer0, Timer1, Timer2)",
        5: "קלט אנלוגי (ADC) — מדידה ובקרה",
        6: "פלט דמוי-אנלוגי (PCA/PWM) — לדים, RGB, מנוע וסרוו",
        7: "תקשורת טורית (UART) — 8 ו-9 סיביות והתקנים חיצוניים",
        8: "תקשורת I2C / SMBus — ספריית התקנים",
        9: "תקשורת SPI — תצוגות ומצגים מהירים",
        10: "תצוגות מתקדמות — OLED, מטריצת LED, TM1637 ו-TFT SPI",
        11: "פרויקטי גמר ומשולבים ב-C8051F380",
        12: "חיישני OneWire (DS18B20) — מדידת טמפרטורה",
    }
    chapters = []
    # Ch0 — setup from old WP docs
    setup_items = [
        {"kind": "pdf", "label": "התקנת סביבת העבודה — Keil uVision (PDF)", "url": url(src, "wpdl/התקנת-סביבת-העבודה.pdf")},
        {"kind": "pdf", "label": "פתיחת פרויקט חדש וקיים (PDF)", "url": url(src, "wpdl/פתיחת_פרויקט_חדש_וקיים.pdf")},
        {"kind": "link", "label": "סרטון התקנת הסביבה (YouTube)", "url": "https://youtu.be/kr-pUEJcmSY"},
        {"kind": "link", "label": "מדריך פינים — C8051F380 (Markdown)", "url": url(src, "C8051F380_Pin_Guide.md")},
        {"kind": "link", "label": "ספריות והתקנה (Markdown)", "url": url(src, "Libraries_And_Setup.md")},
        {"kind": "code", "label": "functions.c — פונקציות עזר משותפות", "url": url(src, "functions.c")},
        {"kind": "code", "label": "functions.h — כותרת פונקציות עזר", "url": url(src, "functions.h")},
    ]
    chapters.append({
        "number": 0, "icon": 0,
        "title": "התקנת סביבת העבודה Keil uVision ופתיחת פרויקט",
        "badge": "2 מסמכים · סרטון",
        "subtopics": ["התקנת Keil uVision ו-Silicon Labs IDE", "הגדרת פרויקט חדש / קיים", "מדריך פינים וספריות"],
        "items": setup_items,
    })
    for ch in sorted(d for d in os.listdir(base) if d.startswith("Ch") and os.path.isdir(os.path.join(base, d))):
        n = ch_num(ch)
        p = os.path.join(base, ch)
        lead, txt = chapter_lead_from_readme(p)
        items = []
        subs = readme_sections(txt)
        # direct docs/archives in chapter
        for f in list_files(p):
            if f.lower().endswith((".pdf", ".rar", ".zip", ".md")):
                items.append({"kind": kind_of(f), "label": f"Ch{n} — {os.path.splitext(f)[0]}", "url": url(src, f"{ch}/{f}")})
        for sub in subfolders(p):
            sp = os.path.join(p, sub)
            if sub in ("כתוב_תוכנית", "תפענח_קוד"):
                for f in list_files(sp):
                    items.append({"kind": "pdf", "label": f"{sub} — {os.path.splitext(f)[0]}", "url": url(src, f"{ch}/{sub}/{f}")})
                subs.insert(0, f"{sub}: {len(list_files(sp))} קבצי PDF")
                continue
            # only docs + archive + first 2 examples per subfolder for compactness; full code via archive/rar if exists
            sub_items = folder_items(src, ch, sub, f"Ch{n} {sub.replace('_', ' ')}", max_examples=2)
            items.extend(sub_items)
            ex = [f for f in list_files(sp) if f.lower().endswith((".c", ".ino", ".py"))]
            if sub in ("Ch02_9_Interesting_IO",):
                # master.c is interesting
                pass
            subs.append(f"{sub}: {len(ex)} דוגמאות קוד" + (f" + {lead}" if False else ""))
        badge_bits = []
        n_code = sum(1 for f in os.walk(p) for x in f[2] if x.lower().endswith((".c", ".h")))
        n_pdf = sum(1 for f in os.walk(p) for x in f[2] if x.lower().endswith(".pdf"))
        if n_code: badge_bits.append(f"{n_code} קבצי C")
        if n_pdf: badge_bits.append(f"{n_pdf} מסמכים")
        chapters.append({
            "number": n,
            "title": titles.get(n, norm_title(ch)),
            "badge": " · ".join(badge_bits) or None,
            "badge_note": lead,
            "subtopics": subs[:14],
            "items": items,
        })
    # WP-only chapter documents (old site PDFs + RARs)
    wp_items = []
    wp_map = [
        ("Ch01_DigIO.pdf", "פלט ספרתי — הפעלת לדים (Ch01_DigIO)"),
        ("Ch01_DigIOSw.pdf", "קלט ספרתי — הפעלת לחצנים (Ch01_DigIOSw)"),
        ("Ch01_DigIO7Seg.pdf", "הפעלת 7 סגמנט (Ch01_DigIO7Seg)"),
        ("Ch01_DigIOSw7Seg.pdf", "הפעלת 7 סגמנט יחד עם מפסקים (Ch01_DigIOSw7Seg)"),
        ("Ch02_LCD_2x16.pdf", "בונוס: מסך נומרי LCD 2×16 — 4 bit (Ch02_LCD_2x16)"),
        ("Ch02_DC_Motor.pdf", "בונוס: מסך נומרי ומנוע מתח ישר (Ch02_DC_Motor)"),
        ("Ch03_INT01.pdf", "פסיקות חיצוניות (Ch03_INT01)"),
        ("Ch04_Timers.pdf", "טיימרים — Timer0, Timer1, Timer2 (Ch04_Timers)"),
        ("Ch05_ADC.pdf", "קלט אנלוגי — ADC in (Ch05_ADC)"),
        ("Ch06_Serial.pdf", "תקשורת טורית 8 סיביות, 9 סיביות (Ch06_Serial)"),
        ("Ch07_PCA.pdf", "פלט דמוי אנלוגי PCM/PWM (Ch07_PCA)"),
        ("Ch08_SPI.pdf", "תקשורת SPI (Ch08_SPI)"),
        ("TFTTouch.pdf", "מסך TFT/Magic Touch — SPI (TFTTouch)"),
    ]
    for fn, lbl in wp_map:
        if os.path.exists(os.path.join(base, "wpdl", fn)):
            wp_items.append({"kind": "pdf", "label": lbl, "url": url(src, "wpdl/" + fn)})
    for fn in sorted(os.listdir(os.path.join(base, "wpdl"))):
        if fn.lower().endswith(".rar"):
            wp_items.append({"kind": "archive", "label": f"דוגמאות מהאתר הישן — {os.path.splitext(fn)[0]} (RAR)", "url": url(src, "wpdl/" + fn)})
    chapters.append({
        "number": 13, "icon": 13,
        "title": "מסמכי האתר הישן — דפי שיעור ותיקיות דוגמאות (PDF + RAR)",
        "badge": f"{len(wp_items)} קבצים",
        "subtopics": [lbl for _, lbl in wp_map],
        "items": wp_items,
    })
    course = {
        "title": "C8051F380 (Silicon Labs)",
        "subtitle": "קורס מיקרובקר C8051F380 בשפת C (Keil uVision) — GPIO, פסיקות, טיימרים, ADC, PWM, UART, I2C, SPI, תצוגות, OneWire ופרויקטי גמר",
        "heroSummary": "קורס מלא למיקרובקר C8051F380 של Silicon Labs: 12 פרקים, מאות דוגמאות קוד ב-C, דפי מטלה, דפי תפענח-קוד, מסמכי התקנה, ספריית 18 התקני I2C ופרויקטי גמר.",
        "groupName": "מיקרובקרים",
        "meta": [
            {"label": "C8051F380 (Silicon Labs)"},
            {"label": "12 פרקים + התקנה"},
            {"label": "≈300 קבצי C · 46 מסמכים"},
            {"label": "Keil uVision", "accent": True},
        ],
        "chaptersTabLabel": "פרקי הקורס",
        "docsTabLabel": "מקורות והתקנה",
        "officialDocsTitle": "מקורות, פינים, התקנה ופלייליסט",
        "officialDocs": [
            {"kind": "pdf", "label": "התקנת סביבת העבודה — Keil uVision (PDF)", "url": url(src, "wpdl/התקנת-סביבת-העבודה.pdf"), "primary": True},
            {"kind": "pdf", "label": "פתיחת פרויקט חדש וקיים (PDF)", "url": url(src, "wpdl/פתיחת_פרויקט_חדש_וקיים.pdf")},
            {"kind": "link", "label": "סרטון התקנת הסביבה (YouTube)", "url": "https://youtu.be/kr-pUEJcmSY"},
            {"kind": "link", "label": "פלייליסט יוטיוב — Silicon Labs C8051F380", "url": "https://www.youtube.com/playlist?list=PLfOLrvQnsct1ggig2II5_RCJMCl_34Jy0"},
            {"kind": "link", "label": "מדריך פינים — C8051F380", "url": url(src, "C8051F380_Pin_Guide.md")},
            {"kind": "link", "label": "ספריות והתקנה — Keil uVision", "url": url(src, "Libraries_And_Setup.md")},
            {"kind": "pdf", "label": "תכנית לימודים 711911 — מיקרובקר (PDF)", "url": url(src, "Ch04_Timers/711911-Nus_bmicro bakar-Tohnit Limudim Hadasha-2024-FH-5.11.23 (1).pdf")},
            {"kind": "link", "label": "קישורים ומשאבים — Arduino, ESP32 ו-Silicon Labs", "url": "../links/", "kind2": "lesson"},
            {"kind": "lesson", "label": "ספר: C8051F380 — מיקרובקר Silicon Labs", "url": "../books/"},
            {"kind": "lesson", "label": "מחולל C8051F380 (מחשבונים וסימולטורים)", "url": "../tools/"},
            {"kind": "lesson", "label": "פרויקטים עם ESP32-CAM (בקרוב)", "url": "../esp32-cam/"},
            {"kind": "lesson", "label": "תכנון פרויקט", "url": "../projects-general/"},
        ],
        "chaptersLeadTitle": "איך עובדים עם הקורס",
        "chaptersLead": "החומרים מתאימים לתלמידי מגמת אלקטרוניקה, מורים ולמתחילים. כל פרק כולל תת-תיקיות לפי רמות (Simple / Average / Advanced), קובצי פרויקט Keil uVision (start.uvproj) ודוגמאות קוד ב-C. עמוד זה כולל גם את דפי השיעור של האתר הישן (PDF) ותיקיות הדוגמאות (RAR).",
        "chapters": chapters,
    }
    build_page("c8051f380", course, "C8051F380 (Silicon Labs) — קורס מיקרובקר",
               "קורס מיקרובקר C8051F380 של Silicon Labs בשפת C: Keil uVision, GPIO, פסיקות, טיימרים, ADC, PWM, UART, I2C, SPI, תצוגות, OneWire ופרויקטי גמר.",
               "digital-hero.jpg", "C8051F380 (Silicon Labs) — קורס מיקרובקר",
               "קורס מיקרובקר C8051F380 (Silicon Labs) — ElecStudy")


# ============================================================ Arduino
def build_arduino():
    src = "arduino"
    base = os.path.join(MCU, src)
    use_wp = set()
    titles = {
        1: "מבוא — Arduino Uno ו-Serial Monitor",
        2: "קלט ופלט ספרתי — לדים, לחצנים, 7 סגמנט ו-LCD",
        3: "PWM פלט אנלוגי — עמעום, RGB, מנוע DC וסרוו",
        4: "קלט אנלוגי (ADC) — analogRead וסינון",
        5: "פסיקות (Interrupts)",
        6: "תקשורת טורית UART / Serial",
        7: "תקשורת SPI",
        8: "תקשורת I2C",
        9: "חיישני OneWire (DS18B20)",
    }
    chapters = []
    for ch in sorted(d for d in os.listdir(base) if d.startswith("Ch") and os.path.isdir(os.path.join(base, d))):
        n = ch_num(ch)
        p = os.path.join(base, ch)
        lead, txt = chapter_lead_from_readme(p)
        items, subs = [], []
        # direct files (Ch01): docs + code + README as learning guide
        direct_docs = [f for f in list_files(p) if f.lower().endswith((".pdf", ".docx", ".docx", ".doc", ".md"))]
        direct_ex = [f for f in list_files(p) if f.lower().endswith(".ino")]
        for f in direct_docs:
            lbl = "מדריך פרק (Markdown)" if f.lower().endswith(".md") else f"מסמך — {os.path.splitext(f)[0].replace('_', ' ')}"
            items.append({"kind": kind_of(f), "label": lbl, "url": url(src, f"{ch}/{f}")})
        for f in direct_ex:
            items.append({"kind": "code", "label": os.path.splitext(f)[0], "url": url(src, f"{ch}/{f}")})
        for sub in subfolders(p):
            # docs + rar at chapter level (for Ch02..Ch09 mirrors)
            for ext in (".docx", ".pdf", ".rar"):
                cand = sub + ext
                if os.path.exists(os.path.join(p, cand)):
                    lbl_txt = {"docx": "מסמך Word", "pdf": "מסמך PDF", "rar": "ארכיון דוגמאות (RAR)"}[ext[1:]]
                    items.append({"kind": kind_of(cand), "label": f"{lbl_txt} — {sub}", "url": url(src, f"{ch}/{cand}")})
            for f in folder_items(src, ch, sub, sub.replace("_", " "), max_examples=None):
                items.append(f)
            sp = os.path.join(p, sub)
            if os.path.exists(os.path.join(sp, "README.md")):
                items.append({"kind": "link", "label": f"מדריך תת-פרק — {sub} (Markdown)", "url": url(src, f"{ch}/{sub}/README.md")})
            nem = len([f for f in os.listdir(sp) if f.lower().endswith(".ino")])
            subs.append(f"{sub.replace('_', ' ')} ({nem} סקצ'ים)")
        # top-level rar
        for f in sorted(os.listdir(p)):
            if f.lower().endswith(".rar") and os.path.isfile(os.path.join(p, f)):
                if not any(it["url"].endswith(f) for it in items):
                    items.append({"kind": "archive", "label": f"ארכיון דוגמאות — {os.path.splitext(f)[0]} (RAR)", "url": url(src, f"{ch}/{f}")})
        # chapters 5-9: old-site chapter PDFs from wpdl (if present)
        if n >= 5:
            wp_pdf = os.path.join("wpdl", f"Arduino_Ch{n:02d}.pdf")
            if os.path.exists(os.path.join(base, wp_pdf)):
                use_wp.add(n)
                items.insert(0, {"kind": "pdf", "label": f"דף שיעור — Ch{n:02d} (PDF)", "url": url(src, wp_pdf)})
        n_ino = sum(1 for _, _, fs in os.walk(p) for x in fs if x.lower().endswith(".ino"))
        if not subs:
            subs = [f"{n_ino} סקצ'ים בתיקיית הפרק" + (f" — {lead}" if lead else "")]
        chapters.append({
            "number": n,
            "title": titles.get(n, norm_title(ch)),
            "badge": f"{n_ino} סקצ'ים" + (f" · {len(subs)} תת-נושאים" if len(subs) > 1 else ""),
            "subtopics": subs,
            "items": items,
        })
    # Chapters 5-9 in archive have no chapter docs — add old-site chapter PDFs from wpdl? none.
    course = {
        "title": "Arduino",
        "subtitle": "קורס Arduino Uno — סביבת עבודה, GPIO, PWM, ADC, פסיקות, UART, SPI, I2C ו-OneWire — 9 פרקים עם 350 מערכות קוד (.ino)",
        "heroSummary": "קורס Arduino Uno מלא: 9 פרקים, 350 סקצ'ים (.ino), מסמכי Word/PDF לכל תת-פרק וארכיונים להורדה — מהדפסת Hello ועד חיישני DS18B20 על I2C.",
        "groupName": "מיקרובקרים",
        "meta": [
            {"label": "Arduino Uno"},
            {"label": "9 פרקים · 350 סקצ'ים"},
            {"label": "19 ארכיונים · 16 מסמכים"},
            {"label": "Arduino IDE", "accent": True},
        ],
        "chaptersTabLabel": "פרקי הקורס",
        "docsTabLabel": "מקורות והתקנה",
        "officialDocsTitle": "מקורות, פינים, התקנה וארכיונים",
        "officialDocs": [
            {"kind": "archive", "label": "כל הקורס — Arduino.rar (1.7MB)", "url": url(src, "Arduino.rar"), "primary": True},
            {"kind": "doc", "label": "מדריך פינים — Arduino Uno (Markdown)", "url": url(src, "Arduino_Uno_Pin_Guide.md")},
            {"kind": "doc", "label": "ספריות והתקנה — Arduino IDE (Markdown)", "url": url(src, "Libraries_And_Setup.md")},
            {"kind": "link", "label": "פלייליסט יוטיוב — Arduino", "url": "https://www.youtube.com/playlist?list=PLfOLrvQnsct1ggig2II5_RCJMCl_34Jy0"},
            {"kind": "lesson", "label": "קישורים ומשאבים — Arduino, ESP32 ו-Silicon Labs", "url": "../links/"},
            {"kind": "lesson", "label": "ספר: אלקטרוניקה ישומית עם Scratch", "url": "../books/"},
            {"kind": "lesson", "label": "מחשבונים וסימולטורים", "url": "../tools/"},
            {"kind": "lesson", "label": "ESP32 Arduino IDE — קורס המשך", "url": "../esp32-arduino/"},
            {"kind": "lesson", "label": "C8051F380 (Silicon Labs)", "url": "../c8051f380/"},
        ],
        "chaptersLeadTitle": "איך עובדים עם הקורס",
        "chaptersLead": "קורס Arduino Uno: 9 פרקים עם 350 מערכות קוד (.ino) ודפי Word/PDF לכל תת-פרק. פרקים 1–4 כוללים מסמכי תרגול וארכיוני RAR; פרקים 5–9 הם ספריות דוגמאות (פסיקות, UART, SPI, I2C, OneWire).",
        "chapters": chapters,
    }
    build_page("arduino", course, "Arduino — קורס Arduino Uno",
               "קורס Arduino Uno: 9 פרקים, 350 סקצ'ים (.ino), מסמכי Word/PDF וארכיונים — GPIO, PWM, ADC, פסיקות, UART, SPI, I2C ו-OneWire.",
               "projects-hero.jpg", "Arduino — קורס Arduino Uno", "קורס Arduino Uno — ElecStudy")


# ============================================================ ESP32 Arduino IDE
ESP32_ARD_TITLES = {
    1: "מבוא והתקנה — ESP32-WROOM, Serial Monitor ולד מובנה",
    2: "קלט ופלט ספרתי — לדים, לחצנים, 7 סגמנט ו-LCD",
    3: "PWM עם LEDC — עמעום, RGB, מנוע DC וסרוו",
    4: "קלט אנלוגי (ADC) — analogRead, סינון ובקרה",
    5: "פסיקות (Interrupts) — attachInterrupt",
    6: "תקשורת טורית UART — Serial, Serial2 ופרוטוקולים",
    7: "תקשורת SPI — MAX7219, MCP3008, כרטיס SD ו-RC522",
    8: "תקשורת I2C — סורק, LCD, OLED, RTC, BMP280 ו-EEPROM",
    9: "חיישני OneWire — DS18B20 ו-ROM",
    10: "ממיר דיגיטלי-אנלוגי DAC — גלי סיגנל וטונים",
    11: "חיישני מגע (Touch Pins)",
    12: "Wi-Fi — Station, Access Point וסריקה",
    13: "שרת אינטרנט (WebServer) — ממשק בקרה בדפדפן",
    14: "Bluetooth Classic — טרמינל ושליטה מהטלפון",
    15: "BLE (Bluetooth Low Energy) — GATT, خدمات ומאפיינים",
    16: "Preferences / NVS — שמירת הגדרות קבועה",
    17: "ESP-NOW — תקשורת ישירה בין שני ESP32",
    18: "FreeRTOS — משימות, ליבות וסנכרון (Dual Core)",
    19: "מצבי שינה והערה (Sleep & Wakeup)",
    20: "פרויקטי גמר משולבים",
    21: "שעון פנימי RTC — סנכרון NTP ושעונים",
    22: "אודיו דיגיטלי I2S — פלט וקלט שמע",
}
ESP32_ARD_SUBS = {
    2: ["פלט ספרתי — לדים ורצפים", "קלט ספרתי — לחצנים", "פלט לפי פורט (Port)", "קלט ופלט משולב", "7 סגמנט CC/CA", "7 סגמנט עם לחצנים", "LCD 2×16", "LCD 2×16 דרך Serial", "פרויקטי I/O מעניינים"],
    3: ["LEDC Simple", "LEDC Average", "LEDC Advanced", "פרויקטי PWM", "PWM מורחב"],
    4: ["ADC Simple", "ADC Average", "ADC Advanced", "פרויקטי ADC"],
    5: ["פסיקות Simple", "פסיקות Average", "פסיקות Advanced"],
    6: ["UART Simple — סימפלקס", "UART Average — Half Duplex", "UART Advanced — Full Duplex", "התקני UART חיצוניים"],
    7: ["SPI Simple — העברת בית", "SPI Average — MAX7219/MCP3008/SD", "SPI Advanced — מערכות מרובות"],
    8: ["I2C Simple — Wire וסורק", "I2C Average — LCD/OLED/RTC/BMP280", "I2C Advanced — מערכות משולבות"],
    9: ["OneWire Simple — DS18B20", "OneWire Average — ממוצע והתראות", "OneWire Advanced — ROM וריבוי חיישנים"],
    10: ["DAC Simple — פלט ורמפה", "DAC Average — גלים", "DAC Advanced — ADC-to-DAC"],
    11: ["Touch Simple", "Touch Average", "Touch Advanced"],
    12: ["WiFi Simple — Station/AP", "WiFi Average — סריקה וסטטוס", "WiFi Advanced — דשבורד"],
    13: ["WebServer Simple — דף HTTP", "WebServer Average — בקרת LED/PWM", "WebServer Advanced — דשבורד חיישנים"],
    14: ["Bluetooth Simple — טרמינל", "Bluetooth Average — שליטה ב-LED/PWM", "Bluetooth Advanced — קונסולה משולבת"],
    15: ["BLE Simple — GATT basics", "BLE Average — Read/Write/Notify", "BLE Advanced — חיישנים ובקרה"],
    16: ["NVS Simple — שמירה/קריאה", "NVS Average — פרופילים", "NVS Advanced — סיסמאות ובהירות"],
    17: ["ESP-NOW Simple — שליחה/קבלה", "ESP-NOW Average — פיקוד מרחוק", "ESP-NOW Advanced — דו-כיווני"],
    18: ["RTOS Simple — משימות", "RTOS Average — תורים ו-mutex", "RTOS Advanced — ליבות נעוצות"],
    19: ["Sleep Simple — Light sleep", "Sleep Average — Deep sleep + טיימר", "Sleep Advanced — GPIO/Touch wakeup"],
    20: ["פרויקטי גמר Simple", "פרויקטי גמר Average", "פרויקטי גמר Advanced"],
    21: ["RTC Simple — שעון פנימי", "RTC Average — NTP", "RTC Advanced — תזמונים והתראות"],
    22: ["I2S Simple — פלט", "I2S Average — קלט מיקרופון", "I2S Advanced — שילוב BLE/Web"],
}


def build_esp32_arduino():
    src = "esp32-arduino-ide"
    base = os.path.join(MCU, src)
    chapters = []
    for ch in sorted(d for d in os.listdir(base) if d.startswith("Ch") and os.path.isdir(os.path.join(base, d))):
        n = ch_num(ch)
        p = os.path.join(base, ch)
        lead, txt = chapter_lead_from_readme(p)
        items = []
        for f in list_files(p):
            if f.lower().endswith((".pdf", ".docx", ".doc", ".md", ".rar")):
                lbl_t = "מדריך פרק (Markdown)" if f.lower().endswith(".md") else ("ארכיון דוגמאות (RAR)" if f.lower().endswith(".rar") else f"מסמך — {os.path.splitext(f)[0].replace('_', ' ')}")
                items.append({"kind": kind_of(f), "label": lbl_t, "url": url(src, f"{ch}/{f}")})
            elif f.lower().endswith(".ino"):
                items.append({"kind": "code", "label": os.path.splitext(f)[0], "url": url(src, f"{ch}/{f}")})
        for sub in subfolders(p):
            sp = os.path.join(p, sub)
            for f in sorted(os.listdir(sp)):
                if not os.path.isfile(os.path.join(sp, f)):
                    continue
                low = f.lower()
                if low in ("readme.md",):
                    items.append({"kind": "link", "label": f"מדריך — {sub} (Markdown)", "url": url(src, f"{ch}/{sub}/{f}")})
                elif low.endswith((".pdf", ".docx", ".doc", ".rar", ".zip")):
                    lbl_t = "מסמך Word" if low.endswith(".docx") else ("מסמך PDF" if low.endswith(".pdf") else "ארכיון דוגמאות (RAR/ZIP)")
                    items.append({"kind": kind_of(f), "label": f"{lbl_t} — {sub}", "url": url(src, f"{ch}/{sub}/{f}")})
                elif low.endswith(".ino"):
                    items.append({"kind": "code", "label": os.path.splitext(f)[0], "url": url(src, f"{ch}/{sub}/{f}")})
        n_ino = sum(1 for _, _, fs in os.walk(p) for x in fs if x.lower().endswith(".ino"))
        subs = ESP32_ARD_SUBS.get(n) or ([lead] if lead else [f"{n_ino} סקצ'ים"])
        chapters.append({
            "number": n,
            "title": ESP32_ARD_TITLES.get(n, norm_title(ch)),
            "badge": f"{n_ino} סקצ'ים",
            "subtopics": subs,
            "items": items,
        })
    course = {
        "title": "ESP32 Arduino IDE",
        "subtitle": "קורס ESP32-WROOM בסביבת Arduino IDE — 22 פרקים: GPIO, PWM/LEDC, ADC, DAC, Touch, פסיקות, UART, SPI, I2C, OneWire, Wi-Fi, WebServer, Bluetooth Classic, BLE, NVS, ESP-NOW, FreeRTOS ו-Sleep",
        "heroSummary": "הקורס הגדול ביותר ב-ElecStudy: 22 פרקים, 737 סקצ'ים (.ino) ו-32 מסמכי Word/PDF לכל תת-פרק — מ-GPIO ו-LEDC ועד Wi-Fi, WebServer, BLE, ESP-NOW ו-FreeRTOS Dual Core.",
        "groupName": "מיקרובקרים",
        "meta": [
            {"label": "ESP32-WROOM"},
            {"label": "22 פרקים · 737 סקצ'ים"},
            {"label": "33 ארכיונים · 32 מסמכים"},
            {"label": "Arduino IDE", "accent": True},
        ],
        "chaptersTabLabel": "פרקי הקורס",
        "docsTabLabel": "מקורות והתקנה",
        "officialDocsTitle": "מקורות, פינים, התקנה ומפת קורס",
        "officialDocs": [
            {"kind": "doc", "label": "מפת הקורס — ESP32 Arduino IDE (TXT)", "url": url(src, "Course_Map.txt")},
            {"kind": "doc", "label": "מדריך פינים — ESP32-WROOM (Markdown)", "url": url(src, "ESP32_WROOM_Pin_Guide.md"), "primary": True},
            {"kind": "doc", "label": "ספריות והתקנה — ESP32 Arduino (Markdown)", "url": url(src, "Libraries_And_Setup.md")},
            {"kind": "link", "label": "פלייליסט יוטיוב — ESP32", "url": "https://www.youtube.com/playlist?list=PLfOLrvQnsct1ggig2II5_RCJMCl_34Jy0"},
            {"kind": "lesson", "label": "ספר: ESP32 עם Arduino IDE — בסיס", "url": "../books/"},
            {"kind": "lesson", "label": "ספר: ESP32 עם Arduino IDE — IoT", "url": "../books/"},
            {"kind": "lesson", "label": "פרויקטים עם ESP32-CAM", "url": "../esp32-cam/"},
            {"kind": "lesson", "label": "קישורים ומשאבים — ESP32", "url": "../links/"},
            {"kind": "lesson", "label": "ESP32 MicroPython — גרסה חלופית", "url": "../esp32-micropython/"},
            {"kind": "lesson", "label": "Arduino Uno — קורס בסיס", "url": "../arduino/"},
        ],
        "chaptersLeadTitle": "איך עובדים עם הקורס",
        "chaptersLead": "קורס ESP32-WROOM עם 22 פרקים כשלכל פרק 3–5 תתי-נושאים (Simple / Average / Advanced) — 10 סקצ'ים בכל תת-נושא, מסמך Word/PDF וארכיון RAR. פרקים 10–22 כוללים דוגמאות קוד לנושאים מתקדמים: Wi-Fi, WebServer, Bluetooth Classic, BLE, NVS, ESP-NOW, FreeRTOS, Sleep, RTC ו-I2S.",
        "chapters": chapters,
    }
    build_page("esp32-arduino", course, "ESP32 Arduino IDE — קורס ESP32-WROOM",
               "קורס ESP32-WROOM ב-Arduino IDE: 22 פרקים, 737 סקצ'ים (.ino) — GPIO, LEDC, ADC, DAC, Touch, Wi-Fi, WebServer, Bluetooth Classic, BLE, NVS, ESP-NOW, FreeRTOS.",
               "ai-courses-hero.jpg", "ESP32 Arduino IDE — קורס ESP32-WROOM", "קורס ESP32 Arduino IDE — ElecStudy")


# ============================================================ ESP32 MicroPython
ESP32_UPY_TITLES = {
    1: "מבוא — MicroPython על ESP32: REPL, boot.py ו-main.py",
    2: "קלט ופלט ספרתי — לדים, לחצנים, 7 סגמנט ו-LCD",
    3: "PWM — בהירות, צבעי RGB, זמזם, מנוע DC וסרוו",
    4: "קלט אנלוגי (ADC) — מדידה, סינון והשוואת ספים",
    5: "פסיקות וטיימרים (Pin IRQ & Timers)",
    6: "תקשורת טורית UART — ערוצי פיקוד והתקנים",
    7: "תקשורת SPI — תצוגות, ממירים, אחסון ו-RFID",
    8: "תקשורת I2C — LCD, OLED, RTC, מרחיבים וחיישנים",
    9: "חיישני OneWire (DS18B20) — ריבוי חיישנים ותרמוסטט",
    10: "DAC דיגיטלי-אנלוגי — גלים וניסויי אודיו",
    11: "חיישני מגע (Touch Pins)",
    12: "שעון בזמן אמת RTC וסנכרון NTP",
    13: "אודיו I2S — קלט מיקרופון וניגון WAV",
    14: "Wi-Fi — Station, Access Point וסריקה",
    15: "סוקטים ושרת Web — דפי סטטוס ובקרה",
    16: "BLE — פרסום, IRQ וחיישנים",
    17: "מערכת קבצים — לוגים, CSV והגדרות",
    18: "uasyncio — ריבוי משימות שיתופי",
    19: "ESP-NOW — הודעות ישירות בין ESP32",
    20: "Sleep & Wakeup — חיסכון באנרגיה",
    21: "פרויקטי גמר משולבים",
}
ESP32_UPY_SUBS = {
    2: ["פלט ספרתי — לדים", "קלט ספרתי — לחצנים", "פלט לפי פורט", "קלט ופלט משולב", "7 סגמנט CC/CA", "7 סגמנט עם לחצנים", "LCD 2×16", "LCD 2×16 דרך UART", "פרויקטי I/O מעניינים"],
    3: ["PWM Simple", "PWM Average", "PWM Advanced", "פרויקטי PWM", "PWM מורחב"],
    4: ["ADC Simple", "ADC Average", "ADC Advanced", "פרויקטי ADC"],
    5: ["פסיקות Simple", "פסיקות Average", "פסיקות Advanced"],
    6: ["UART Simple", "UART Average", "UART Advanced", "התקני UART"],
    7: ["SPI Simple", "SPI Average", "SPI Advanced"],
    8: ["I2C Simple", "I2C Average", "I2C Advanced"],
    9: ["OneWire Simple", "OneWire Average", "OneWire Advanced"],
    10: ["DAC Simple", "DAC Average", "DAC Advanced"],
    11: ["Touch Simple", "Touch Average", "Touch Advanced"],
    12: ["RTC Simple", "RTC Average", "RTC/NTP Advanced"],
    13: ["I2S Simple", "I2S Average", "I2S Advanced"],
    14: ["WiFi Simple", "WiFi Average", "WiFi Advanced"],
    15: ["Sockets Simple", "WebServer Average", "WebServer Advanced"],
    16: ["BLE Simple", "BLE Average", "BLE Advanced"],
    17: ["FileSystem Simple", "FileSystem Average", "FileSystem Advanced"],
    18: ["uasyncio Simple", "uasyncio Average", "uasyncio Advanced"],
    19: ["ESP-NOW Simple", "ESP-NOW Average", "ESP-NOW Advanced"],
    20: ["Sleep Simple", "Sleep Average", "Sleep Advanced"],
    21: ["פרויקטי גמר Simple", "פרויקטי גמר Average", "פרויקטי גמר Advanced"],
}


def build_esp32_upython():
    src = "esp32-upython"
    base = os.path.join(MCU, src)
    chapters = []
    for ch in sorted(d for d in os.listdir(base) if d.startswith("Ch") and os.path.isdir(os.path.join(base, d))):
        n = ch_num(ch)
        p = os.path.join(base, ch)
        lead, txt = chapter_lead_from_readme(p)
        items = []
        for f in list_files(p):
            if f.lower().endswith((".pdf", ".docx", ".doc", ".md", ".rar")):
                lbl_t = "מדריך פרק (Markdown)" if f.lower().endswith(".md") else f"מסמך — {os.path.splitext(f)[0].replace('_', ' ')}"
                items.append({"kind": kind_of(f), "label": lbl_t, "url": url(src, f"{ch}/{f}")})
            elif f.lower().endswith(".py"):
                items.append({"kind": "code", "label": os.path.splitext(f)[0], "url": url(src, f"{ch}/{f}")})
        for sub in subfolders(p):
            sp = os.path.join(p, sub)
            for f in sorted(os.listdir(sp)):
                if not os.path.isfile(os.path.join(sp, f)):
                    continue
                low = f.lower()
                if low == "readme.md":
                    items.append({"kind": "link", "label": f"מדריך — {sub} (Markdown)", "url": url(src, f"{ch}/{sub}/{f}")})
                elif low.endswith((".pdf", ".docx", ".doc", ".rar", ".zip")):
                    lbl_t = "מסמך Word" if low.endswith(".docx") else ("מסמך PDF" if low.endswith(".pdf") else "ארכיון דוגמאות")
                    items.append({"kind": kind_of(f), "label": f"{lbl_t} — {sub}", "url": url(src, f"{ch}/{sub}/{f}")})
                elif low.endswith(".py"):
                    items.append({"kind": "code", "label": os.path.splitext(f)[0], "url": url(src, f"{ch}/{sub}/{f}")})
        n_py = sum(1 for _, _, fs in os.walk(p) for x in fs if x.lower().endswith(".py"))
        subs = ESP32_UPY_SUBS.get(n) or ([lead] if lead else [f"{n_py} סקריפטים"])
        chapters.append({
            "number": n,
            "title": ESP32_UPY_TITLES.get(n, norm_title(ch)),
            "badge": f"{n_py} סקריפטים (.py)",
            "subtopics": subs,
            "items": items,
        })
    course = {
        "title": "ESP32 MicroPython",
        "subtitle": "קורס ESP32-WROOM ב-MicroPython — 21 פרקים: REPL, GPIO, PWM, ADC, DAC, Touch, פסיקות, UART, SPI, I2C, OneWire, RTC/NTP, I2S, Wi-Fi, WebServer, BLE, מערכת קבצים, uasyncio, ESP-NOW ו-Sleep",
        "heroSummary": "קורס ESP32 ב-MicroPython: 21 פרקים, 714 סקריפטים (.py) ו-31 מסמכי Word/PDF — מ-REPL ו-boot.py ועד WebServer, BLE, uasyncio, ESP-NOW ו-I2S.",
        "groupName": "מיקרובקרים",
        "meta": [
            {"label": "ESP32-WROOM · MicroPython"},
            {"label": "21 פרקים · 714 סקריפטים"},
            {"label": "31 מסמכים · 7 תתי-פרקים מרובי-רמה"},
            {"label": "MicroPython", "accent": True},
        ],
        "chaptersTabLabel": "פרקי הקורס",
        "docsTabLabel": "מקורות והתקנה",
        "officialDocsTitle": "מקורות, פינים, התקנה ומפת קורס",
        "officialDocs": [
            {"kind": "doc", "label": "מפת הקורס — ESP32 MicroPython (TXT)", "url": url(src, "Course_Map.txt")},
            {"kind": "doc", "label": "מדריך פינים — ESP32 MicroPython (Markdown)", "url": url(src, "ESP32_uPython_Pin_Guide.md"), "primary": True},
            {"kind": "doc", "label": "ספריות והתקנה — MicroPython (Markdown)", "url": url(src, "Libraries_And_Setup.md")},
            {"kind": "link", "label": "פלייליסט יוטיוב — ESP32", "url": "https://www.youtube.com/playlist?list=PLfOLrvQnsct1ggig2II5_RCJMCl_34Jy0"},
            {"kind": "lesson", "label": "ספר: Python — מהדורה 3", "url": "../books/"},
            {"kind": "lesson", "label": "ספר: ESP32 עם Arduino IDE — בסיס", "url": "../books/"},
            {"kind": "lesson", "label": "ESP32 Arduino IDE — גרסה חלופית", "url": "../esp32-arduino/"},
            {"kind": "lesson", "label": "פרויקטים עם ESP32-CAM", "url": "../esp32-cam/"},
            {"kind": "lesson", "label": "קישורים ומשאבים — ESP32", "url": "../links/"},
            {"kind": "lesson", "label": "מחשבונים וסימולטורים", "url": "../tools/"},
        ],
        "chaptersLeadTitle": "איך עובדים עם הקורס",
        "chaptersLead": "קורס MicroPython ל-ESP32-WROOM: 21 פרקים. פרקים 1–7 כוללים תת-תיקיות לפי רמות (Simple / Average / Advanced) עם מסמכי Word/PDF ו-10 סקריפטים בכל תת-פרק; פרקים 8–21 כוללים 3 רמות של דוגמאות קוד (.py) לנושאים מתקדמים: Wi-Fi, WebServer, BLE, מערכת קבצים, uasyncio, ESP-NOW ו-Sleep.",
        "chapters": chapters,
    }
    build_page("esp32-micropython", course, "ESP32 MicroPython — קורס ESP32-WROOM",
               "קורס ESP32-WROOM ב-MicroPython: 21 פרקים, 714 סקריפטים (.py) — REPL, GPIO, PWM, ADC, DAC, I2C, SPI, Wi-Fi, WebServer, BLE, uasyncio, ESP-NOW.",
               "electricity-hero.jpg", "ESP32 MicroPython — קורס ESP32-WROOM", "קורס ESP32 MicroPython — ElecStudy")


if __name__ == "__main__":
    build_c8051()
    build_arduino()
    build_esp32_arduino()
    build_esp32_upython()
    print("built c8051f380 + arduino + esp32-arduino + esp32-micropython")
