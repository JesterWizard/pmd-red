#!/usr/bin/env python3
"""Add chapter 10b's free roam to chapter 3's station file (gs181).

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch10b/free_roam_splice.py EOS.nds

As chapter 10's splice (tools/event_editor/ch10/free_roam_splice.py), for EoS's
um12 sectors 2 ((13, 1): the day Chatot sends the team to Amp Plains) and 4
(from (13, 2): after a faint in Amp Plains), free_roam.py's sets ch10b_a /
ch10b_b; and Spinda's Café (g17), the Hot Spring (g18) and Sharpedo Bluff (g13):
their um12 sectors as sectors of their own (EoS's um1200 of each map; the
bluff's skips them once its talk flag 23 is set: not on the GBA, the bluff's
folk stay).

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
A, B = [(13, 1)], [(13, n) for n in range(2, 10)]
ALL = [(13, n) for n in range(10)]
# (group, level, [(um12 sector, scenarios)])
APART = [(17, "P01P04A", [(2, ALL)]),
         (18, "P02P01A", [(2, A), (4, B)]),
         (13, "H01P99A", [(2, A), (4, B)])]


def add_set(s, rom, talk, g, level, sector, scns):
    tag = f"um12 sector {sector}"
    a = s.index(f"script g{g}_s0_station ")
    b = s.index("\nend\n", a)
    st = s[a:b]
    if f"# {tag}" in st:
        return s
    rows, scripts = [], []
    for npc, x, y, f, sid in C.ssa_actors(rom, level, "um12.sss", [sector]):
        kind = E.ACTORS.get(npc, (None, f"SKY_LIVES_{npc}"))[1]
        tn = f"g{g}_talk_um12{sid:02d}"
        if f"\nscript {tn} " not in s and tn not in "".join(scripts):
            scripts += [C.talk_script(talk, tn, level, f"um12{sid:02d}", npc), ""]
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


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    S.splice("ch10b_a", A, "chapter 10b")
    S.splice("ch10b_b", B, "chapter 10b")
    s = OUT.read_text()
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    for g, level, sets in APART:
        for sector, scns in sets:
            s = add_set(s, rom, talk, g, level, sector, scns)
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
