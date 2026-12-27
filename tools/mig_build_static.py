# -*- coding: utf-8 -*-
"""Build static migrated pages: automation, robotics, books, links, esp32-cam, tools."""
import json, os
from urllib.parse import quote
from mig_common import esc, static_page, write

R = r"D:\Development\elecstudy"
S = r"C:\Users\marka\.gemini\antigravity\brain\434724b4-e8d6-4afa-b63f-d94aa3ffd382\scratch"


def q(rel):
    return quote(rel, safe="/")


# ---------------- AUTOMATION / ROBOTICS ----------------
AUTO_FIX = {
    "מעי-בקרה-לאופניים": "מערכת בקרה לאופניים",
    "כפפה-לשפת-איילמים": "כפפה לשפת סימנים",
    "מדידת-נתוני-אקלים-בעזרת-בעזרת-כדור-פורח": "חקירת אקלים בעזרת כדור פורח",
    "מכונת-כביסה-1": "מכונת כביסה",
    "שער-הרכבת-1": "שער הרכבת",
    "ניהול-מסעדה_2": "ניהול מסעדה",
    "צג-לזיהוי-רעשים_2": "צג לזיהוי רעשים",
    "מכונית-פס-שחור_2": "מכונית פס שחור",
    "רובוטים-רוקדים-1": "רובוטים רוקדים",
    "רובוט-רודף-כרחק-1": "רובוט רודף מרחק",
    "רכב-שומר-מרחק-": "רכב שומר מרחק",
}


def pretty_title(img_name):
    stem = os.path.splitext(img_name)[0]
    if stem in AUTO_FIX:
        return AUTO_FIX[stem]
    stem = stem.strip("-_ ")
    return stem.replace("-", " ").replace("_", " ")


def build_projects(slug, title, lead, meta_pills, hero_h1):
    idx = json.load(open(os.path.join(S, "assets_dl", "proj_imgs", slug, "_index.json"), encoding="utf-8"))
    idx.sort(key=lambda r: r["i"])
    cards = []
    for r in idx:
        t = pretty_title(r["img_name"])
        img = "../../assets/projects/{}/{}".format(slug, q(r["img_name"]))
        pdf = "../../materials/{}/docs/{}".format(slug, q(r["pdf_name"]))
        cards.append(
            '<article class="proj-card">'
            f'<a class="proj-thumb" href="{pdf}" target="_blank" rel="noopener">'
            f'<img loading="lazy" src="{img}" alt="{esc(t)}"></a>'
            f'<div class="proj-body"><h3 class="proj-title">{esc(t)}</h3>'
            f'<a class="subpage-btn pdf" href="{pdf}" target="_blank" rel="noopener">פתיחת הפרויקט (PDF)</a>'
            '</div></article>'
        )
    n = len(idx)
    pill_html = "".join(
        f'<span class="meta-pill{" accent" if i == 0 else ""}">{esc(p)}</span>'
        for i, p in enumerate(meta_pills)
    )
    head = f"""  <header class="course-head">
    <div class="course-head-main">
      <h1>{esc(title)}</h1>
      <p class="course-sub">{esc(lead)}</p>
    </div>
    <div class="course-meta">
      {pill_html}
    </div>
  </header>"""
    body = f"""  <section class="section-card">
    <div class="section-card-head"><h3>קטלוג פרויקטים <span class="link-group-count">{n}</span></h3></div>
    <div class="section-card-body">
      <div class="proj-grid">
{chr(10).join(cards)}
      </div>
    </div>
  </section>"""
    html = static_page(
        title=title,
        meta_desc=f"{title} — {lead} — ElecStudy.",
        hero_img="projects-hero.jpg",
        hero_alt=f"{title} — ElecStudy",
        hero_h1=hero_h1,
        root_id=f"{slug}-root",
        skip_label="לקטלוג הפרויקטים",
        crumbs=[("פרויקטים", None), (title, None)],
        head_html=head,
        body_html=body,
    )
    write(os.path.join(R, "courses", slug, "index.html"), html)
    return n


