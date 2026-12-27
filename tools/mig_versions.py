# -*- coding: utf-8 -*-
import os, re, sys, io
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8")
R = r"D:\Development\elecstudy"
for dp, dn, fn in os.walk(R):
    if ".git" in dp: continue
    for f in fn:
        if not f.endswith(".html"): continue
        p = os.path.join(dp, f)
        rel = os.path.relpath(p, R)
        t = open(p, encoding="utf-8").read()
        found = {k: re.findall(rf'{k}\?v=\d+', t) for k in ["style.css", "course.css", "course.js", "lesson.js", "site-config.js", "shell.js", "lesson.css"]}
        dc = re.findall(r'data-course="([^"]+)"', t)
        found = {k: v for k, v in found.items() if v}
        print(rel, dc, found)
