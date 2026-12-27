import json, os, re

ROOT = r"D:\Development\elecstudy"
HTML_FILES = [
    "index.html",
    "electriclab/index.html",
    "mechalab/index.html",
    "ai-courses/index.html",
    "courses/electricity/index.html",
    "courses/electricity/lesson.html",
    "courses/analog/index.html",
    "courses/analog/lesson.html",
    "courses/digital/index.html",
    "courses/digital/lesson.html",
    "courses/mitug/index.html",
    "courses/mitug/lesson.html",
    "courses/linear-circuits/index.html",
    "courses/linear-circuits/lesson.html",
    "courses/takam/index.html",
    "courses/multisim/index.html",
    "courses/interesting-circuits/index.html",
    "courses/c8051f380/index.html",
    "courses/arduino/index.html",
    "courses/esp32-arduino/index.html",
    "courses/esp32-micropython/index.html",
    "courses/automation/index.html",
    "courses/robotics/index.html",
    "projects/equipment/index.html",
    "projects/equipment/electronics-lab-kit.html",
    "projects/equipment/projects-kit.html",
    "projects/equipment/diy-projects.html",
    "projects/equipment/interesting-modules.html",
    "courses/projects-general/index.html",
    "courses/esp32-cam/index.html",
    "courses/c-language/index.html",
    "courses/scratch/index.html",
    "courses/books/index.html",
    "courses/tools/index.html",
    "courses/links/index.html",
]

errors = []

# 1. CS-001 compliance on all HTML pages
for rel in HTML_FILES:
    fp = os.path.join(ROOT, rel)
    txt = open(fp, encoding="utf-8").read()
    plain = re.sub(r"<[^>]+>", "", txt)
    plain = re.sub(r"\s+", " ", plain)
    required_str = "Copyright © 2026 ElecStudy.org – Electronics Education Taslitski Mark markalex012@gmail.com WhatsApp 050-7612239"
    if required_str not in plain:
        errors.append(f"{rel}: missing exact CS-001 string")
    if 'href="mailto:markalex012@gmail.com"' not in txt:
        errors.append(f"{rel}: missing mailto:markalex012@gmail.com link")
    if 'href="https://wa.me/972507612239"' not in txt:
        errors.append(f"{rel}: missing WhatsApp link")
    if 'class="site-footer" dir="ltr"' not in txt:
        errors.append(f"{rel}: footer missing dir='ltr'")
    if "data-shell-sidebar" not in txt:
        errors.append(f"{rel}: missing reusable sidebar mount")
    if "shared/site-config.js" not in txt or "shared/shell.js" not in txt:
        errors.append(f"{rel}: missing shared shell scripts")

# 2. Homepage DF-001 catalog: ONLY Electricity link active, zero old elecstudy.org links
home = open(os.path.join(ROOT, "index.html"), encoding="utf-8").read()
if "elecstudy.org/wp-content/" in home:
    errors.append("index.html: still hotlinks elecstudy.org/wp-content/")
catalog_match = re.search(r'<nav[^>]+id="catalog"[^>]*>(.*?)</nav>', home, re.S)
if not catalog_match:
    errors.append("index.html: missing #catalog nav")
else:
    cat_links = re.findall(r'<a[^>]+href="([^"]+)"', catalog_match.group(1))
    expected_cat_links = [
        "courses/electricity/#chapters",
        "courses/analog/#chapters",
        "courses/digital/#chapters",
        "courses/mitug/#chapters",
        "courses/linear-circuits/#chapters",
        "courses/takam/#chapters",
        "courses/multisim/#chapters",
        "courses/interesting-circuits/#chapters",
        "courses/c8051f380/#chapters",
        "courses/arduino/#chapters",
        "courses/esp32-arduino/#chapters",
        "courses/esp32-micropython/#chapters",
        "courses/automation/#chapters",
        "courses/robotics/#chapters",
        "projects/equipment/",
        "courses/projects-general/#chapters",
        "courses/esp32-cam/",
        "courses/c-language/#chapters",
        "courses/scratch/#chapters",
        "courses/books/",
        "courses/tools/",
        "courses/links/",
    ]
    if cat_links != expected_cat_links:
        errors.append(f"index.html: #catalog active links mismatch, found {cat_links}")
