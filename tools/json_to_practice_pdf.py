"""
ElecStudy — Local JSON-to-Practice-PDF Converter (DF-001 + CS-001 + STYLE_GUIDE.md)
Builds a crisp A4 Hebrew Practice PDF directly from a verified solutions JSON file
using the approved Engineering Trio styles (#2 Snow White & Crimson, #4 Cloud Grey & Electric Orange,
#7 Classic Academic Monochrome) so all printable materials share one cohesive textbook standard.
"""
import json, os, re, subprocess, sys, tempfile, pymupdf

CHROME = r"C:\Program Files\Google\Chrome\Application\chrome.exe"
FONT_PATH = r"C:\Windows\Fonts\arial.ttf"
CS001 = "Copyright © 2026 ElecStudy.org – Electronics Education Taslitski Mark markalex012@gmail.com WhatsApp 050-7612239"

BADGE_CLS = {"קל": "b-easy", "בינוני": "b-med", "מתקדם": "b-hard"}

# Approved Engineering Trio palettes (STYLE_GUIDE.md)
STYLES = {
    "2": {  # Style #2 — Snow White & Crimson Tech (Default)
        "hdr_bg": "#ffffff",
        "hdr_ink": "#111318",
        "hdr_sub": "#4a5160",
        "hdr_border": "#e2e6ee",
        "hdr_accent": "#c81e2b",
        "pill_bg": "#fdf2f3",
        "pill_ink": "#a81420",
        "pill_border": "#f3c1c6",
        "card_border": "#dce1ea",
        "qhead_bg": "#f8f9fb",
        "qhead_border": "#e5e9f0",
        "qtitle_ink": "#111318",
        "ans_accent": "#c81e2b",
        "th_bg": "#f4f6f9",
        "th_ink": "#111318",
        "num_ink": "#c81e2b",
    },
    "4": {  # Style #4 — Cloud Grey & Electric Orange
        "hdr_bg": "#f3f5f8",
        "hdr_ink": "#1a1f28",
        "hdr_sub": "#505968",
        "hdr_border": "#d6dce6",
        "hdr_accent": "#e8590c",
        "pill_bg": "#fff3eb",
        "pill_ink": "#c24405",
        "pill_border": "#f8c9a8",
        "card_border": "#d6dce6",
        "qhead_bg": "#f3f5f8",
        "qhead_border": "#dfe4ec",
        "qtitle_ink": "#1a1f28",
        "ans_accent": "#e8590c",
        "th_bg": "#eef1f6",
        "th_ink": "#1a1f28",
        "num_ink": "#d94e07",
    },
    "7": {  # Style #7 — Classic Academic Monochrome
        "hdr_bg": "#ffffff",
        "hdr_ink": "#111111",
        "hdr_sub": "#444444",
        "hdr_border": "#cccccc",
        "hdr_accent": "#111111",
        "pill_bg": "#f3f3f3",
        "pill_ink": "#111111",
        "pill_border": "#bdbdbd",
        "card_border": "#d0d0d0",
        "qhead_bg": "#f7f7f7",
        "qhead_border": "#dedede",
        "qtitle_ink": "#111111",
        "ans_accent": "#111111",
        "th_bg": "#f0f0f0",
        "th_ink": "#111111",
        "num_ink": "#111111",
    },
}


