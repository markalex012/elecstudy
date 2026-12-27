"""Shared HTML template helpers for migrated ElecStudy pages (course.js pages and static pages)."""
import html
import json


def esc(s):
    return html.escape(str(s or ""), quote=True)


HOMEPAGE_LOADING = "טוען את קטלוג הקורס…"


def course_page(
    *,
    slug,
    title,
    meta_desc,
    hero_img,
    hero_alt,
    hero_h1,
    version=1,
    lessons=False,
    banner_v=2,
):
    """Render an index.html that mounts course.js with course.json."""
    lessons_attr = ' data-lessons="lessons.json"' if lessons else ""
    alt = hero_alt if hero_alt.endswith("ElecStudy") else f"{hero_alt} — ElecStudy"
    return f"""<!doctype html>
<html lang="he" dir="rtl">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="description" content="{esc(meta_desc)}">
<title>{esc(title)} | ElecStudy</title>
<link rel="icon" href="../../Icon.jpg">
<link rel="stylesheet" href="../../style.css?v=14">
<link rel="stylesheet" href="../../course.css?v=13">
</head>
<body>
<a class="skip" href="#course-root">לתוכן הקורס</a>
<div class="layout">
<main>
<header class="hero hero-banner">
<h1 class="sr-only">{esc(hero_h1)}</h1>
<img class="hero-banner-img" src="../../assets/banners/{esc(hero_img)}" alt="{esc(alt)}">
</header>
<div class="course-shell" id="course-root" data-course="course.json?v={version}"{lessons_attr}>
<div class="course-loading">{HOMEPAGE_LOADING}</div>
</div>
</main>
<aside aria-label="אתרים נוספים" data-shell-sidebar data-base-path="../../"></aside>
</div>
<footer class="site-footer" dir="ltr" lang="en" role="contentinfo">
<p class="site-footer-text">Copyright © 2026 ElecStudy.org – Electronics Education Taslitski Mark <a href="mailto:markalex012@gmail.com">markalex012@gmail.com</a> <a href="https://wa.me/972507612239" target="_blank" rel="noopener">WhatsApp 050-7612239</a></p>
</footer>
<script src="../../shared/site-config.js?v=5" defer></script>
<script src="../../shared/shell.js?v=6" defer></script>
<script src="../../course.js?v=17" defer></script>
</body>
</html>
"""


def static_page(
    *,
    title,
    meta_desc,
    hero_img,
    hero_alt,
    hero_h1,
    root_id,
    skip_label,
    crumbs,
    head_html,
    body_html,
    styles="",
    scripts="",
    extra_head="",
):
    """Render a static course page that follows DF-001 shell + CS-001 footer conventions."""
    crumb_parts = [
        '<a href="../../index.html">ראשי</a>',
        '<span aria-hidden="true">/</span>',
    ]
    for i, (label, href) in enumerate(crumbs):
        if i == len(crumbs) - 1:
            crumb_parts.append(f'<span aria-current="page">{esc(label)}</span>')
        elif href:
            crumb_parts.append(f'<a href="{esc(href)}">{esc(label)}</a>')
            crumb_parts.append('<span aria-hidden="true">/</span>')
        else:
            crumb_parts.append(f"<span>{esc(label)}</span>")
            crumb_parts.append('<span aria-hidden="true">/</span>')
    crumbs_html = "\n    ".join(crumb_parts)
    style_block = f"<style>\n{styles}\n</style>\n" if styles else ""
    script_block = scripts or ""
    extra = f"{extra_head}\n" if extra_head else ""
    alt = hero_alt if hero_alt.endswith("ElecStudy") else f"{hero_alt} — ElecStudy"
    return f"""<!doctype html>
<html lang="he" dir="rtl">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="description" content="{esc(meta_desc)}">
<title>{esc(title)} | ElecStudy</title>
<link rel="icon" href="../../Icon.jpg">
<link rel="stylesheet" href="../../style.css?v=14">
<link rel="stylesheet" href="../../course.css?v=13">
{extra}{style_block}</head>
<body>
<a class="skip" href="#{esc(root_id)}">{esc(skip_label)}</a>
<div class="layout">
<main>
<header class="hero hero-banner">
<h1 class="sr-only">{esc(hero_h1)}</h1>
<img class="hero-banner-img" src="../../assets/banners/{esc(hero_img)}" alt="{esc(alt)}">
</header>

<div class="course-shell" id="{esc(root_id)}">
  <nav class="breadcrumbs" aria-label="פירורי לחם">
    {crumbs_html}
  </nav>
{head_html}
{body_html}
</div>
</main>
<aside aria-label="אתרים נוספים" data-shell-sidebar data-base-path="../../"></aside>
</div>
<footer class="site-footer" dir="ltr" lang="en" role="contentinfo">
<p class="site-footer-text">Copyright © 2026 ElecStudy.org – Electronics Education Taslitski Mark <a href="mailto:markalex012@gmail.com">markalex012@gmail.com</a> <a href="https://wa.me/972507612239" target="_blank" rel="noopener">WhatsApp 050-7612239</a></p>
</footer>
<script src="../../shared/site-config.js?v=5" defer></script>
<script src="../../shared/shell.js?v=6" defer></script>
{script_block}
</body>
</html>
"""


def write(path, text):
    import os
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def write_json(path, data):
    write(path, json.dumps(data, ensure_ascii=False, indent=2) + "\n")