n_auto = build_projects(
    "automation", "אוטומציה",
    "פרויקטי אוטומציה ובקרה מעשיים — פרויקטי גמר לתיכון, מכללות ומה״ט: בתים חכמים, חקלאות, אנרגיה, תחבורה, ניטור סביבה ומערכות בקרה.",
    ["אוטומציה", f"{62} פרויקטים", "PDF להורדה"],
    "פרויקטי אוטומציה — מבתים חכמים ועד מערכות בקרה וניטור",
)
n_rob = build_projects(
    "robotics", "רובוטים",
    "פרויקטי רובוטיקה מעשיים — רובוטים למיפוי, ניקוי, שומרי מסלול, מכוניות חכמות, זרועות רובוטיות ופרויקטי גמר.",
    ["רובוטים", f"{32} פרויקטים", "PDF להורדה"],
    "פרויקטי רובוטיקה — מכוניות חכמות, רובוטים שומרים וזרועות רובוטיות",
)

# ---------------- BOOKS ----------------
BOOKS = [
    ("CLang.jpg", "C_LangIG_3Version.pdf", "שפת C — מהדורה 3",
     "מדריך מעשי לשפת C: אלגוריתמים, משתנים, לולאות, מערכים, פונקציות ומצביעים."),
    ("ESP32_IDE.jpg", "ESP32_Book_IDE_Base.pdf", "ESP32 עם Arduino IDE — בסיס",
     "ספר לימוד ESP32 בסביבת Arduino IDE: התקנה, GPIO, חיישנים ותקשורת."),
    ("ESP32_IOT-3.jpg", "ESP32_Book_IDE_IOT.pdf", "ESP32 עם Arduino IDE — IoT",
     "פרויקטי IoT מתקדמים עם ESP32: Wi-Fi, Web Server, MQTT וחיישנים."),
    ("Python.png", "Python_Ver3.pdf", "Python — מהדורה 3",
     "יסודות שפת Python: תחביר, מבני נתונים, פונקציות, מודולים וקבצים."),
    ("PythonOOP.png", "Python_OOP.pdf", "Python — תכנות מונחה עצמים",
     "מחלקות, ירושה, פולימורפיזם ופיתוח מונחה עצמים ב-Python."),
    ("Scratch.png", "אלקטרוניקה_ישומית.pdf", "אלקטרוניקה ישומית עם Scratch",
     "מדריך מעשי לאלקטרוניקה ישומית ותכנות Scratch — משחקים, חיישנים וארדואינו."),
    ("CBook.png", "C_ForSchool.pdf", "C לבית הספר",
     "מבוא ידידותי לתכנות בשפת C לתלמידים — תרגילים ודוגמאות."),
    ("Matlab.png", "Matlab_Ver2.pdf", "Matlab — מהדורה 2",
     "מדריך שימושי ל-Matlab: מטריצות, גרפים, פונקציות וסקריפטים."),
    ("SiliconLabs.png", "SiliconBookVer2_0Si.pdf", "C8051F380 — מיקרובקר Silicon Labs",
     "ספר לימוד מפורט על C8051F380, כלים, Keil uVision ותכנות ב-C."),
    ("TakamExerc.png", "Computer_Network_Exercises.pdf", "תקשורת מחשבים — תרגילים",
     "תרגילי רשת ופרוטוקולים: OSI/TCP-IP, IP, ניתוב ודייקסטרה."),
    ("TakamTheory.png", "CompNetworksVer2.pdf", "תקשורת מחשבים — תיאוריה",
     "תיאוריית רשתות מחשבים: מודל השכבות, כבלים, Ethernet, IP ו-TCP."),
    ("Sensors-1.jpg", "Sensor_ProjectBook.pdf", "חיישנים ופרויקטים",
     "מדריך חיישנים ושילובם בפרויקטי תלמידים: תכנון, חיווט ותכנות."),
]
book_cards = []
for cover, pdf, btitle, bdesc in BOOKS:
    assert os.path.exists(os.path.join(R, "assets", "books", cover)), cover
    assert os.path.exists(os.path.join(R, "materials", "books", pdf)), pdf
    book_cards.append(
        '<article class="book-card">'
        f'<div class="book-cover"><img loading="lazy" src="../../assets/books/{q(cover)}" alt="{esc(btitle)}"></div>'
        f'<h3 class="book-title">{esc(btitle)}</h3>'
        f'<p class="book-desc">{esc(bdesc)}</p>'
        f'<a class="subpage-btn pdf" href="../../materials/books/{q(pdf)}" target="_blank" rel="noopener">הורד PDF</a>'
        '</article>'
    )