def build_css(st):
    return f"""
@page {{ size: A4; margin: 12mm 12mm 16mm 12mm; }}
* {{ box-sizing: border-box; }}
body {{
  font-family: "Segoe UI", Arial, sans-serif;
  color: #181c24;
  background: #ffffff;
  margin: 0;
  font-size: 10pt;
  line-height: 1.45;
  direction: rtl;
}}
.hdr {{
  background: {st['hdr_bg']};
  color: {st['hdr_ink']};
  border: 1px solid {st['hdr_border']};
  border-right: 5px solid {st['hdr_accent']};
  padding: 11px 16px;
  border-radius: 8px;
  margin-bottom: 12px;
  display: flex;
  justify-content: space-between;
  align-items: center;
  gap: 12px;
}}
.hdr h1 {{ margin: 0; font-size: 15.5pt; font-weight: 800; color: {st['hdr_ink']}; }}
.hdr p {{ margin: 3px 0 0; font-size: 8.8pt; color: {st['hdr_sub']}; }}
.hdr-pill {{
  background: {st['pill_bg']};
  color: {st['pill_ink']};
  border: 1px solid {st['pill_border']};
  border-radius: 999px;
  padding: 4px 12px;
  font-size: 8.6pt;
  font-weight: 800;
  white-space: nowrap;
}}
.q-card {{
  border: 1px solid {st['card_border']};
  border-radius: 8px;
  margin-bottom: 10px;
  page-break-inside: avoid;
  break-inside: avoid;
  overflow: hidden;
  background: #ffffff;
}}
.q-head {{
  background: {st['qhead_bg']};
  border-bottom: 1px solid {st['qhead_border']};
  border-right: 3px solid {st['hdr_accent']};
  padding: 6px 12px;
  display: flex;
  justify-content: space-between;
  align-items: center;
  gap: 8px;
}}
.q-title {{ font-weight: 800; font-size: 10.1pt; color: {st['qtitle_ink']}; }}
.badge {{
  font-size: 8.1pt; font-weight: 800; padding: 2px 10px;
  border-radius: 999px; border: 1px solid transparent; white-space: nowrap;
}}
.b-easy {{ background: #e8f7ee; color: #13683a; border-color: #b5e3c7; }}
.b-med  {{ background: #fff6e5; color: #9a5500; border-color: #f4d299; }}
.b-hard {{ background: #fdecec; color: #a11c2c; border-color: #f3b8bf; }}
.q-body {{ padding: 8px 13px 10px; }}
.q-stmt {{ margin: 0 0 6px; font-size: 9.8pt; }}
.q-svg {{ text-align: center; margin: 5px 0 6px; }}
.q-svg svg {{ max-width: 92%; max-height: 185px; height: auto; }}
.q-sub {{ margin: 4px 0 0; padding-right: 18px; font-size: 9.5pt; }}
.q-sub li {{ margin-bottom: 2px; }}
.ans-sec {{ page-break-before: always; break-before: page; }}
.ans-h {{
  font-size: 13.2pt; font-weight: 800; color: {st['hdr_ink']};
  border-right: 4px solid {st['ans_accent']}; padding-right: 9px; margin: 0 0 10px;
}}
table.ans {{ width: 100%; border-collapse: collapse; font-size: 8.7pt; }}
table.ans th {{
  background: {st['th_bg']}; color: {st['th_ink']}; font-weight: 800;
  border: 1px solid {st['card_border']}; padding: 5px 8px; text-align: right;
}}
table.ans td {{
  border: 1px solid {st['qhead_border']}; padding: 4.5px 8px; vertical-align: top;
}}
table.ans td.num {{ width: 34px; text-align: center; font-weight: 800; color: {st['num_ink']}; }}
"""


def split_statement_subitems(stmt):
    """Split 'intro. א. ... ב. ... ג. ...' into (intro, [sub1, sub2, ...]) cleanly."""
    m = re.search(r"(?:^|\s)א[.'׳]\s+", stmt)
    if not m:
        return stmt.strip(), []
    intro = stmt[:m.start()].strip()
    rest = stmt[m.start():].strip()
    parts = re.split(r"(?:^|\s)([אבגדה])[.'׳]\s+", rest)
    items = []
    for i in range(1, len(parts), 2):
        txt = parts[i + 1].strip() if i + 1 < len(parts) else ""
        if txt:
            items.append(txt)
    return intro, items


def extract_answer_summary(q):
    for b in q.get("blocks", []):
        if "summaryTable" in b:
            rows = b["summaryTable"].get("rows", [])
            chunks = []
            for r in rows:
                if len(r) >= 2:
                    k = re.sub(r"<[^>]+>", "", str(r[0])).strip()
                    v = re.sub(r"<[^>]+>", "", str(r[1])).strip()
                    chunks.append(f"{k}: {v}")
                elif len(r) == 1:
                    chunks.append(re.sub(r"<[^>]+>", "", str(r[0])).strip())
            return " | ".join(chunks)
    return ""


