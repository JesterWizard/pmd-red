#!/usr/bin/env python3
"""Dugtrio at Sharpedo Bluff in chapters 5-7 (and Diglett beside him at (8, 1)
and (8, 2)), with EoS's own lines.

    python3 tools/event_editor/ch6b/bluff_talk.py EOS.nds

gs181's Sharpedo Bluff group (g13 in events/sky/scenes/sky_d02p02_scenes.scene)
is made by hand; this adds sectors 14-18 and their talk scripts (EoS H01P99A
um0501, um0601, um0602, um0703 for Dugtrio, um0701 for Diglett; the talk
scripts follow EoS's own branch for each scenario) and points the group's
scenario jumps at them: (6, x) um05 sector 7, (7, 2)-(7, 5) um06 sector 3,
(7, 6) um06 sector 5, (8, 1)-(8, 3) um07 sector 10 and Diglett (sector 11: his
father calls him out to the sea), (8, 4) on um07 sector 6 (EoS um0700's
choices). Running it again does nothing.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE.parent / "ch3"))
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
sys.path.insert(0, str(HERE.parent / "ch5"))
import free_roam_splice as S  # noqa: E402

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
DUG = "actor kind=SKY_LIVES_DUGTRIO facing=WEST x=22 y=16.5 script=ch3_stand"
DIG = "actor kind=SKY_LIVES_DIGLETT facing=WEST x=22 y=18.5 script=ch3_stand"
# sector: (scenarios, [(actor row, EoS talk script)])
SECTORS = {
    14: ([(6, n) for n in range(7)], [(DUG, "um0501")]),
    15: ([(7, n) for n in range(2, 6)], [(DUG, "um0601")]),
    16: ([(7, 6)], [(DUG, "um0602")]),
    17: ([(8, n) for n in range(4, 10)], [(DUG, "um0703")]),
    18: ([(8, 1), (8, 2), (8, 3)], [(DUG, "um0702"), (DIG, "um0701")]),
}


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    s = OUT.read_text()
    if "g13_s14_lives" in s:
        print("already there")
        return
    talk = F.Talk(E.Rom(sys.argv[1]))
    scripts, actors, jumps, labels = [], [], [], []
    done = set()
    for sec, (scns, rows) in SECTORS.items():
        lines = [f"actors g13_s{sec}_lives"]
        for row, src in rows:
            name = f"g13_talk_{src}"
            npc = "NPC_DIGUDA" if "DIGLETT" in row else "NPC_DAGUTORIO"
            if name not in done:
                # the generator's labels (900 and up) as 0, 1, ... (a label is a byte)
                scripts += [S.renumber("\n".join(talk.script(name, "H01P99A", src, npc)))] + [""]
                done.add(name)
            lines.append(f"    {row} script2={name}   # EoS {npc} ({src})")
        actors += lines + ["end", ""]
        lab = 20 + sec
        jumps += [f"    JUMPIF_SCENE_EQ SCENARIO_MAIN {a} {b} {lab}   # Dugtrio's lines (EoS {rows[0][1]})" for a, b in scns]
        labels += [f"  LABEL {lab}", f"    SELECT_LIVES group=-1 sector={sec}", "    JUMP_LABEL 2"]
    # the group's station: the new jumps before the old ones, the labels before LABEL 2
    hdr = re.search(r"^script g13_s0_station .*$", s, re.M)
    a = hdr.start()
    b = s.index("\nend\n", a)
    st = s[a:b]
    first = st.index("    JUMPIF_SCENE_EQ SCENARIO_MAIN")
    st = st[:first] + "\n".join(jumps) + "\n" + st[first:]
    i = st.index("  LABEL 2\n")
    st = st[:i] + "\n".join(labels) + "\n" + st[i:]
    s = s[:a] + st + s[b:]
    # the sectors and actors
    sa = s.index("sectors g13\n")
    sb = s.index("\nend\n", sa)
    s = s[:sb] + "".join(f"\n    sector actors=g13_s{sec}_lives" for sec in SECTORS) + s[sb:]
    anchor = s.index("\nstations\n")
    s = s[:anchor] + "\n" + "\n".join(scripts + actors) + s[anchor:]
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[k] = f"    DEBUGINFO line={k + 1}" + (m.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: sectors 14-18, {len(done)} talk scripts")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