books_head = f"""  <header class="course-head">
    <div class="course-head-main">
      <h1>ספרים אלקטרוניים ללימוד אלקטרוניקה ומיקרו־בקרים</h1>
      <p class="course-sub">כאן תוכלו למצוא מדריכים וספרים שכתבתי ללימוד מעשי של אלקטרוניקה, מערכות משובצות ותכנות מיקרו־בקרים.</p>
    </div>
    <div class="course-meta">
      <span class="meta-pill accent">{len(BOOKS)} ספרים</span>
      <span class="meta-pill">PDF להורדה</span>
      <span class="meta-pill">חינם</span>
    </div>
  </header>"""
books_body = f"""  <section class="section-card">
    <div class="section-card-head"><h3>ספרים להורדה</h3></div>
    <div class="section-card-body">
      <div class="book-grid">
{chr(10).join(book_cards)}
      </div>
    </div>
  </section>"""
books_html = static_page(
    title="ספרים אלקטרוניים",
    meta_desc="ספרים אלקטרוניים חינמיים ללימוד אלקטרוניקה, מיקרו־בקרים ותכנות — שפת C, Python, ESP32, Arduino, Matlab, תקשורת מחשבים ועוד — ElecStudy.",
    hero_img="ai-courses-hero.jpg",
    hero_alt="ספרים אלקטרוניים — ElecStudy",
    hero_h1="ספרים אלקטרוניים ללימוד אלקטרוניקה ומיקרו־בקרים",
    root_id="books-root",
    skip_label="לספרים",
    crumbs=[("ספרים אלקטרוניים", None)],
    head_html=books_head,
    body_html=books_body,
)
write(os.path.join(R, "courses", "books", "index.html"), books_html)

# ---------------- LINKS ----------------
SRC_LABEL = {
    "rnt": "RNT", "arduino": "Arduino", "docs": "Docs", "keil": "Keil",
    "silabs": "Silicon Labs", "alt": "Alt", "he": "עברית", "community": "Community",
}
LINKS_ORDER = [
    ("arduino-links", "Arduino Links",
     "קטלוג עברי ל־Arduino עם עדיפות ל־Random Nerd Tutorials כמקור הראשי למדריכים מעשיים, ובתוספת Arduino Docs כמקור הרשמי לבסיס, IDE, examples, boards ו־language reference. הקטלוג מיועד גם למתחילים וגם למי שרוצה מסלול מסודר בין חיישנים, תצוגות, תקשורת ופרויקטים."),
    ("esp32-arduinoide-links", "ESP32 Arduino IDE Links",
     "קטלוג מורחב ל־ESP32 עם Arduino IDE, המשלב בין התיעוד הרשמי של Arduino ESP32, מדריכים מעשיים באנגלית ו־מקורות נבחרים בעברית. כל כרטיס מאגד נושא אחד ונותן מעבר מהיר בין API, מדריך יישומי ומקור מקומי כאשר קיים כזה."),
    ("esp32-upython-links", "ESP32 MicroPython Links",
     "קטלוג MicroPython ל־ESP32: התקנה, GPIO, ADC, PWM, טיימרים, Wi-Fi, WebREPL, ESP-NOW, חיישנים, OLED, Web Server ו־MQTT."),
    ("silicon-labs-links", "Silicon Labs Links",
     "קטלוג מורחב ל־משפחת C8051Fxxx של Silicon Labs, עם דגש ראשי על C8051F380 / F38x כנקודת כניסה נוחה, עם עדיפות ברורה ל־Keil uVision ו־C51/PK51, ולאחר מכן מקורות רלוונטיים ל־Silicon Labs IDE / 8-bit Studio / Simplicity Studio ולכלים חלופיים כמו SDCC ו־IAR."),
]


