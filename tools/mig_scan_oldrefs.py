import sys, json, os, re
sys.stdout.reconfigure(encoding="utf-8")
R = r"D:\Development\elecstudy"
pat = re.compile(r'elecstudy\.org')
hits = []
for base in ["courses","projects","materials","shared","assets","electriclab","mechalab","ai-courses"]:
    for dp, dn, fn in os.walk(os.path.join(R, base)):
        for f in fn:
            if not f.lower().endswith((".html",".json",".js",".css",".svg",".txt",".md")): continue
            p = os.path.join(dp, f)
            rel = os.path.relpath(p, R)
            if rel in ("shared/site-config.js",): continue
            try: t = open(p, encoding="utf-8", errors="replace").read()
            except Exception as e: continue
            for i, line in enumerate(t.splitlines(), 1):
                if "elecstudy.org" in line:
                    hits.append((rel, i, line.strip()[:220]))
for h in hits: print(f"{h[0]}:{h[1]}: {h[2]}")
print("TOTAL", len(hits))
