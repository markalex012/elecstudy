# -*- coding: utf-8 -*-
"""Build course.json + index.html for MultiSim, Projects-General, and the instrument-video links page."""
import os, re
from mig_common import course_page, write, write_json, static_page

R = r"D:\Development\elecstudy"
S = r"C:\Users\marka\.gemini\antigravity\brain\434724b4-e8d6-4afa-b63f-d94aa3ffd382\scratch"
A = r"D:\Development\www.elecstudy.org"

def build_page(slug, course, title, desc, hero, alt, h1, lessons=False, v=1):
    course["slug"] = slug
    d = os.path.join(R, "courses", slug)
    write_json(os.path.join(d, "course.json"), course)
    write(os.path.join(d, "index.html"), course_page(slug=slug, title=title, meta_desc=desc, hero_img=hero, hero_alt=alt, hero_h1=h1, version=v, lessons=lessons))

def kind_of(name):
    low = name.lower()
    if low.endswith(".rar") or low.endswith(".zip"):
        return "archive"
    if low.endswith(".pdf"):
        return "pdf"
    if low.endswith(".docx") or low.endswith(".doc"):
        return "doc"
    if low.endswith(".xlsx") or low.endswith(".xls"):
        return "doc"
    if low.endswith(".ms14") or low.endswith(".lib"):
        return "code"
    return "doc"

def he_label(name, prefix="קובץ"):
    stem = os.path.splitext(name)[0]
    stem = stem.replace("_", " ").strip()
    return f"{prefix} {stem}"

# ---------------- MULTISIM ----------------
ord_lines = open(os.path.join(S, "st", "ord_multisim.txt"), encoding="utf-16").read().splitlines()
groups = []
cur = None
for ln in ord_lines:
    s = ln.strip()
    if s.startswith("P: "):
        cur = {"number": len(groups) + 1, "title": s[3:].strip().replace("תורת חשמך", "תורת חשמל"), "items": []}
        groups.append(cur)
    elif s.startswith("A: ") and " -> " in s:
        if cur is None:
            cur = {"number": len(groups) + 1, "title": "אלקטרוניקה תקבילית", "items": []}
            groups.append(cur)
        left, href = s[3:].split(" -> ", 1)
        lbl = left.strip()
        fn = href.replace("~/Files/", "").split("/")[-1]
        ms_src = fn if os.path.isfile(os.path.join(S, "wpdl", "multisim", fn)) else None
        local = ms_src
        if not local:
            for sub in ("interesting-circuits", "takam", "projects-general"):
                cand = os.path.join(S, "wpdl", sub, fn)
                if os.path.isfile(cand):
                    local = cand
                    break
        if local:
            fixed = (lbl.replace("קובץ ארנזיסטור ביפולארי AC", "קובץ טרנזיסטור ביפולארי AC")
                        .replace("מיישר חצי שלם", "מיישר חצי גל"))
            url = "../../materials/multisim/" + fn if ms_src else "../../materials/interesting-circuits/" + fn
            cur["items"].append({"kind": kind_of(fn), "label": fixed, "url": url})

def extra_group(num, title, src_dir, dst_prefix, filter_fn, label_replace=None):
    items = []
    for name in sorted(os.listdir(src_dir)):
        if filter_fn(name):
            k = kind_of(name)
            lbl = "קובץ " + os.path.splitext(name)[0].replace("_", " ")
            items.append({"kind": k, "label": lbl, "url": f"../../materials/multisim/{dst_prefix}/{name}"})
    if items:
        groups.append({"number": num, "title": title, "badge": f"{len(items)} קבצים", "items": items})

diodes_dir = os.path.join(A, "MultiSim", "Diodes")
extra_group(len(groups) + 1, "דיודות — תוספת (סימולציות ומסמכים)", diodes_dir, "diodes-extra",
            lambda n: "Security copy" not in n)
linear_dir = os.path.join(A, "מעגלים_ליניאריים")
extra_group(len(groups) + 1, "מקורות זרם — תוספת", linear_dir, "linear-extra", lambda n: n.lower().endswith((".ms14", ".docx", ".pdf", ".rar")))