def clean_text(s):
    return (s or "").replace("מיקרופיתון", "MicroPython").strip()


cam_cards = json.load(open(os.path.join(S, "js_esp32-cam-projects.json"), encoding="utf-8"))


def render_link_cards(cards):
    out = []
    for c in cards:
        cat = clean_text(c.get("category"))
        ttl = clean_text(c.get("title"))
        blurb = clean_text(c.get("blurb"))
        tags = "".join(f'<span class="link-tag">{esc(clean_text(t))}</span>' for t in (c.get("tags") or []))
        acts = []
        for l in c.get("links") or []:
            href = (l.get("href") or "").strip()
            if not href:
                continue
            lbl = clean_text(l.get("label"))
            src = SRC_LABEL.get(l.get("source"), "")
            txt = f"{lbl} ({src})" if src else lbl
            acts.append(f'<a class="subpage-btn link" href="{esc(href)}" target="_blank" rel="noopener">{esc(txt)} ↗</a>')
        cat_span = f'<span class="link-tag" style="background:#fef3c7;color:#92400e">{esc(cat)}</span>' if cat else ""
        out.append(
            '<article class="link-card">'
            f'<div class="link-tags">{cat_span}{tags}</div>'
            f'<h3>{esc(ttl)}</h3>'
            + (f'<p>{esc(blurb)}</p>' if blurb else "")
            + f'<div class="link-actions">{"".join(acts)}</div>'
            '</article>'
        )
    return "\n".join(out)


