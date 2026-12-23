#!/usr/bin/env python3
"""Add chapter 17's free roam to chapter 3's station file (gs181).

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch17/free_roam_splice.py EOS.nds

As chapter 13's splice, for EoS's um21 layers: free_roam.py's sets ch17a ((22, 1)-(22, 2)) and
ch17b ((22, 3)); Spinda's Café (g17) and the Hot Spring (g18) as sectors of their own, where
Torkoal's talk goes on to EoS EVENT_M21_06 (SKY_CH17_SPRING_EVENT).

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
A, B = [(22, 1), (22, 2)], [(22, 3)]
# (group, level, [(um file, sector, scenarios)])
APART = [(17, "P01P04A", [("um21", 2, A + B)]),
         (18, "P02P01A", [("um21", 8, A + B)])]


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    S.splice("ch17a", A, "chapter 17")
    S.splice("ch17b", B, "chapter 17")
    s = OUT.read_text()
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    for g, level, sets in APART:
        for um, sector, scns in sets:
            s = CH11.add_set(s, rom, talk, g, level, sector, scns, um=um)
    # Torkoal at (22, 2)-(22, 3): EoS's forever-loop on EVENT_M21_06 (the event never returns)
    loop = ("    # TODO eos: supervision_ExecuteCommon(CORO_EVENT_M21_06);\n    WAIT 1   # (a forever loop)\n"
            "    JUMP_LABEL 3\n")
    if loop in s:
        s = s.replace("  LABEL 3\n" + loop, "    EXECUTE_FUNCTION SKY_CH17_SPRING_EVENT   # EoS EVENT_M21_06\n    HALT\n")
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            # (a script line is an s16: this file is longer)
            lines[k] = f"    DEBUGINFO line={k % 32767 + 1}" + (m.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: TODO left {s.count('TODO eos')}")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
