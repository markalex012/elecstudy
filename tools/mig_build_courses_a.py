# -*- coding: utf-8 -*-
"""Build course.json + index.html for migrated course.js pages."""
import json, os
from mig_common import course_page, write, write_json

R = r"D:\Development\elecstudy"

def build_page(slug, course, title, desc, hero, alt, h1, lessons=False, v=1):
    course["slug"] = slug
    d = os.path.join(R, "courses", slug)
    write_json(os.path.join(d, "course.json"), course)
    html = course_page(slug=slug, title=title, meta_desc=desc, hero_img=hero, hero_alt=alt,
                       hero_h1=h1, version=v, lessons=lessons)
    write(os.path.join(d, "index.html"), html)

YT_TAKAM = "https://www.youtube.com/playlist?list=PLfOLrvQnsct0dEGU56QtcDeNhKl-VH5Hd"
YT_C = "https://www.youtube.com/playlist?list=PLfOLrvQnsct1ferR-mnLwaVYHDRpZrD3C"
YT_PROJ = "https://www.youtube.com/playlist?list=PLfOLrvQnsct1Th6fPx2s_sbluvTxhecI9"

# ---------------- TAKAM ----------------
takam = {
  "title": "תקשורת מחשבים (תק״מ)",
  "subtitle": "תקשורת מחשבים — מודל OSI/TCP-IP, שכבות פיזית, קישור נתונים, רשת, תובלה, תרגולי IP, דייקסטרה ו-RS232",
  "heroSummary": "קורס תקשורת מחשבים: מצגות תיאוריה ותרגול לפי שכבות המודל, תרגולי כתובות IP ואלגוריתם דייקסטרה, קורס MIT חיצוני ופלייליסט יוטיוב.",
  "groupName": "נושאים מתקדמים",
  "meta": [
    {"label": "תקשורת מחשבים"},
    {"label": "13 מצגות"},
    {"label": "תיאוריה + תרגול"},
    {"label": "מודל OSI/TCP-IP", "accent": True}
  ],
  "chaptersTabLabel": "חומרי לימוד",
  "docsTabLabel": "מקורות ופלייליסטים",
  "officialDocs": [
    {"label": "פלייליסט יוטיוב — ComputerNetworks", "url": YT_TAKAM, "kind": "link"},
    {"label": "קורס תקשורת מחשבים — MIT OpenCourseWare (Introduction)", "url": "../../materials/takam/presentations/lec01Introduction.pdf", "kind": "pdf", "primary": True}
  ],
  "chaptersLeadTitle": "סקירה",
  "chaptersLead": "מצגות תיאוריה ותרגול של קורס תקשורת מחשבים: מודל שכבות OSI/TCP-IP, שכבה פיזית וכבלים, שכבת קישור נתונים, שכבת רשת עם תרגולי IP ודייקסטרה, שכבת תובלה ו-RS232.",
  "chapters": [
    {"number": 1, "title": "מצגות תיאוריה — שכבות המודל",
     "badge": "8 מצגות",
     "items": [
       {"kind": "pdf", "label": "מצגת תיאוריה — מבוא", "url": "../../materials/takam/presentations/01_Introduction.pdf"},
       {"kind": "pdf", "label": "מצגת תיאוריה — מודל שכבות OSI / TCP-IP", "url": "../../materials/takam/presentations/02_OSI_TCP_IP.pdf"},
       {"kind": "pdf", "label": "מצגת תיאוריה — שכבת תצוגה (Application Layer)", "url": "../../materials/takam/presentations/03_ApplicationLayer.pdf"},
       {"kind": "pdf", "label": "מצגת תיאוריה — שכבה פיזית", "url": "../../materials/takam/presentations/04_Physical_Layer.pdf"},
       {"kind": "pdf", "label": "מצגת תיאוריה — שכבה פיזית: כבלים", "url": "../../materials/takam/presentations/05_Physical_Layer_Cables.pdf"},
       {"kind": "pdf", "label": "מצגת תיאוריה — שכבת קישור נתונים (Data Link)", "url": "../../materials/takam/presentations/06_DataLink.pdf"},
       {"kind": "pdf", "label": "מצגת תיאוריה — שכבת רשת (Network Layer)", "url": "../../materials/takam/presentations/07_Network_Layer.pdf"},
       {"kind": "pdf", "label": "מצגת תיאוריה — שכבת תובלה (Transport Layer)", "url": "../../materials/takam/presentations/08_Transport_Layer.pdf"},
       {"kind": "pdf", "label": "מצגת תיאוריה — RS232", "url": "../../materials/takam/presentations/09_RS232.pdf"}
     ]},
    {"number": 2, "title": "מצגות תרגול — IP ודייקסטרה",
     "badge": "4 מצגות",
     "items": [
       {"kind": "practice", "label": "מצגת תרגול — שכבת רשת: תרגול 1 (כתובות IP)", "url": "../../materials/takam/presentations/תרגול_IP.pdf"},
       {"kind": "practice", "label": "מצגת תרגול — שכבת רשת: תרגול 2", "url": "../../materials/takam/presentations/תרגולIP2.pdf"},
       {"kind": "practice", "label": "מצגת תרגול — אלגוריתם דייקסטרה", "url": "../../materials/takam/presentations/דייקסטרה.pdf"}
     ]},
    {"number": 3, "title": "מקורות חיצוניים",
     "badge": "MIT + YouTube",
     "items": [
       {"kind": "pdf", "label": "קורס תקשורת מחשבים — MIT (מצגת Introduction)", "url": "../../materials/takam/presentations/lec01Introduction.pdf"},
       {"kind": "video", "label": "פלייליסט יוטיוב — ComputerNetworks", "url": YT_TAKAM}
     ]}
  ]
}
build_page("takam", takam, "תקשורת מחשבים (תק״מ)",
           "תקשורת מחשבים — מצגות תיאוריה ותרגול: מודל OSI/TCP-IP, שכבות, IP ודייקסטרה — ElecStudy.",
           "ai-courses-hero.jpg", "תקשורת מחשבים — ElecStudy",
           "קורס תקשורת מחשבים — מודל שכבות OSI/TCP-IP", v=1)