def build_links():
    groups_html = []
    total_cards = 0
    toc = []
    for key, h, lead in LINKS_ORDER:
        cards = json.load(open(os.path.join(S, f"js_{key}.json"), encoding="utf-8"))
        total_cards += len(cards)
        gid = key.replace("-links", "").replace("-", "-")
        toc.append(f'<a class="link-tag" href="#group-{gid}">{esc(h)}</a>')
        groups_html.append(
            f'  <section class="section-card" id="group-{gid}">\n'
            f'    <div class="section-card-head"><h2 class="link-group-head" style="margin:0">{esc(h)} <span class="link-group-count">{len(cards)}</span></h2></div>\n'
            f'    <div class="section-card-body">\n'
            f'      <p class="section-lead" style="margin-bottom:14px">{esc(lead)}</p>\n'
            f'      <div class="link-grid">\n{render_link_cards(cards)}\n      </div>\n'
            f'    </div>\n  </section>'
        )
    head = """  <header class="course-head">
    <div class="course-head-main">
      <h1>קישורים ומשאבים — Arduino, ESP32 ו-Silicon Labs</h1>
      <p class="course-sub">קטלוגים מובחרים של מדריכים, תיעוד רשמי ומקורות בעברית ל־Arduino, ESP32 (Arduino IDE ו-MicroPython) ומיקרובקרי Silicon Labs.</p>
    </div>
    <div class="course-meta">
      <span class="meta-pill accent">5 קטלוגים</span>
      <span class="meta-pill">Arduino · ESP32 · Silicon Labs</span>
      <span class="meta-pill">מתעדכן</span>
    </div>
  </header>"""
    body = (
        '  <div class="dp-quick" style="margin-bottom:16px">'
        '<span class="dp-quick-label">קפיצה לקטלוג:</span> '
        + " ".join(toc)
        + f' <a class="link-tag" href="../esp32-cam/index.html">פרויקטים עם ESP32-CAM</a>'
        '</div>\n'
        '<div class="link-groups">\n' + "\n".join(groups_html) + "\n</div>\n"
        '  <section class="section-card" style="margin-top:18px">\n'
        '    <div class="section-card-head"><h3>קישורים נוספים באתר</h3></div>\n'
        '    <div class="section-card-body">\n'
        '      <div class="link-grid">\n'
        '        <article class="link-card"><h3>פרויקטים עם ESP32-CAM</h3><p>קטלוג נפרד של 14 כרטיסי פרויקטים עם ESP32-CAM.</p><div class="link-actions"><a class="subpage-btn link" href="../esp32-cam/index.html">לעמוד הפרויקטים ‹</a></div></article>\n'
        '        <article class="link-card"><h3>C8051F380 (Silicon Labs)</h3><p>12 פרקים · ≈300 קבצי C · 46 מסמכים · Keil uVision.</p><div class="link-actions"><a class="subpage-btn link" href="../c8051f380/index.html#chapters">לקורס ‹</a></div></article>\n'
        '        <article class="link-card"><h3>Arduino</h3><p>9 פרקים · 350 סקצ\'ים (.ino) · מסמכי Word/PDF וארכיונים.</p><div class="link-actions"><a class="subpage-btn link" href="../arduino/index.html#chapters">לקורס ‹</a></div></article>\n'
        '        <article class="link-card"><h3>ESP32 Arduino IDE</h3><p>22 פרקים · 737 סקצ\'ים · Wi-Fi, WebServer, BLE, ESP-NOW, FreeRTOS.</p><div class="link-actions"><a class="subpage-btn link" href="../esp32-arduino/index.html#chapters">לקורס ‹</a></div></article>\n'
        '        <article class="link-card"><h3>ESP32 MicroPython</h3><p>21 פרקים · 714 סקריפטים (.py) · WebServer, BLE, uasyncio, I2S.</p><div class="link-actions"><a class="subpage-btn link" href="../esp32-micropython/index.html#chapters">לקורס ‹</a></div></article>\n'
        '        <article class="link-card"><h3>מחשבונים וסימולטורים</h3><p>מחשבון נגדים, מחולל C8051F380 וסימולטור BJT.</p><div class="link-actions"><a class="subpage-btn link" href="../tools/index.html">לכלים ‹</a></div></article>\n'
        '        <article class="link-card"><h3>מכשור וציוד (MasterClass)</h3><p>סרטוני ציוד מעבדה, הלחמה והרכבת צמות.</p><div class="link-actions"><a class="subpage-btn link" href="../instruments/index.html">לסרטונים ‹</a></div></article>\n'
        '        <article class="link-card"><h3>ספרים אלקטרוניים</h3><p>12 ספרים חינמיים להורדה ב-PDF.</p><div class="link-actions"><a class="subpage-btn link" href="../books/index.html">לספרים ‹</a></div></article>\n'
        '      </div>\n'
        '    </div>\n'
        '  </section>'
    )
    html = static_page(
        title="קישורים ומשאבים",
        meta_desc="קישורים ומשאבים — קטלוגי מדריכים ל-Arduino, ESP32 Arduino IDE, ESP32 MicroPython ו-Silicon Labs C8051F380 — ElecStudy.",
        hero_img="ai-courses-hero.jpg",
        hero_alt="קישורים ומשאבים — ElecStudy",
        hero_h1="קישורים ומשאבים — קטלוגי מדריכים ל-Arduino, ESP32 ו-Silicon Labs",
        root_id="links-root",
        skip_label="לקטלוגי הקישורים",
        crumbs=[("קישורים ומשאבים", None)],
        head_html=head,
        body_html=body,
    )
    write(os.path.join(R, "courses", "links", "index.html"), html)
    return total_cards + len(cam_cards)


build_links()