tiles = []

# 3. Electricity course.json button cleanup
cjson = json.load(open(os.path.join(ROOT, "courses/electricity/course.json"), encoding="utf-8"))
for ch in cjson["chapters"]:
    for it in ch["items"]:
        lbl = it.get("label", "")
        if lbl == "תרגול ממבחנים" and not it.get("url"):
            errors.append(f"Ch{ch['number']}: empty תרגול ממבחנים still present")
        for bad in ("סגנון מייק", "20 שאלות", "30 שאלות"):
            if bad in lbl:
                errors.append(f"Ch{ch['number']}: unwanted label token '{bad}' in '{lbl}'")
        if it.get("kind") == "solution" and re.search(r"\(\d+\)", lbl):
            errors.append(f"Ch{ch['number']}: numeric count in solution label '{lbl}'")
        url = it.get("url", "")
        if url.startswith("../../materials/"):
            local_target = os.path.normpath(os.path.join(ROOT, "courses/electricity", url))
            if not os.path.exists(local_target):
                errors.append(f"Ch{ch['number']}: broken local link {url}")

# 4. Shared files exist
for sf in ("shared/site-config.js", "shared/shell.js"):
    if not os.path.exists(os.path.join(ROOT, sf)):
        errors.append(f"Missing {sf}")

# 5. Equipment kit JSON assets & local image files exist
kit_json_path = os.path.join(ROOT, "projects/equipment/electronics-lab-kit.json")
kit_json = json.load(open(kit_json_path, encoding="utf-8"))
kit_items = [it for cat in kit_json.get("categories", []) for it in cat.get("items", [])]
for it in kit_items:
    img = it.get("image", "")
    if not img:
        errors.append(f"kit item {it.get('id')}: missing image field")
    else:
        img_path = os.path.normpath(os.path.join(ROOT, "projects/equipment", img))
        if not os.path.exists(img_path):
            errors.append(f"kit item {it.get('id')}: broken image {img}")
for k in kit_json.get("starterKits", []):
    img = k.get("image", "")
    if img:
        img_path = os.path.normpath(os.path.join(ROOT, "projects/equipment", img))
        if not os.path.exists(img_path):
            errors.append(f"starter kit {k.get('id')}: broken image {img}")
    url = k.get("url", "")
    if url and not url.startswith("https://www.aliexpress.com/"):
        errors.append(f"starter kit {k.get('id')}: unexpected url {url}")

# 6. Projects kit (projects-kit.html / projects-kit.json) assets & links
pk_path = os.path.join(ROOT, "projects/equipment/projects-kit.json")
pk_json = json.load(open(pk_path, encoding="utf-8"))
pk_items = [it for cat in pk_json.get("categories", []) for it in cat.get("items", [])]
pk_ids = set()
for it in pk_items:
    iid = it.get("id", "")
    if not iid or iid in pk_ids:
        errors.append(f"projects kit item {iid!r}: missing or duplicate id")
    pk_ids.add(iid)
    img = it.get("image", "")
    if not img:
        errors.append(f"projects kit item {iid}: missing image field")
    else:
        img_path = os.path.normpath(os.path.join(ROOT, "projects/equipment", img))
        if not os.path.exists(img_path):
            errors.append(f"projects kit item {iid}: broken image {img}")
    link = it.get("link", "")
    if not link or not link.startswith("https://www.aliexpress.com/"):
        errors.append(f"projects kit item {iid}: unexpected link {link!r}")
pk_html = open(os.path.join(ROOT, "projects/equipment/projects-kit.html"), encoding="utf-8").read()
for tok in ("סגנון מייק", "20 שאלות", "(20)", "מקור:", "שאלת יסוד"):
    if tok in pk_html or tok in json.dumps(pk_json, ensure_ascii=False):
        errors.append(f"projects kit: forbidden token '{tok}'")
if "izzl9pspEt0" not in pk_html:
    errors.append("projects-kit.html: missing source video link")
hub_txt = open(os.path.join(ROOT, "projects/equipment/index.html"), encoding="utf-8").read()
if 'href="projects-kit.html"' not in hub_txt:
    errors.append("projects/equipment/index.html: missing link to projects-kit.html")