# ---------------- SCRATCH ----------------
scratch = {
  "title": "Scratch",
  "subtitle": "פרויקטים ב-Scratch — MasterClass מודפסים, משחקים, אנימציה, חיישנים וארדואינו עם Scratch",
  "heroSummary": "קורס Scratch: 10 פרויקטי MasterClass (משחקים, מחשבון, אנימציה, מונה) ו-5 סרטוני וידאו (תחליף Scratch, Tinkercad Scratch, רמזור ומכונית ארדואינו).",
  "groupName": "הנדסת תוכנה",
  "meta": [
    {"label": "Scratch"},
    {"label": "10 פרויקטי MasterClass"},
    {"label": "5 סרטוני וידאו"},
    {"label": "Scratch + Tinkercad", "accent": True}
  ],
  "chaptersTabLabel": "פרויקטים וסרטונים",
  "chaptersLeadTitle": "סקירה",
  "chaptersLead": "מדריכי MasterClass להדפסה ביןית פרויקטים ב-Scratch, וסרטוני תיאוריה ותרגול (Scratch, Tinkercad וארדואינו).",
  "chapters": [
    {"number": 1, "title": "פרויקטי MasterClass להדפסה", "badge": "10 מדריכים",
     "items": [
       {"kind": "practice", "label": "MasterClass — משחק צל", "url": "../../materials/scratch/docs/צל.pdf"},
       {"kind": "practice", "label": "MasterClass — מחשבון", "url": "../../materials/scratch/docs/Calculator.pdf"},
       {"kind": "practice", "label": "MasterClass — משחק כדורים", "url": "../../materials/scratch/docs/circles.pdf"},
       {"kind": "practice", "label": "MasterClass — משחק פינג-פונג", "url": "../../materials/scratch/docs/Ping-Pong.pdf"},
       {"kind": "practice", "label": "MasterClass — אנימציה", "url": "../../materials/scratch/docs/אנימציה.pdf"},
       {"kind": "practice", "label": "MasterClass — משחק מבוך", "url": "../../materials/scratch/docs/מבוך.pdf"},
       {"kind": "practice", "label": "MasterClass — משחק מוקשים", "url": "../../materials/scratch/docs/מוקשים.pdf"},
       {"kind": "practice", "label": "MasterClass — בניית סרטון", "url": "../../materials/scratch/docs/סרטון_מס-1.pdf"},
       {"kind": "practice", "label": "MasterClass — משחק נחש (Snake)", "url": "../../materials/scratch/docs/Snake.pdf"},
       {"kind": "practice", "label": "MasterClass — מונה (Timer)", "url": "../../materials/scratch/docs/timer.pdf"}
     ]},
    {"number": 2, "title": "סרטוני וידאו", "badge": "5 סרטונים",
     "items": [
       {"kind": "video", "label": "וידאו תיאוריה — תחליף Scratch", "url": "https://youtu.be/ijBIeTl5yOw"},
       {"kind": "video", "label": "וידאו תיאוריה — מבוא לתוכנת Tinkercad Scratch", "url": "https://youtu.be/m0vL047bMEQ"},
       {"kind": "video", "label": "וידאו תרגול — רמזור ארדואינו Scratch", "url": "https://youtu.be/Y47Fzu3ficA"},
       {"kind": "video", "label": "וידאו תרגול — משחק מבוך", "url": "https://youtu.be/hTxW6tHmAJE"},
       {"kind": "video", "label": "וידאו תרגול — מכונית ארדואינו Scratch", "url": "https://youtu.be/1SQd6hluSZA"}
     ]}
  ]
}
scratch["chaptersLead"] = "מדריכי MasterClass להדפסה לפרויקטים ב-Scratch, וסרטוני תיאוריה ותרגול (Scratch, Tinkercad וארדואינו)."
build_page("scratch", scratch, "Scratch",
           "Scratch — פרויקטי MasterClass, משחקים וסרטוני Tinkercad Scratch וארדואינו — ElecStudy.",
           "ai-courses-hero.jpg", "Scratch — ElecStudy",
           "קורס Scratch — תכנות ויזואלי לילדים ולמתחילים", v=1)

