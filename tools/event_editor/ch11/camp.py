#!/usr/bin/env python3
"""Chapter 11's free roam (gs181): Quicksand Pit's rest stop (EoS D15P21A).

    python3 tools/event_editor/ch11/camp.py EOS.nds

Adds group 74 (MAP_SKY_QUICKSAND_REST_STOP_CH3) to
events/sky/scenes/sky_d02p02_scenes.scene and the hub's dispatch to it, as
chapter 10b's rest stop (ch10b/camp.py; EoS's D15P21A enter.sse is D10P21A's
layer for layer, and its map D10P21A's files). Nobody else is there in EoS:

  * the way on (enter01 -> EVENT_M14_05): SKY_QUICKSAND_WAY_ON_EVENT;
  * the rest stop's rock (OBJECT002, enter02: "Save");
  * entries 1 (after a scene) and 2 (Continue, by the rock).

Running it again makes the group again. Run after ch9/camps.py and ch10b/camp.py.
"""
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path[:0] = [str(HERE.parent / "ch9")]
import camps as C  # noqa: E402  (ch9's: imports eos_import, ch3's free_roam, ch5's splice)

E, F = C.E, C.F
# the talk scripts specialise EoS's branches for chapter 11's M14 scenario
F.SCN[:] = [sc for sc in F.SCN if sc[0] < 11] + [(15, n) for n in range(10)]
CAMP = dict(group=74, name="quicksand rest stop", map="SKY_QUICKSAND_REST_STOP_CH3", level="D15P21A",
            bgm="SKY_QUICKSAND_PIT", event="SKY_QUICKSAND_WAY_ON_EVENT", trigger=(24, 11, 9, 4),
            rock=(29.5, 29), rock_src="enter02",
            links={1: ((30.5, 33.5, "SOUTH"), (26.5, 33.5, "SOUTH")),
                   2: ((30.5, 35.5, "SOUTH"), (26.5, 35.5, "SOUTH"))},
            objects=[])
LABEL = 24   # the hub's dispatch label (ch9's are 21, 22, ch10b's 23)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    out = C.OUT
    s = out.read_text()
    talk = F.Talk(E.Rom(sys.argv[1]))
    c = CAMP
    s = C.remove(s, c)
    s = s.replace(f"    COND_EQUAL MAP_{c['map']} {LABEL}\n", "")
    s = s.replace(f"  LABEL {LABEL}\n    JUMP_STATION {c['group']} 0   # {c['name']}\n", "")
    body, sectors = C.build(talk, c)
    anchor = s.index("\nstations\n")
    s = s[:anchor] + "\n" + body + s[anchor:]
    a = s.index("\nstations\n")
    b = s.index("\nend\n", a)
    s = s[:b] + f"\n    g{c['group']}_s0_station" + s[b:]
    a = s.index("\ngroups\n")
    s = s[:a] + "\n" + sectors + s[a:]
    a = s.index("\ngroups\n")
    b = s.index("\nend", a + 1)
    s = s[:b] + f"\n    g{c['group']}" + s[b:]
    anchor = "    COND_EQUAL MAP_SKY_FAR_AMP_PLAINS_CH3 23\n"
    assert anchor in s, "run ch10b/camp.py first"
    s = s.replace(anchor, anchor + f"    COND_EQUAL MAP_{c['map']} {LABEL}\n", 1)
    anchor = "  LABEL 23\n    JUMP_STATION 73 0   # far amp rest stop\n"
    s = s.replace(anchor, anchor + f"  LABEL {LABEL}\n    JUMP_STATION {c['group']} 0   # {c['name']}\n", 1)
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        m = C.re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[k] = f"    DEBUGINFO line={k + 1}" + (m.group(1) or "")
    out.write_text("\n".join(lines))
    print(f"{out}: chapter 11's rest stop (g{c['group']})")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(out)], check=True)


if __name__ == "__main__":
    main()
