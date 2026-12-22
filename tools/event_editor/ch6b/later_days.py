#!/usr/bin/env python3
"""Chapter 6b's free roam by EoS's own day choices (each map's um0700).

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # the draft, with free_roam.py's CH6B_A
    python3 tools/event_editor/ch6b/later_days.py EOS.nds

EoS shows um07 sector 10 while the Perfect Apples are missing ((8, 1)-(8, 3)),
sector 6 from (8, 4) and nobody at (8, 0); Treasure Town's west side has
nobody from (8, 4). Chapter 6b's splice (ch6b/free_roam_splice.py) put sector 6
on every (8, x): this takes (8, 0)-(8, 3) (and the west side's (8, 4)-(8, 9))
out of it and splices free_roam.py's CH6B_A set (um07 sector 10) for (8, 1)-(8, 3).
Sharpedo Bluff (g13): Dugtrio's um0702 and Diglett at (8, 1)-(8, 3), um0703
from (8, 4). Spinda's Café (g17) and the Hot Spring (g18) are made again from
ch6b/cafe_spring.py's sets (um07 2 / 65 / 8 at the café, 10 / 6 / 8 at the
spring, um08 at the café). Running it again does nothing.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path[:0] = [str(HERE.parent), str(HERE.parent / "ch3"), str(HERE.parent / "ch5"), str(HERE)]
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
import free_roam_splice as S  # noqa: E402  (ch5's)
import cafe_spring as C  # noqa: E402

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
WEST = 9   # Treasure Town's west side (T01P02A)


def drop_ch6b_jumps(s):
    def fix(m):
        g, body = int(m.group(1)), m.group(0)
        days = "0123456789" if g == WEST else "0123"
        return re.sub(rf"\n    JUMPIF_SCENE_EQ SCENARIO_MAIN 8 [{days}] \d+   # ch6b \(chapter 6b\)", "", body)
    return re.sub(r"^script g(\d+)_s0_station .*?\nend\n", fix, s, flags=re.S | re.M)


def bluff(s, talk):
    if "g13_talk_um0702" in s:
        return s
    a = s.index("script g13_s0_station ")
    b = s.index("\nend\n", a)
    st = s[a:b]
    st = re.sub(r"    JUMPIF_SCENE_EQ SCENARIO_MAIN 8 [03] 37   # .*\n", "", st)
    st = st.replace("    JUMPIF_SCENE_EQ SCENARIO_MAIN 8 2 38   # Dugtrio's lines (EoS um0703)\n",
                    "    JUMPIF_SCENE_EQ SCENARIO_MAIN 8 2 38   # Dugtrio's lines (EoS um0702)\n"
                    "    JUMPIF_SCENE_EQ SCENARIO_MAIN 8 3 38   # Dugtrio's lines (EoS um0702)\n")
    st = st.replace("8 1 38   # Dugtrio's lines (EoS um0703)", "8 1 38   # Dugtrio's lines (EoS um0702)")
    s = s[:a] + st + s[b:]
    a = s.index("actors g13_s18_lives\n")
    b = s.index("\nend\n", a)
    s = s[:a] + s[a:b].replace("script2=g13_talk_um0703   # EoS NPC_DAGUTORIO (um0703)",
                               "script2=g13_talk_um0702   # EoS NPC_DAGUTORIO (um0702)") + s[b:]
    script = S.renumber("\n".join(talk.script("g13_talk_um0702", "H01P99A", "um0702", "NPC_DAGUTORIO")))
    anchor = s.index("\nactors g13_s18_lives\n")   # before the table that names it
    return s[:anchor] + "\n" + script + "\n" + s[anchor:]


def remake(s, rom, talk, m):
    """Group m (cafe_spring's CAFE / SPRING) made again from its sets."""
    g = m["group"]
    # out: its talk scripts, actors, station, way out and its events table
    s = re.sub(rf"\nscript g{g}_[^\n]*\n.*?\nend\n", "\n", s, flags=re.S)
    s = re.sub(rf"\nactors g{g}_[^\n]*\n.*?\nend\n", "\n", s, flags=re.S)
    s = re.sub(rf"\n```c\n/\* EoS {m['level']} enter.sse: the way out \*/\n.*?```\n", "\n", s, flags=re.S)
    body, sectors = C.build(rom, talk, m, set())
    sa = s.index(f"sectors g{g}\n")
    sb = s.index("\nend\n", sa) + len("\nend\n")
    s = s[:sa] + "\n".join(sectors) + "\n" + s[sb:]
    anchor = s.index("\nstations\n")
    return s[:anchor] + "\n" + "\n".join(body) + "\n" + s[anchor:]


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    s = OUT.read_text()
    if "# ch6b_a" in s:
        print("already there")
        return
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    s = drop_ch6b_jumps(s)
    s = bluff(s, talk)
    for m in (C.CAFE, C.SPRING):
        s = remake(s, rom, talk, m)
    OUT.write_text(s)
    S.splice("ch6b_a", [(8, 1), (8, 2), (8, 3)], "chapter 6b, the Perfect Apples missing")


if __name__ == "__main__":
    main()