# ---------------- C LANGUAGE ----------------
clang = {
  "title": "C Language",
  "subtitle": "שפת C — מבוא לאלגוריתמים, משתנים, פונקציות, ביצוע מותנה וחוזר, מערכים, מצביעים, מבנים וקבצים",
  "heroSummary": "קורס שפת C: פלייליסט יוטיוב מלא, סרטון התקנת סביבת עבודה, ספר הלימוד להורדה וסיווג נושאי הקורס.",
  "groupName": "הנדסת תוכנה",
  "meta": [
    {"label": "C Language"},
    {"label": "ספר + פלייליסט"},
    {"label": "Code::Blocks / CLion", "accent": True}
  ],
  "officialDocsTitle": "חומרי הקורס",
  "docsTabLabel": "ספר ופלייליסט",
  "officialDocs": [
    {"label": "ספר — C Language (מהדורה 3, PDF)", "url": "../../materials/books/C_LangIG_3Version.pdf", "kind": "pdf", "primary": True},
    {"label": "פלייליסט יוטיוב — C Language Course", "url": YT_C, "kind": "link"}
  ],
  "chaptersTabLabel": "נושאי הקורס",
  "chaptersLeadTitle": "מבנה הקורס",
  "chaptersLead": "הקורס המקיף בסרטונים, בספר ובמצגות: מהצגת אלגוריתמים ותרשימי זרימה, דרך יסודות השפה, עבודה עם מערכים ומצביעים, ועד מבנים וקבצים.",
  "chapters": [
    {"number": 1, "title": "הצגת הקורס", "badge": "סרטון + ספר",
     "items": [
       {"kind": "video", "label": "וידאו תיאוריה — התקנת סביבת עבודה", "url": "https://youtu.be/t3oU4rlDWsE"},
       {"kind": "pdf", "label": "ספר — C Language (PDF)", "url": "../../materials/books/C_LangIG_3Version.pdf"},
       {"kind": "link", "label": "פלייליסט יוטיוב — כל הקורס", "url": YT_C}
     ]},
    {"number": 2, "title": "נושאי הקורס (פרקי הספר)", "badge": "9 נושאים",
     "items": [
       {"kind": "pdf", "label": "ספר מלא — C Language (PDF)", "url": "../../materials/books/C_LangIG_3Version.pdf"}
     ],
     "subtopics": [
       "מבוא — אלגוריתמים ותרשימי זרימה",
       "מושגי יסוד — משתנים וטיפוסים",
       "פונקציות בסיסיות — קלט/פלט (printf, scanf, getch)",
       "ביצוע מותנה — if / switch",
       "ביצוע חוזר — for / while / do-while",
       "מבנה נתונים סדרתי — מערכים ומחרוזות",
       "מצביעים וכתובות",
       "מבנה נתונים מורכב — struct / union",
       "עבודה עם קבצים"
     ]}
  ]
}
clang["heroSummary"] = "קורס שפת C: פלייליסט יוטיוב מלא, סרטון התקנת סביבת עבודה, ספר הלימוד להורדה וסיווג נושאי הקורס."
build_page("c-language", clang, "C Language",
           "שפת C — פלייליסט יוטיוב, ספר לימוד להורדה ונושאי הקורס — ElecStudy.",
           "ai-courses-hero.jpg", "C Language — ElecStudy",
           "קורס שפת C — מהאלגוריתם הראשון ועד קבצים ומצביעים", v=1)

