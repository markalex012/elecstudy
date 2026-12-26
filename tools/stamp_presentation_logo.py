"""
ElecStudy — Presentation Page-1 Author Logo Stamper (CS-001 / Brand Standard)
Stamps the rounded 'by Mark Taslitsky' badge onto page 1 of presentation PDFs
that do not already contain it.
"""
import glob, io, os, sys, pymupdf
from PIL import Image, ImageDraw

ROOT = r"D:\Development\elecstudy"
LOGO_PATH = os.path.join(ROOT, "assets", "brand", "by-mark-taslitsky.png")


def make_pill_png(logo_path):
    im = Image.open(logo_path).convert("RGBA")
    w, h = im.size
    # Create rounded pill mask with subtle padding
    mask = Image.new("L", (w, h), 0)
    draw = ImageDraw.Draw(mask)
    radius = min(h // 2, 28)
    draw.rounded_rectangle((0, 0, w - 1, h - 1), radius=radius, fill=255)
    pill = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    pill.paste(im, (0, 0), mask)
    # Subtle light border so it pops on dark slides too
    bdraw = ImageDraw.Draw(pill)
    bdraw.rounded_rectangle((1, 1, w - 2, h - 2), radius=radius, outline=(255, 255, 255, 90), width=2)
    buf = io.BytesIO()
    pill.save(buf, format="PNG")
    return buf.getvalue(), w / h


def stamp_pdf(pdf_path, pill_bytes, aspect, force=False):
    doc = pymupdf.open(pdf_path)
    p0 = doc[0]
    t0 = p0.get_text("text")
    if not force and ("Mark Taslitsky" in t0 or "Taslitsky" in t0 or "טסליצקי" in t0):
        doc.close()
        return False

    r = p0.rect
    # Scale cleanly for 16:9 (960x540) vs portrait (612x792)
    if r.width >= r.height:
        bh = 34.0
        mx, my = 26.0, 22.0
    else:
        bh = 26.0
        mx, my = 24.0, 20.0
    bw = bh * aspect
    # Place at bottom-right (RTL natural author signature corner)
    rect = pymupdf.Rect(r.width - mx - bw, r.height - my - bh, r.width - mx, r.height - my)
    p0.insert_image(rect, stream=pill_bytes, overlay=True)
    # Add tiny invisible metadata text so future audits know the badge is present
    p0.insert_text((rect.x0 + 4, rect.y1 - 4), "by Mark Taslitsky", fontsize=4, render_mode=3)

    tmp = pdf_path + ".tmp"
    doc.save(tmp, deflate=True, garbage=2)
    doc.close()
    os.replace(tmp, pdf_path)
    return True


def main():
    pill_bytes, aspect = make_pill_png(LOGO_PATH)
    targets = sys.argv[1:] if len(sys.argv) > 1 else sorted(
        glob.glob(os.path.join(ROOT, "materials", "*", "presentations", "*.pdf"))
    )
    stamped, skipped = 0, 0
    for f in targets:
        if stamp_pdf(f, pill_bytes, aspect):
            stamped += 1
            print(f"STAMPED {os.path.relpath(f, ROOT)}")
        else:
            skipped += 1
    print(f"DONE: stamped={stamped}, already_had_logo={skipped}, total={len(targets)}")


if __name__ == "__main__":
    main()
