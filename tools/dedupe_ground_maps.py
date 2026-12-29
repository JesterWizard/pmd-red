#!/usr/bin/env python3
"""Keep one copy of each identical ground map file in src/ground_map_files_sky.c.

A duplicate's INCBIN is removed and its src/ground_files_table.c entry points at
the kept symbol, marked `/* alias: PATH */` (the form
tools/check_ground_file_aliases.py verifies at every build: if PATH and the kept
file ever differ, the build fails). Run after adding maps; it is idempotent.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FILES = ROOT / "src" / "ground_map_files_sky.c"
TABLE = ROOT / "src" / "ground_files_table.c"
INCBIN = re.compile(r'^const u8 (gFile\w+)\[\] ALIGNED\(4\) = INCBIN_U8\("([^"]+)"\);$')


def main():
    lines = FILES.read_text().split("\n")
    table = TABLE.read_text()
    # A symbol used anywhere but its table entry stays.
    others = "".join(p.read_text(errors="replace") for d in ("src", "include")
                     for p in (ROOT / d).rglob("*.[ch]") if p not in (FILES, TABLE))
    used = set(re.findall(r"\bgFile\w+", others))
    kept, removed, out, saved = {}, {}, [], 0
    for line in lines:
        m = INCBIN.match(line)
        if m:
            sym, path = m.groups()
            data = (ROOT / path).read_bytes()
            if data in kept and sym not in used and re.search(rf"&{sym}\b", table):
                removed[sym] = (kept[data], path)
                saved += len(data)
                continue
            kept.setdefault(data, sym)
        out.append(line)
    if not removed:
        print("no duplicates")
        return 0
    rows = []
    for line in table.split("\n"):
        hit = [s for s in removed if re.search(rf"&{s}\b", line)]
        if any(re.match(rf"\s*extern const u8 {s}\[\];", line) for s in removed):
            continue
        for sym in hit:
            keep, path = removed[sym]
            line = re.sub(rf"&{sym}\b", f"&{keep}", line) + f" /* alias: {path} */"
        rows.append(line)
    FILES.write_text("\n".join(out))
    TABLE.write_text("\n".join(rows))
    print(f"{len(removed)} duplicate files, {saved} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
