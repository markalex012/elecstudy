"""Copy Microcontrollers material folders from the old site archive into the new repo.

Skips videos (.mp4), personal Keil UI state (*.uvgui.*), audit/index markdown files (PII / duplicates),
and the 192 MB Ch00_Files.rar that exceeds GitHub's 100 MB file limit.
Copies the 25 non-video WordPress-only C8051F380 documents into wpdl/.
"""
import os
import shutil
import sys

SRC = r"D:\Development\www.elecstudy.org\Microcontrollers"
DST = r"D:\Development\elecstudy\materials\mcu"
WPDL = r"C:\Users\marka\.gemini\antigravity\brain\434724b4-e8d6-4afa-b63f-d94aa3ffd382\scratch\wpdl\c8051f380-silicon-labs"

MAP = {
    "Arduino": "arduino",
    "C8051F380": "c8051f380-silicon-labs",
    "ESP32_ArduinoIDE": "esp32-arduino-ide",
    "ESP32_uPython": "esp32-upython",
}

SKIP_EXT = {".mp4"}
SKIP_NAMES = {"Ch00_Files.rar"}


def skip(name):
    low = name.lower()
    if low.endswith(".uvgui.marka") or low.endswith(".uvgui.user"):
        return True
    if name == "desktop.ini" or name.startswith("._"):
        return True
    ext = os.path.splitext(low)[1]
    if ext in SKIP_EXT:
        return True
    if name in SKIP_NAMES:
        return True
    if name.startswith("00_") and name.endswith("_Course_Index.md"):
        return True
    if name.endswith("_AUDIT.md"):
        return True
    return False


def copy_tree(src_root, dst_root):
    n = 0
    size = 0
    for dirpath, dirnames, filenames in os.walk(src_root):
        rel_dir = os.path.relpath(dirpath, src_root)
        dirnames[:] = sorted(d for d in dirnames if not skip(d))
        for fn in sorted(filenames):
            if skip(fn):
                continue
            sp = os.path.join(dirpath, fn)
            dp = os.path.normpath(os.path.join(dst_root, rel_dir, fn))
            os.makedirs(os.path.dirname(dp), exist_ok=True)
            shutil.copy2(sp, dp)
            n += 1
            size += os.path.getsize(sp)
    return n, size


total = 0
tot_size = 0
for src_name, dst_name in MAP.items():
    s = os.path.join(SRC, src_name)
    d = os.path.join(DST, dst_name)
    if os.path.isdir(d):
        shutil.rmtree(d)
    n, size = copy_tree(s, d)
    total += n
    tot_size += size
    print(f"{src_name:18s} -> materials/mcu/{dst_name}: {n} files, {size/1024/1024:.2f} MB")

# WordPress-only C8051F380 docs (25 docs + archives, no video, no 192 MB Ch00_Files.rar)
wp_dst = os.path.join(DST, "c8051f380-silicon-labs", "wpdl")
if os.path.isdir(wp_dst):
    shutil.rmtree(wp_dst)
wn = 0
wsize = 0
for fn in sorted(os.listdir(WPDL)):
    sp = os.path.join(WPDL, fn)
    if not os.path.isfile(sp):
        continue
    if skip(fn):
        continue
    if os.path.getsize(sp) > 50 * 1024 * 1024:
        print("SKIP too big:", fn)
        continue
    os.makedirs(wp_dst, exist_ok=True)
    shutil.copy2(sp, os.path.join(wp_dst, fn))
    wn += 1
    wsize += os.path.getsize(sp)
print(f"wpdl (C8051F380 WP-only): {wn} files, {wsize/1024/1024:.2f} MB")
total += wn
tot_size += wsize
print(f"TOTAL: {total} files, {tot_size/1024/1024:.2f} MB")
