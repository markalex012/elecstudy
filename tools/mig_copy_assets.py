"""Copy legacy ElecStudy.org materials/assets into the new static repo."""
import json
import os
import shutil

S = r"C:\Users\marka\.gemini\antigravity\brain\434724b4-e8d6-4afa-b63f-d94aa3ffd382\scratch"
A = r"D:\Development\www.elecstudy.org"
R = r"D:\Development\elecstudy"


def ensure_dir(p):
    os.makedirs(p, exist_ok=True)


def copy_file(src, dst):
    ensure_dir(os.path.dirname(dst))
    shutil.copy2(src, dst)


def copy_dir(src, dst, skip_suffix=None):
    ensure_dir(dst)
    n = 0
    for name in sorted(os.listdir(src)):
        sp = os.path.join(src, name)
        if not os.path.isfile(sp):
            continue
        if skip_suffix and skip_suffix(name):
            continue
        shutil.copy2(sp, os.path.join(dst, name))
        n += 1
    return n


def main():
    counts = {}

    # 1. takam presentations
    counts["takam/presentations"] = copy_dir(os.path.join(S, "wpdl", "takam"), os.path.join(R, "materials", "takam", "presentations"))

    # 2. scratch docs
    counts["scratch/docs"] = copy_dir(os.path.join(S, "wpdl", "scratch-2"), os.path.join(R, "materials", "scratch", "docs"))

    # 3. interesting circuits
    ic = os.path.join(R, "materials", "interesting-circuits")
    copy_file(os.path.join(S, "wpdl", "interesting-circuits", "Flasher.pdf"), os.path.join(ic, "Flasher.pdf"))
    copy_file(os.path.join(A, "מעגלים מעניינים", "Flasher.docx"), os.path.join(ic, "Flasher.docx"))
    counts["interesting-circuits"] = 2

    # 4. projects-general
    pg = os.path.join(R, "materials", "projects-general")
    copy_file(os.path.join(S, "wpdl", "projects-general", "Proteus.rar"), os.path.join(pg, "Proteus.rar"))
    copy_file(os.path.join(A, "MindMap.xlsx"), os.path.join(pg, "MindMap.xlsx"))
    copy_file(os.path.join(A, "רכיבים_לפרויקטים", "מה_מקבלים_בקניה.docx"), os.path.join(pg, "מה_מקבלים_בקניה.docx"))
    ensure_dir(pg)
    shutil.make_archive(os.path.join(pg, "proteus-libs"), "zip", os.path.join(A, "Proteus"))
    counts["projects-general/proteus-libs.zip"] = 1

    # 5. multisim
    ms = os.path.join(R, "materials", "multisim")
    counts["multisim"] = copy_dir(os.path.join(S, "wpdl", "multisim"), ms)
    counts["multisim/diodes-extra"] = copy_dir(
        os.path.join(A, "MultiSim", "Diodes"),
        os.path.join(ms, "diodes-extra"),
        skip_suffix=lambda n: "Security copy" in n,
    )
    counts["multisim/linear-extra"] = copy_dir(os.path.join(A, "מעגלים_ליניאריים"), os.path.join(ms, "linear-extra"))

    # 6. automation + robotics (PDFs and thumbs)
    for group in ("automation", "robotics"):
        idx = json.load(open(os.path.join(S, "assets_dl", "proj_imgs", group, "_index.json"), encoding="utf-8"))
        docs_dst = os.path.join(R, "materials", group, "docs")
        img_dst = os.path.join(R, "assets", "projects", group)
        ensure_dir(docs_dst)
        ensure_dir(img_dst)
        pn = 0
        inn = 0
        for row in idx:
            src_pdf = os.path.join(S, "wpdl", group, row["pdf_name"])
            if os.path.isfile(src_pdf):
                shutil.copy2(src_pdf, os.path.join(docs_dst, row["pdf_name"]))
                pn += 1
            src_img = os.path.join(S, "assets_dl", "proj_imgs", group, row["img_name"])
            if os.path.isfile(src_img):
                shutil.copy2(src_img, os.path.join(img_dst, row["img_name"]))
                inn += 1
        counts[group + "/pdfs"] = pn
        counts[group + "/thumbs"] = inn

    # 7. books
    counts["books/covers"] = copy_dir(os.path.join(S, "wpdl", "book_covers"), os.path.join(R, "assets", "books"))
    counts["books/pdfs"] = copy_dir(os.path.join(S, "wpdl", "my_books"), os.path.join(R, "materials", "books"))

    # 8. tools assets (JS/CSS + transistor images)
    ta = os.path.join(R, "assets", "tools")
    ensure_dir(ta)
    copy_file(os.path.join(S, "assets_dl", "resistor-calculator.css"), os.path.join(ta, "resistor-calculator.css"))
    copy_file(os.path.join(S, "assets_dl", "resistor-calculator.js"), os.path.join(ta, "resistor-calculator.js"))
    copy_file(os.path.join(S, "assets_dl", "configurator.css"), os.path.join(ta, "configurator.css"))
    cfg_src = open(os.path.join(S, "assets_dl", "configurator.js"), encoding="utf-8").read()
    cfg_src = cfg_src.replace("WordPress configurator", "C8051F380 configurator")
    open(os.path.join(ta, "configurator.js"), "w", encoding="utf-8").write(cfg_src)
    copy_file(os.path.join(S, "assets_dl", "basic-crossbar.js"), os.path.join(ta, "basic-crossbar.js"))
    counts["tools/js-css"] = 5
    counts["tools/transistor"] = copy_dir(os.path.join(S, "assets_dl", "transistor"), os.path.join(ta, "transistor"))

    for k in sorted(counts):
        print(f"  {k}: {counts[k]}")


if __name__ == "__main__":
    main()