# ---------------- ESP32-CAM ----------------
cam_head = """  <header class="course-head">
    <div class="course-head-main">
      <h1>פרויקטים עם ESP32-CAM</h1>
      <p class="course-sub">קטלוג ממוקד ל־ESP32-CAM, בנוי קודם כל על Random Nerd Tutorials ומורחב עם מקורות רשמיים של Espressif, Arduino ומקורות קהילתיים חזקים. העמוד מחולק לפי נושאים שימושיים באמת: העלאה ראשונה, stream, צילום, אחסון, ענן, CV, רובוטיקה ולוחות חלופיים.</p>
    </div>
    <div class="course-meta">
      <span class="meta-pill accent">14 כרטיסים</span>
      <span class="meta-pill">43 קישורים</span>
      <span class="meta-pill">Streaming · CV · רובוטיקה</span>
    </div>
  </header>"""
cam_body = f"""  <section class="section-card">
    <div class="section-card-head"><h3>מדריכים ופרויקטים <span class="link-group-count">{len(cam_cards)}</span></h3></div>
    <div class="section-card-body">
      <div class="link-grid">
{render_link_cards(cam_cards)}
      </div>
      <p class="section-lead" style="margin-top:14px">לקישורים נוספים ל־Arduino, ESP32 ו-Silicon Labs ראו את עמוד <a href="../links/index.html">קישורים ומשאבים</a>.</p>
    </div>
  </section>"""
cam_html = static_page(
    title="פרויקטים עם ESP32-CAM",
    meta_desc="פרויקטים עם ESP32-CAM — מדריכים ל-streaming, צילום, ענן, ראייה ממוחשבת ורובוטיקה — ElecStudy.",
    hero_img="projects-hero.jpg",
    hero_alt="פרויקטים עם ESP32-CAM — ElecStudy",
    hero_h1="פרויקטים עם ESP32-CAM — מצלמה, streaming וראייה ממוחשבת",
    root_id="esp32-cam-root",
    skip_label="לפרויקטים",
    crumbs=[("פרויקטים", None), ("פרויקטים עם ESP32-CAM", None)],
    head_html=cam_head,
    body_html=cam_body,
)
write(os.path.join(R, "courses", "esp32-cam", "index.html"), cam_html)

# ---------------- TOOLS ----------------
tor_names = [
    ("NPN_Fixed_Bias-1.jpg", "NPN Fixed Bias"),
    ("NPN_Collector_To_Base_Bias-1.jpg", "Collector-to-Base Feedback Bias"),
    ("NPN_Base_with_Emitter_Bias-1.jpg", "Emitter Bias"),
    ("NPN_Voltage_Divide_Bias-1.jpg", "Voltage Divider Bias"),
]
tor_figs = "".join(
    f'<figure class="tool-bjt-fig"><img loading="lazy" src="../../assets/tools/transistor/{q(fn)}" alt="{esc(cap)}"><figcaption>{esc(cap)}</figcaption></figure>'
    for fn, cap in tor_names
)
tools_styles = """\
.tool-bjt-grid { display: grid; grid-template-columns: repeat(auto-fill, minmax(220px, 1fr)); gap: 12px; }
.tool-bjt-fig { margin: 0; padding: 10px; border-radius: 12px; background: #fff; border: 1.5px solid #e5ddf7; text-align: center; }
.tool-bjt-fig img { max-width: 100%; height: auto; display: block; margin: 0 auto 6px; border-radius: 8px; }
.tool-bjt-fig figcaption { font-size: .82rem; font-weight: 700; color: #441d66; }"""
tools_head = """  <header class="course-head">
    <div class="course-head-main">
      <h1>מחשבונים וסימולטורים</h1>
      <p class="course-sub">כלים אינטראקטיביים ללימוד אלקטרוניקה ומיקרובקרים: מחשבון נגדים, מחולל אוגרים ל-C8051F380 (Silicon Labs) וסימולטור BJT.</p>
    </div>
    <div class="course-meta">
      <span class="meta-pill accent">4 כלים</span>
      <span class="meta-pill">Resistor · C8051 · BJT</span>
      <span class="meta-pill">פועל בדפדפן</span>
    </div>
  </header>"""