def convert_json_to_pdf(json_path, pdf_path, header_title=None, style_id="2"):
    st = STYLES.get(str(style_id), STYLES["2"])
    data = json.load(open(json_path, encoding="utf-8"))
    item = data["items"][0]
    qs = item["questions"]
    raw_title = header_title or re.sub(r"^פתרון\s+\d+\s+תרגילים\s*[—–-]\s*", "", item["title"])
    title = raw_title.replace("פתרון תרגילים — ", "")

    counts = {"קל": 0, "בינוני": 0, "מתקדם": 0}
    cards_html = []
    ans_rows = []

    for idx, q in enumerate(qs, 1):
        badge = q.get("badge", "בינוני")
        counts[badge] = counts.get(badge, 0) + 1
        bcls = BADGE_CLS.get(badge, "b-med")
        qtitle = q.get("title", f"שאלה {idx}")
        intro, subs = split_statement_subitems(q.get("statement", ""))

        first_svg = ""
        for b in q.get("blocks", []):
            if "svg" in b:
                first_svg = b["svg"]
                break

        sub_html = ""
        if subs:
            lis = "".join(f"<li>{s}</li>" for s in subs)
            sub_html = f'<ol class="q-sub">{lis}</ol>'

        svg_html = f'<div class="q-svg">{first_svg}</div>' if first_svg else ""
        cards_html.append(
            f'<article class="q-card">'
            f'<div class="q-head"><span class="q-title">{qtitle}</span><span class="badge {bcls}">{badge}</span></div>'
            f'<div class="q-body"><p class="q-stmt">{intro}</p>{svg_html}{sub_html}</div>'
            f'</article>'
        )

        ans_txt = extract_answer_summary(q)
        ans_rows.append(f'<tr><td class="num">{idx}</td><td dir="ltr" style="text-align:left">{ans_txt}</td></tr>')

    subtitle = f"אוסף תרגילים מדורג לרמת הנדסאים ({len(qs)} שאלות: {counts['קל']} קל · {counts['בינוני']} בינוני · {counts['מתקדם']} מתקדם) | ElecStudy"
    html = (
        f'<!doctype html><html lang="he" dir="rtl"><head><meta charset="utf-8">'
        f'<style>{build_css(st)}</style></head><body>'
        f'<header class="hdr"><div><h1>{title}</h1><p>{subtitle}</p></div>'
        f'<span class="hdr-pill">{len(qs)} שאלות + תשובות סופיות</span></header>'
        + "".join(cards_html)
        + f'<section class="ans-sec"><h2 class="ans-h">תשובות סופיות — {title} (שאלות 1–{len(qs)})</h2>'
        f'<table class="ans"><thead><tr><th style="width:42px;text-align:center">שאלה</th><th>תשובה סופית</th></tr></thead>'
        f'<tbody>{"".join(ans_rows)}</tbody></table></section>'
        f'</body></html>'
    )

    os.makedirs(os.path.dirname(pdf_path), exist_ok=True)
    with tempfile.NamedTemporaryFile("w", suffix=".html", encoding="utf-8", delete=False) as tf:
        tf.write(html)
        tmp_html = tf.name
    tmp_pdf = tmp_html + ".pdf"

    try:
        subprocess.run(
            [CHROME, "--headless=new", "--disable-gpu", "--no-pdf-header-footer",
             f"--print-to-pdf={tmp_pdf}", "file:///" + tmp_html.replace("\\", "/")],
            check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL
        )
        doc = pymupdf.open(tmp_pdf)
        total_p = len(doc)
        for i, page in enumerate(doc, 1):
            r = page.rect
            rect = pymupdf.Rect(16, r.height - 15, r.width - 16, r.height - 3)
            page.insert_textbox(
                rect, f"{CS001}  |  Page {i}/{total_p}",
                fontsize=7.0, fontname="cs_arial", fontfile=FONT_PATH,
                color=(0.30, 0.33, 0.40), align=pymupdf.TEXT_ALIGN_CENTER
            )
        doc.save(pdf_path, deflate=True, garbage=3)
        doc.close()
        print(f"OK {os.path.basename(pdf_path)} [style #{style_id}]: {total_p}p, {os.path.getsize(pdf_path)/1024:.1f} KB")
    finally:
        for p in (tmp_html, tmp_pdf):
            if os.path.exists(p):
                os.remove(p)


if __name__ == "__main__":
    args = sys.argv[1:]
    style_id = "2"
    if "--style" in args:
        i = args.index("--style")
        style_id = args[i + 1]
        del args[i:i + 2]
    if len(args) < 2:
        print("Usage: python json_to_practice_pdf.py [--style 2|4|7] <solutions.json> <output.pdf> [header_title]")
        sys.exit(1)
    convert_json_to_pdf(args[0], args[1], args[2] if len(args) > 2 else None, style_id=style_id)