multisim = {
  "title": "תוכנה וסימולציה (MultiSim / Proteus)",
  "subtitle": "סימולציות MultiSim (.ms14) וספריות Proteus — תורת חשמל DC ו-AC, אלקטרוניקה תקבילית, מעגלים ליניאריים, מיקרובקרים ומערכות ספרתיות",
  "heroSummary": "ספריית קבצי סימולציה ל-MultiSim ו-Proteus: 47 קבצים מקוריים לפי נושאים — תקבילית, מעגלים ליניאריים, מיקרובקרים, תורת חשמל DC/AC, מערכות ספרתיות ומעגלים מעניינים — עם תוספות דיודות ומקורות זרם.",
  "groupName": "נושאים מתקדמים",
  "meta": [
    {"label": "MultiSim / Proteus"},
    {"label": "47 קבצים + תוספות"},
    {"label": ".ms14 / .rar / .LIB", "accent": True}
  ],
  "chaptersTabLabel": "קבצי סימולציה",
  "chaptersLeadTitle": "איך משתמשים?",
  "chaptersLead": "מורידים את קובץ השדה (.ms14) או הארכיון (.rar) ופותחים ב-NI Multisim (גרסה 14 ומעלה). לחלק מהמעגלים מצורפים דף תיאוריה (PDF/DOCX). כתבנו גם מדריך חומרה וחיבור ב-Proteus בקובץ ההגדרות של פרויקטים.",
  "chapters": groups
}
# Fix accidental non-Hebrew char in heroSummary if any
multisim["heroSummary"] = multisim["heroSummary"].replace("דיודות", "דיודות")
build_page("multisim", multisim, "תוכנה וסימולציה (MultiSim / Proteus)",
           "תוכנה וסימולציה — קבצי MultiSim (.ms14/.rar) וספריות Proteus לפי נושאים — ElecStudy.",
           "analog-hero.jpg", "תוכנה וסימולציה MultiSim / Proteus — ElecStudy",
           "סימולציות MultiSim וספריות Proteus", v=1)

# ---------------- PROJECTS GENERAL ----------------
proj_videos = [
    ("Jge9XonVUbg", "וידאו תיאוריה — עבודה עם דפי נתונים"),
    ("a0_WISSB3es", "וידאו תיאוריה — איך לא צריך לכתוב ספר פרויקט"),
    ("xAu_w6_rss8", "וידאו תיאוריה — בניית שרטוט חשמלי, פרק א"),
    ("yMVNKPwWR1s", "וידאו תיאוריה — בניית שרטוט חשמלי, פרק ב"),
    ("lMydxwR6SzM", "וידאו תיאוריה — שרטוט חשמלי אקווריום"),
    ("fvg6ViQrEwc", "וידאו תיאוריה — SPI ו-I2C"),
    ("mjc1WBaNGOU", "וידאו תיאוריה — תרשימי זרימה"),
    ("IYBXJPNVWg4", "וידאו תיאוריה — תרשימי מלבנים"),
    ("3WhniI7ceds", "וידאו תרגול — תכנות רובוט"),
    ("qX1KHuORJrA", "וידאו תרגול — תכנות אקווריום"),
    ("9_BGaXdGm2A", "וידאו תרגול — תיבת קוד ב-Keil"),
    ("e2yHh8uzuPw", "וידאו תרגול — בניית דגם פרויקט"),
    ("ZVOYLgsLAW8", "וידאו תרגול — בניית דגם פרויקט, חממה"),
    ("xbA6B-fF8bM", "וידאו תיאוריה — רובוט ארכיטק"),
    ("rm92b3-ZCpQ", "וידאו תיאוריה — רובוט שואב אבק"),
    ("ZPTLvDapY-o", "וידאו תיאוריה — רובוט צייר"),
    ("8gEDFxmjYos", "וידאו תיאוריה — אוטומציה"),
]
proj_mats = [
    {"kind": "archive", "label": "ארכיון — Proteus.rar (ספריות Proteus)", "url": "../../materials/projects-general/Proteus.rar"},
    {"kind": "archive", "label": "ארכיון — 78 ספריות Proteus (.LIB) ב-ZIP", "url": "../../materials/projects-general/proteus-libs.zip"},
    {"kind": "doc", "label": "MindMap.xlsx — מפת חשיבה לתכנון פרויקט", "url": "../../materials/projects-general/MindMap.xlsx"},
    {"kind": "doc", "label": "מה מקבלים בקנייה — רשימת רכיבים (Word)", "url": "../../materials/projects-general/מה_מקבלים_בקניה.docx"},
]

