# -*- coding: utf-8 -*-
import os, sys, io
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8")
R = r"D:\Development\elecstudy"
reps = [
    ("course.css?v=12", "course.css?v=13"),
    ("course.css?v=11", "course.css?v=13"),
    ("course.js?v=15", "course.js?v=16"),
    ("course.js?v=16", "course.js?v=17"),
    ("style.css?v=13", "style.css?v=14"),
]
for dp, dn, fn in os.walk(R):
    if ".git" in dp: continue
    for f in fn:
        if not f.endswith(".html"): continue
        p = os.path.join(dp, f)
        t = open(p, encoding="utf-8").read()
        o = t
        for a, b in reps:
            t = t.replace(a, b)
        if t != o:
            open(p, "w", encoding="utf-8", newline="\n").write(t)
            print("bumped", os.path.relpath(p, R))
