#!/usr/bin/env python3
"""Add chapter 10's free roam to chapter 3's station file (gs181).

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch10/free_roam_splice.py EOS.nds

As chapter 5's splice (tools/event_editor/ch5/free_roam_splice.py), for EoS's
um11 sectors 2 ((12, 1)-(12, 2)), 4 ((12, 3)) and 5 (from (12, 4): Dusknoir
in town), free_roam.py's sets ch10a / ch10b / ch10c; and:

  * Spinda's Café (g17), the Hot Spring (g18) and Sharpedo Bluff (g13), whose
    groups are made apart (ch6b/cafe_spring.py, ch6b/bluff_talk.py): their um11
    sectors as sectors of their own (EoS's um1100 of each map);
  * EVENT_M11_05 (EoS T01P01A enter02, H01P99A enter01: on the way to
    Treasure Town's west side at (12, 3)): the square's west exit and the
    bluff's way back run SKY_CH10_TOWN_EVENT.

Running it again does nothing.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.remove(str(HERE)) if str(HERE) in sys.path else None   # this file's name is ch5's module's
sys.path[:0] = [str(HERE.parent), str(HERE.parent / "ch3"), str(HERE.parent / "ch5"), str(HERE.parent / "ch6b")]
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
import free_roam_splice as S  # noqa: E402  (ch5's)
import cafe_spring as C  # noqa: E402

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
A, B, CC = [(12, 1), (12, 2)], [(12, 3)], [(12, n) for n in range(4, 10)]
ALL = [(12, n) for n in range(10)]
# (group, level, [(um11 sector, scenarios)])
APART = [(17, "P01P04A", [(2, ALL)]),
         (18, "P02P01A", [(2, A), (4, B), (5, CC)]),
         (13, "H01P99A", [(2, A), (5, CC)])]
TOWN = "    EXECUTE_FUNCTION SKY_CH10_TOWN_EVENT   # EoS EVENT_M11_05 (T01P01A enter02 / H01P99A enter01 at (12, 3))\n"


def add_set(s, rom, talk, g, level, sector, scns):
    tag = f"um11 sector {sector}"
    a = s.index(f"script g{g}_s0_station ")
    b = s.index("\nend\n", a)
    st = s[a:b]
    if f"# {tag}" in st:
        return s
    rows, scripts = [], []
    for npc, x, y, f, sid in C.ssa_actors(rom, level, "um11.sss", [sector]):
        kind = E.ACTORS.get(npc, (None, f"SKY_LIVES_{npc}"))[1]
        tn = f"g{g}_talk_um11{sid:02d}"
        if f"\nscript {tn} " not in s and tn not in "".join(scripts):
            scripts += [C.talk_script(talk, tn, level, f"um11{sid:02d}", npc), ""]
        rows.append(f"    actor kind={kind} facing={f} x={C.num(x)} y={C.num(y)} script=ch3_stand script2={tn}   # EoS {npc}")
    if not rows:
        return s
    done = int(re.search(r"  LABEL (\d+)\n    SELECT_LIVES group=-1 sector=10\n", st).group(1))
    label = max(int(x) for x in re.findall(r"LABEL (\d+)", st)) + 1
    sa = s.index(f"sectors g{g}\n")
    sb = s.index("\nend\n", sa)
    nsec = s[sa:sb].count("\n    sector")
    last = list(re.finditer(r"^    JUMPIF_SCENE_EQ SCENARIO_MAIN .*$", st, re.M))[-1]
    st = st[:last.end()] + "".join(f"\n    JUMPIF_SCENE_EQ SCENARIO_MAIN {x} {y} {label}   # {tag}" for x, y in scns) + st[last.end():]
    i = st.index(f"  LABEL {done}\n    SELECT_LIVES group=-1 sector=10\n")
    st = st[:i] + f"  LABEL {label}\n    SELECT_LIVES group=-1 sector={nsec}   # {tag}\n    JUMP_LABEL {done}\n" + st[i:]
    s = s[:a] + st + s[b:]
    sa = s.index(f"sectors g{g}\n")
    sb = s.index("\nend\n", sa)
    s = s[:sb] + f"\n    sector actors=g{g}_s{nsec}_lives" + s[sb:]
    anchor = s.index("\nstations\n")
    return s[:anchor] + "\n" + "\n".join(scripts + [f"actors g{g}_s{nsec}_lives"] + rows + ["end", ""]) + s[anchor:]


def town_trigger(s, name):
    a = s.index(f"script {name} ")
    b = s.index("\nend\n", a)
    st = s[a:b]
    if "SKY_CH10_TOWN_EVENT" in st:
        return s
    i = st.index("\n", st.index("    DEBUGINFO")) + 1
    st = st[:i] + "    JUMPIF_SCENE_EQ SCENARIO_MAIN 12 3 90\n" + st[i:] + "\n  LABEL 90\n" + TOWN + "    HALT"
    return s[:a] + st + s[b:]


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    S.splice("ch10a", A, "chapter 10")
    S.splice("ch10b", B, "chapter 10")
    S.splice("ch10c", CC, "chapter 10")
    s = OUT.read_text()
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    for g, level, sets in APART:
        for sector, scns in sets:
            s = add_set(s, rom, talk, g, level, sector, scns)
    s = town_trigger(s, "g8_exit1")    # the square's west exit (EoS T01P01A enter02)
    s = town_trigger(s, "g13_exit0")   # Sharpedo Bluff's way back (EoS H01P99A enter01)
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