pg = {
  "title": "תכנון פרויקט",
  "subtitle": "מתודולוגיה תכנון פרויקט אלקטרוני, חומרה, תרשימי זרימה, ארכיטקטורה ודגם — סרטוני עזר, דפי נתונים וספריות Proteus",
  "heroSummary": "תכנון פרויקט: סרטוני עזר לתכנון פרויקטי גמר, בניית שרטוט חשמלי, SPI/I2C, תרשימי זרימה וארכיטקטורה, ספריות Proteus ומפת חשיבה.",
  "groupName": "פרויקטים",
  "meta": [
    {"label": "תכנון פרויקט"},
    {"label": "17 סרטוני וידאו"},
    {"label": "Proteus + MultiSim", "accent": True}
  ],
  "officialDocsTitle": "חומרים וספריות",
  "docsTabLabel": "חומרים וספריות",
  "officialDocs": proj_mats + [
    {"label": "פלייליסט יוטיוב — פרויקטים של מרק טסליצקי", "url": "https://www.youtube.com/playlist?list=PLfOLrvQnsct1Th6fPx2s_sbluvTxhecI9", "kind": "link"},
    {"label": "ספרים אלקטרוניים — כל הספרים", "url": "../books/", "kind": "lesson"},
    {"label": "תקשורת מחשבים (תק״מ)", "url": "../takam/", "kind": "lesson"},
    {"label": "סימולציות MultiSim", "url": "../multisim/", "kind": "lesson"},
    {"label": "אוטומציה", "url": "../automation/", "kind": "lesson"},
    {"label": "רובוטים", "url": "../robotics/", "kind": "lesson"},
    {"label": "קישורים ומשאבים — Arduino, ESP32 ו-Silicon Labs", "url": "../links/", "kind": "lesson"},
    {"label": "מחשבונים וסימולטורים", "url": "../tools/", "kind": "link"}
  ],
  "chaptersTabLabel": "שעורי עזר",
  "chaptersLeadTitle": "כך בונים פרויקט",
  "chaptersLead": "סדרת סרטונים המלווה את תכנון פרויקט הגמר: מעבודה עם דפי נתונים, בניית שרטוט חשמלי ותרשימי זרימה, ועד תכנות סביבת Keil ובניית דגם. את כל הקישורים והכלים אפשר למצוא ב-Proteus ו-MultiSim.",
  "chapters": [
    {"number": 1, "title": "עבודה על ספר פרויקט", "badge": "8 סרטונים",
     "items": [{"kind": "video", "label": lbl, "url": f"https://youtu.be/{vid}"} for vid, lbl in proj_videos[:8]]},
    {"number": 2, "title": "תכנות C8051F380 (Silicon Labs)", "badge": "3 סרטונים",
     "items": [{"kind": "video", "label": lbl, "url": f"https://youtu.be/{vid}"} for vid, lbl in proj_videos[8:11]]},
    {"number": 3, "title": "בניית דגם פרויקט", "badge": "2 סרטונים",
     "items": [{"kind": "video", "label": lbl, "url": f"https://youtu.be/{vid}"} for vid, lbl in proj_videos[11:13]]},
    {"number": 4, "title": "רובוטים", "badge": "4 סרטונים/מצגות",
     "items": [{"kind": "video", "label": lbl, "url": f"https://youtu.be/{vid}"} for vid, lbl in proj_videos[13:16]] + [
       {"kind": "link", "label": "מצגת תרגול — רובוט שומר (Raybrook)", "url": "https://raybrook-radar-system.netlify.app/"}
     ]},
    {"number": 5, "title": "כלים ומידע",
     "badge": "כלים",
     "items": [
       {"kind": "code", "label": "ספרייה — Proteus.lib (Proteus)", "url": "../../materials/projects-general/Proteus.rar"},
       {"kind": "code", "label": "ספריות Proteus (ZIP .LIB)", "url": "../../materials/projects-general/proteus-libs.zip"},
       {"kind": "doc", "label": "MindMap.xlsx — מפת חשיבה", "url": "../../materials/projects-general/MindMap.xlsx"},
       {"kind": "doc", "label": "מה מקבלים בקנייה (Word)", "url": "../../materials/projects-general/מה_מקבלים_בקניה.docx"}
     ]}
  ]
}
pg["subtitle"] = "מתודולוגיה לתכנון פרויקט אלקטרוני, חומרה, תרשימי זרימה, ארכיטקטורה ודגם — סרטוני עזר, דפי נתונים וספריות Proteus"
pg["heroSummary"] = "תכנון פרויקט: סרטוני עזר לתכנון פרויקטי גמר, בניית שרטוט חשמלי, SPI/I2C, תרשימי זרימה וארכיטקטורה, ספריות Proteus ומפת חשיבה."
pg["chaptersLead"] = "סדרת סרטונים המלווה את תכנון פרויקט הגמר: מעבודה עם דפי נתונים, בניית שרטוט חשמלי ותרשימי זרימה, ועד תכנות סביבת Keil ובניית דגם. את כל הקישורים והכלים אפשר למצוא ב-Proteus ו-MultiSim."
pg["chaptersLead"] = pg["chaptersLead"].replace("Pada", "בסביבת")
pg["chapters"][4]["title"] = "כלים ומידע"
build_page("projects-general", pg, "תכנון פרויקט",
           "תכנון פרויקט אלקטרוני — סרטוני עזר, Proteus, MultiSim ותרשימי זרימה — ElecStudy.",
           "projects-hero.jpg", "תכנון פרויקט — ElecStudy",
           "תכנון פרויקט אלקטרוני — מזרע הרעיון ועד הדגם", v=1)

