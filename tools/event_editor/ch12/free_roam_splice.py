#!/usr/bin/env python3
"""Add chapter 12's free roam to chapter 3's station file (gs181).

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch11/free_roam_splice.py EOS.nds
    python3 tools/event_editor/ch12/free_roam_splice.py EOS.nds

As chapter 11's splice, for EoS's um14 sector 5 ((15, 4) on: the teams have
set out) and um15's sectors 1 / 2 (the guild's maps) and 5 (Treasure Town)
at (16, 0)-(16, 1) / from (16, 2): free_roam.py's sets ch12a / ch12b /
ch12c; Spinda's Café (g17: um14 sector 5, um15 sector 1) and the Hot Spring
(g18: um14 sector 5, um15 sector 5) as sectors of their own. Chapter 11's
um14 sector 2 stops at (15, 3) (its jumps for (15, 4) on are removed).

Running it again does nothing.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.remove(str(HERE)) if str(HERE) in sys.path else None
sys.path[:0] = [str(HERE.parent / "ch11"), str(HERE.parent), str(HERE.parent / "ch3"), str(HERE.parent / "ch5"),
                str(HERE.parent / "ch6b")]
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
import cafe_spring  # noqa: E402,F401
from importlib import util as _util  # noqa: E402

_spec = _util.spec_from_file_location("ch11_splice", HERE.parent / "ch11" / "free_roam_splice.py")
CH11 = _util.module_from_spec(_spec)
_spec.loader.exec_module(CH11)
S = CH11.S

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
A = [(15, n) for n in range(4, 10)]
B = [(16, 0), (16, 1)]
C = [(16, n) for n in range(2, 10)]
# (group, level, [(um file, sector, scenarios)])
APART = [(17, "P01P04A", [("um14", 5, A), ("um15", 1, B + C)]),
         (18, "P02P01A", [("um14", 5, A), ("um15", 5, B + C)])]


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    s = OUT.read_text()
    # chapter 11's um14 sector 2 ends at (15, 3)
    s = re.sub(r"\n    JUMPIF_SCENE_EQ SCENARIO_MAIN 15 [4-9] \d+   # (?:ch11d|um14 sector 2)[^\n]*", "", s)
    OUT.write_text(s)
    S.splice("ch12a", A, "chapter 12")
    S.splice("ch12b", B, "chapter 12")
    S.splice("ch12c", C, "chapter 12")
    s = OUT.read_text()
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    for g, level, sets in APART:
        for um, sector, scns in sets:
            s = CH11.add_set(s, rom, talk, g, level, sector, scns, um=um)
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[k] = f"    DEBUGINFO line={k + 1}" + (m.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: TODO left {s.count('TODO eos')}")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