if 'href="diy-projects.html"' not in hub_txt:
    errors.append("projects/equipment/index.html: missing link to diy-projects.html")

# 7. DIY projects catalog (diy-projects.html / diy-projects.json)
diy_path = os.path.join(ROOT, "projects/equipment/diy-projects.json")
diy_json = json.load(open(diy_path, encoding="utf-8"))
diy_items = [it for cat in diy_json.get("categories", []) for it in cat.get("items", [])]
diy_ids = set()
for it in diy_items:
    iid = it.get("id", "")
    if not iid or iid in diy_ids:
        errors.append(f"diy project {iid!r}: missing or duplicate id")
    diy_ids.add(iid)
    img = it.get("image", "")
    if not img:
        errors.append(f"diy project {iid}: missing image field")
    else:
        img_path = os.path.normpath(os.path.join(ROOT, "projects/equipment", img))
        if not os.path.exists(img_path):
            errors.append(f"diy project {iid}: broken image {img}")
    link = it.get("link", "")
    if not link or not link.startswith("https://he.aliexpress.com/item/"):
        errors.append(f"diy project {iid}: unexpected link {link!r}")
diy_html = open(os.path.join(ROOT, "projects/equipment/diy-projects.html"), encoding="utf-8").read()
for tok in ("סגנון מייק", "20 שאלות", "(20)", "מקור:", "שאלת יסוד"):
    if tok in diy_html or tok in json.dumps(diy_json, ensure_ascii=False):
        errors.append(f"diy projects: forbidden token '{tok}'")
if "פרויקטים שלמים להרכבה עצמית" not in diy_html:
    errors.append("diy-projects.html: missing required heading")
for q in diy_json.get("quickSearch", []):
    if not q.get("url", "").startswith("https://www.aliexpress.com/"):
        errors.append(f"diy quickSearch: unexpected url {q.get('url')!r}")

# 8. Interesting modules catalog (interesting-modules.html / interesting-modules.json)
mod_path = os.path.join(ROOT, "projects/equipment/interesting-modules.json")
mod_json = json.load(open(mod_path, encoding="utf-8"))
mod_items = [it for cat in mod_json.get("categories", []) for it in cat.get("items", [])]
mod_ids = set()
for it in mod_items:
    iid = it.get("id", "")
    if not iid or iid in mod_ids:
        errors.append(f"module {iid!r}: missing or duplicate id")
    mod_ids.add(iid)
    img = it.get("image", "")
    if img:
        img_path = os.path.normpath(os.path.join(ROOT, "projects/equipment", img))
        if not os.path.exists(img_path):
            errors.append(f"module {iid}: broken image {img}")
    link = it.get("link", "")
    if not link or not (link.startswith("https://he.aliexpress.com/item/") or link.startswith("https://www.aliexpress.com/wholesale?")):
        errors.append(f"module {iid}: unexpected link {link!r}")
mod_html = open(os.path.join(ROOT, "projects/equipment/interesting-modules.html"), encoding="utf-8").read()
for tok in ("סגנון מייק", "20 שאלות", "(20)", "מקור:", "שאלת יסוד"):
    if tok in mod_html or tok in json.dumps(mod_json, ensure_ascii=False):
        errors.append(f"modules: forbidden token '{tok}'")
if "מודולים מעניינים לפרויקטים" not in mod_html:
    errors.append("interesting-modules.html: missing required heading")
if 'href="interesting-modules.html"' not in hub_txt:
    errors.append("projects/equipment/index.html: missing link to interesting-modules.html")
for q in mod_json.get("quickSearch", []):
    if not q.get("url", "").startswith("https://www.aliexpress.com/"):
        errors.append(f"modules quickSearch: unexpected url {q.get('url')!r}")
print(f"PHASE 1 CHECK: {len(HTML_FILES)} HTML pages, {len(kit_items)} kit items, {len(kit_json.get('starterKits', []))} starter kits, {len(pk_items)} project kit items, {len(diy_items)} diy projects, {len(mod_items)} modules, {len(cjson['chapters'])} chapters audited -> {len(errors)} errors")
for e in errors:
    print("FAIL:", e)
assert not errors, "Phase 1 verification failed!"
print("ALL PHASE 1 CHECKS PASSED!")