# ---------------- INSTRUMENTS (links page) ----------------
inst_videos = [
    ("izzl9pspEt0", "MasterClass — רכישת ציוד"),
    ("as3poK7L4z0", "MasterClass — הלחמת חוטים"),
    ("j-PM0KxXKUY", "MasterClass — הרכבת צמות חלק א"),
    ("zHGfoeCMG4s", "MasterClass — הרכבת צמות חלק ב"),
    ("TvbnkQCE7hU", "MasterClass — פיתוח מעגל להלחמה"),
]
inst_cards = "".join(
    f'<article class="link-card">\n  <h3>{lbl}</h3>\n  <div class="link-actions"><a class="subpage-btn video" href="https://youtu.be/{vid}" target="_blank" rel="noopener">צפייה ביוטיוב ↗</a></div>\n</article>\n'
    for vid, lbl in inst_videos)
inst_body = f"""  <header class="course-head">
    <div class="course-head-main">
      <h1>מכשור וציוד (Instruments)</h1>
      <p class="course-sub">סרטוני MasterClass על ציוד מעבדה, הלחמה, הרכבת צמות ופיתוח מעגלים להלחמה.</p>
    </div>
    <div class="course-meta">
      <span class="meta-pill accent">MasterClass</span>
      <span class="meta-pill">{len(inst_videos)} סרטוני וידאו</span>
      <span class="meta-pill">ערוץ YouTube</span>
    </div>
  </header>
  <section class="section-card">
    <div class="section-card-head"><h3>סרטוני ציוד ומכשור</h3></div>
    <div class="section-card-body">
      <div class="link-groups">
        <div class="link-group">
          <h2 class="link-group-head">MasterClass — ציוד ומכשור <span class="link-group-count">{len(inst_videos)}</span></h2>
          <div class="link-grid">
{inst_cards}          </div>
        </div>
      </div>
      <p class="section-lead" style="margin-top:14px">רשימות הרכיבים המפורטות זמינות גם בעמוד <a href="../../projects/equipment/index.html">ציוד ומכשור</a>.</p>
    </div>
  </section>"""
inst_body = inst_body.replace("también", "גם").replace("também", "גם")
inst_html = static_page(
    title="מכשור וציוד (Instruments)",
    meta_desc="מכשור וציוד — סרטוני MasterClass על ציוד מעבדה, הלחמה, הרכבת צמות ופיתוח מעגלים — ElecStudy.",
    hero_img="equipment-hero.jpg",
    hero_alt="מכשור וציוד — ElecStudy",
    hero_h1="מכשור וציוד — סרטוני MasterClass לציוד מעבדה והלחמה",
    root_id="instruments-root",
    skip_label="לתוכן העמוד",
    crumbs=[("פרויקטים", None), ("ציוד ומכשור", "../../projects/equipment/index.html"), ("מכשור וציוד", None)],
    head_html="",
    body_html=inst_body,
)
write(os.path.join(R, "courses", "instruments", "index.html"), inst_html)

print("built: multisim (%d groups), projects-general, instruments" % len(groups))
