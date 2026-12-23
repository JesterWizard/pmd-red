#!/usr/bin/env python3
"""Add the free roam of chapter 17's second half to chapter 3's station file (gs181).

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch17b/free_roam_splice.py EOS.nds

As chapter 17's splice, for EoS's um22 layers: free_roam.py's sets ch17c ((23, 1)) and ch17d
((23, 2)-(23, 4)); Spinda's Café (g17) as a sector of its own. EoS's story triggers go on the
exits and on the beach path (src/data/ground/sky/sky_ch17b_events.h).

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
A, B = [(23, 1)], [(23, 2), (23, 3), (23, 4)]
# (group, level, [(um file, sector, scenarios)])
APART = [(17, "P01P04A", [("um22", 3, B)])]
# script: [(scenario minor, event)] (EoS EVENT_M22_03 .. _09_10)
TRIGGERS = {"g1_exit0": [(1, "SKY_CH17B_LEAVE_EVENT")],
            "g5_cross_exploration": [(2, "SKY_CH17B_DUNGEONS_EVENT"), (3, "SKY_CH17B_ROADS_EVENT")],
            "g5_exit0": [(3, "SKY_CH17B_ROADS_EVENT")],
            "g8_exit0": [(2, "SKY_CH17B_SQUARE_EVENT")],
            "g9_west_sharpedo": [(2, "SKY_CH17B_BLUFF_EVENT")],
            "g6_s0_station": [(3, "SKY_CH17B_BEACH_EVENT")]}


def trigger(s, name, rows):
    """Script `name` runs EoS's event at (23, minor) instead of what it does."""
    a = s.index(f"script {name} ")
    b = s.index("\nend\n", a)
    st = s[a:b]
    if rows[0][1] in st:
        return s
    i = st.index("\n", st.index("    DEBUGINFO")) + 1
    label = max([int(x) for x in re.findall(r"LABEL (\d+)", st)] or [0]) + 1
    jumps = "".join(f"    JUMPIF_SCENE_EQ SCENARIO_MAIN 23 {m} {label + k}\n" for k, (m, _) in enumerate(rows))
    tail = "".join(f"\n  LABEL {label + k}\n    EXECUTE_FUNCTION {ev}\n    HALT" for k, (_, ev) in enumerate(rows))
    return s[:a] + st[:i] + jumps + st[i:] + tail + s[b:]


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    S.splice("ch17c", A, "chapter 17")
    S.splice("ch17d", B, "chapter 17")
    s = OUT.read_text()
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    for g, level, sets in APART:
        for um, sector, scns in sets:
            s = CH11.add_set(s, rom, talk, g, level, sector, scns, um=um)
    for name, rows in TRIGGERS.items():
        s = trigger(s, name, rows)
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