card_style = 'style="margin-bottom:16px"'
tools_body = f"""  <section class="section-card" id="tool-resistor" {card_style}>
    <div class="section-card-head"><h3>מחשבון נגדים — צפייה ופענוח צבעים</h3></div>
    <div class="section-card-body">
      <div class="tool-embed">
        <div class="tool-embed-body">
          <div class="elecstudy-resistor-calculator" data-resistor-calculator>
            <noscript>צריך להפעיל JavaScript כדי להשתמש במחשבון הנגדים.</noscript>
          </div>
        </div>
      </div>
    </div>
  </section>
  <section class="section-card" id="tool-c8051-config" {card_style}>
    <div class="section-card-head"><h3>C8051F380 Silicon Labs — מחולל קונפיגורציה (Full Configurator)</h3></div>
    <div class="section-card-body">
      <div class="tool-embed">
        <div class="tool-embed-body">
          <div class="c8051-app" data-c8051-configurator>
            <noscript>צריך להפעיל JavaScript כדי להשתמש במחולל הקונפיגורציה.</noscript>
          </div>
        </div>
      </div>
    </div>
  </section>
  <section class="section-card" id="tool-c8051-crossbar" {card_style}>
    <div class="section-card-head"><h3>C8051F380 Silicon Labs — Basic Crossbar Simulator</h3></div>
    <div class="section-card-body">
      <div class="tool-embed">
        <div class="tool-embed-body">
          <div class="c8051-app" data-c8051-basic-crossbar>
            <noscript>צריך להפעיל JavaScript כדי להשתמש בסימולטור ה-Crossbar.</noscript>
          </div>
        </div>
      </div>
    </div>
  </section>
  <section class="section-card" id="tool-bjt" {card_style}>
    <div class="section-card-head"><h3>סימולטור BJT DC — טרנזיסטור NPN</h3></div>
    <div class="section-card-body">
      <div class="tool-bjt-grid">
        {tor_figs}
      </div>
    </div>
  </section>
  <p class="section-lead">כלים נוספים וקישורים: <a href="../links/index.html">קישורים ומשאבים</a> · <a href="../books/index.html">ספרים אלקטרוניים</a> · <a href="../multisim/index.html">סימולציות MultiSim</a>.</p>"""
tools_scripts = """<script src="../../assets/tools/resistor-calculator.js"></script>
<script src="../../assets/tools/configurator.js"></script>
<script src="../../assets/tools/basic-crossbar.js"></script>"""
tools_html = static_page(
    title="מחשבונים וסימולטורים",
    meta_desc="מחשבונים וסימולטורים — מחשבון נגדים, מחולל C8051F380 (Silicon Labs) וסימולטור BJT — ElecStudy.",
    hero_img="equipment-hero.jpg",
    hero_alt="מחשבונים וסימולטורים — ElecStudy",
    hero_h1="מחשבונים וסימולטורים — כלים אינטראקטיביים לאלקטרוניקה",
    root_id="tools-root",
    skip_label="לכלים",
    crumbs=[("ספרים, כלים ושיעורים", "../../index.html"), ("מחשבונים וסימולטורים", None)],
    head_html=tools_head,
    body_html=tools_body,
    styles=tools_styles,
    scripts=tools_scripts,
    extra_head='<link rel="stylesheet" href="../../assets/tools/resistor-calculator.css?v=1">\n<link rel="stylesheet" href="../../assets/tools/configurator.css?v=1">',
)
write(os.path.join(R, "courses", "tools", "index.html"), tools_html)

print("built: automation(%d), robotics(%d), books(%d), links, esp32-cam(%d), tools" % (
    n_auto, n_rob, len(BOOKS), len(cam_cards)))
