"""
ElecStudy — Local JSON-to-Practice-PDF Converter (DF-001 + CS-001)
Builds a crisp A4 Hebrew Practice PDF directly from a verified solutions JSON file
so problem statements, numbered SVGs, and final answers match 100% with zero extra AI tokens.
"""
import json, os, re, subprocess, sys, tempfile, pymupdf

CHROME = r"C:\Program Files\Google\Chrome\Application\chrome.exe"
FONT_PATH = r"C:\Windows\Fonts\arial.ttf"
CS001 = "Copyright © 2026 ElecStudy.org – Electronics Education Taslitski Mark markalex012@gmail.com WhatsApp 050-7612239"

BADGE_CLS = {"קל": "b-easy", "בינוני": "b-med", "מתקדם": "b-hard"}

CSS = """
@page { size: A4; margin: 12mm 12mm 16mm 12mm; }
* { box-sizing: border-box; }
body {
  font-family: "Segoe UI", Arial, sans-serif;
  color: #1f1630;
  background: #ffffff;
  margin: 0;
  font-size: 10pt;
  line-height: 1.45;
  direction: rtl;
}
.hdr {
  background: linear-gradient(135deg, #5d248a, #3c1461);
  color: #fff;
  padding: 13px 18px;
  border-radius: 12px;
  margin-bottom: 12px;
  display: flex;
  justify-content: space-between;
  align-items: center;
  gap: 12px;
}
.hdr h1 { margin: 0; font-size: 16pt; font-weight: 800; }
.hdr p { margin: 3px 0 0; font-size: 9pt; opacity: .92; }
.hdr-pill {
  background: rgba(255,255,255,.18);
  border: 1px solid rgba(255,255,255,.35);
  border-radius: 999px;
  padding: 4px 12px;
  font-size: 8.8pt;
  font-weight: 700;
  white-space: nowrap;
}
.q-card {
  border: 1px solid #d9cbe9;
  border-radius: 11px;
  margin-bottom: 10px;
  page-break-inside: avoid;
  break-inside: avoid;
  overflow: hidden;
  background: #fff;
}
.q-head {
  background: #f5effb;
  border-bottom: 1px solid #e3d6f1;
  padding: 6px 12px;
  display: flex;
  justify-content: space-between;
  align-items: center;
  gap: 8px;
}
.q-title { font-weight: 800; font-size: 10.2pt; color: #2b1048; }
.badge {
  font-size: 8.2pt; font-weight: 800; padding: 2px 10px;
  border-radius: 999px; border: 1px solid transparent; white-space: nowrap;
}
.b-easy { background: #e8f7ee; color: #13683a; border-color: #b5e3c7; }
.b-med  { background: #fff6e5; color: #9a5500; border-color: #f4d299; }
.b-hard { background: #fdecec; color: #a11c2c; border-color: #f3b8bf; }
.q-body { padding: 8px 13px 10px; }
.q-stmt { margin: 0 0 6px; font-size: 9.8pt; }
.q-svg { text-align: center; margin: 5px 0 6px; }
.q-svg svg { max-width: 92%; max-height: 185px; height: auto; }
.q-sub { margin: 4px 0 0; padding-right: 18px; font-size: 9.5pt; }
.q-sub li { margin-bottom: 2px; }
.ans-sec { page-break-before: always; break-before: page; }
.ans-h {
  font-size: 13.5pt; font-weight: 800; color: #3c1461;
  border-right: 4px solid #6b2ca0; padding-right: 9px; margin: 0 0 10px;
}
table.ans { width: 100%; border-collapse: collapse; font-size: 8.7pt; }
table.ans th {
  background: #f0e6fa; color: #2b1048; font-weight: 800;
  border: 1px solid #d4c3e8; padding: 5px 8px; text-align: right;
}
table.ans td {
  border: 1px solid #dfd3ee; padding: 4.5px 8px; vertical-align: top;
}
table.ans td.num { width: 34px; text-align: center; font-weight: 800; color: #4c1b78; }
"""


def split_statement_subitems(stmt):
    """Split 'intro. א. ... ב. ... ג. ...' into (intro, [sub1, sub2, ...]) cleanly."""
    # Check for א. / א׳ or 1. markers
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


def convert_json_to_pdf(json_path, pdf_path, header_title=None):
    data = json.load(open(json_path, encoding="utf-8"))
    item = data["items"][0]
    qs = item["questions"]
    title = header_title or item["title"].replace("פתרון 20 תרגילים — ", "").replace("פתרון תרגילים — ", "")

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
        f'<style>{CSS}</style></head><body>'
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
                color=(0.35, 0.27, 0.45), align=pymupdf.TEXT_ALIGN_CENTER
            )
        doc.save(pdf_path, deflate=True, garbage=3)
        doc.close()
        print(f"OK {os.path.basename(pdf_path)}: {total_p} pages, {os.path.getsize(pdf_path)/1024:.1f} KB, CS-001 stamped on all pages.")
    finally:
        for p in (tmp_html, tmp_pdf):
            if os.path.exists(p):
                os.remove(p)


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Usage: python json_to_practice_pdf.py <solutions.json> <output.pdf> [header_title]")
        sys.exit(1)
    convert_json_to_pdf(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