# ---------------- INTERESTING CIRCUITS ----------------
ic = {
  "title": "מעגלים מעניינים",
  "subtitle": "מעגלים אלקטרוניים מעניינים — Flasher (מהבהב) עם מצגת תיאוריה וקובץ סימולציה ב-MultiSim",
  "heroSummary": "מעגלים מעניינים: פרויקטי מעגלים בהם נקדכם בכלים מקצועיים — החל מ-Flasher (מהבהב) עם מצגת תיאוריה וקובץ MultiSim.",
  "groupName": "נושאים מתקדמים",
  "meta": [
    {"label": "מעגלים מעניינים"},
    {"label": "MultiSim"},
    {"label": "מצגת + סימולציה", "accent": True}
  ],
  "chaptersTabLabel": "מעגלים",
  "chaptersLeadTitle": "סקירה",
  "chaptersLead": "סדרת מעגלים נבחרים — כל מעגל כולל מצגת תיאוריה להדפסה וקובץ סימולציה לשימוש ב-MultiSim.",
  "chapters": [
    {"number": 1, "title": "Flasher — מעגל מהבהב", "badge": "PDF + DOCX + MS14",
     "items": [
       {"kind": "pdf", "label": "מצגת תיאוריה — Flasher (PDF)", "url": "../../materials/interesting-circuits/Flasher.pdf"},
       {"kind": "doc", "label": "מצגת תיאוריה — Flasher (Word)", "url": "../../materials/interesting-circuits/Flasher.docx"},
       {"kind": "code", "label": "סימולציה — Flasher.ms14 (MultiSim)", "url": "../../materials/multisim/flasher.ms14"}
     ]}
  ]
}
build_page("interesting-circuits", ic, "מעגלים מעניינים",
           "מעגלים מעניינים — Flasher: מצגת תיאוריה וסימולציה ב-MultiSim — ElecStudy.",
           "analog-hero.jpg", "מעגלים מעניינים — ElecStudy",
           "מעגלים מעניינים — Flasher ומעגלים נבחרים", v=1)

print("built: takam, scratch, c-language, interesting-circuits")
