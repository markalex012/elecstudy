# -*- coding: utf-8 -*-
import os, sys, io, collections
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8")
A = r"D:\Development\www.elecstudy.org\Microcontrollers"
SKIP_EXT = {".c", ".h", ".ino", ".py", ".uvproj", ".uvopt", ".uvgui", ".mp4", ".marka", ".user"}
for m in ["Arduino", "ESP32_ArduinoIDE", "ESP32_uPython", "C8051F380"]:
    base = os.path.join(A, m)
    print("=" * 12, m)
    top = sorted([f for f in os.listdir(base) if os.path.isfile(os.path.join(base, f)) and not f.lower().endswith(".mp4")])
    print("TOP:", ", ".join(top))
    for d in sorted(os.listdir(base)):
        dp = os.path.join(base, d)
        if not os.path.isdir(dp): continue
        subs = []
        for f in sorted(os.listdir(dp)):
            fp = os.path.join(dp, f)
            if os.path.isfile(fp):
                ext = os.path.splitext(f)[1].lower()
                if ext not in SKIP_EXT and f != "README.md" and "AUDIT" not in f:
                    subs.append(f)
            elif os.path.isdir(fp):
                inner = [x for x in os.listdir(fp) if not x.startswith(".")]
                exts = collections.Counter(os.path.splitext(x)[1].lower() for x in inner)
                docs = [x for x in inner if os.path.splitext(x)[1].lower() in (".pdf", ".docx", ".rar", ".zip", ".txt", ".md", ".xlsx")]
                desc = ",".join(f"{k or 'noext'}:{v}" for k, v in sorted(exts.items()))
                subs.append(f"[{f}: {desc}" + (f" docs={docs}" if docs else "") + "]")
        print(f"  {d}: {' ; '.join(subs)}")
