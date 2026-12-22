#!/usr/bin/env python3
"""The expedition's base camp in the free roam (gs181), EoS D08P11A.

    python3 tools/event_editor/ch8/camp.py EOS.nds

Adds group 69 (MAP_SKY_BASE_CAMP_CH3) to events/sky/scenes/sky_d02p02_scenes.scene
and the hub's dispatch to it, as chapter 7's camps (ch7/camps.py):

  * EoS's um09 trigger (layer 1 at (10, 1): um0903 -> EVENT_M09_02; layer 2
    later: um0905 -> EVENT_M09_05; the same place): SKY_BASE_CAMP_WAY_ON_EVENT;
  * who is there (EoS um0900): at (10, 1) sector 1, Chatot (um0901) and
    Wigglytuff (um0902); from (10, 2) sector 2, Chatot (um0904);
  * the rock (EoS enter.sse OBJECT001, enter05): "Check Storage" / "Save";
  * entries 1 and 2: EoS enter.sse layers 1 and 2.

Running it again makes the group again.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path[:0] = [str(HERE.parent), str(HERE.parent / "ch3"), str(HERE.parent / "ch5"), str(HERE.parent / "ch7")]
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
import free_roam_splice as S  # noqa: E402  (ch5's)
import camps as C8  # noqa: E402

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
G = 69
LEVEL = "D08P11A"
# the talk scripts specialise EoS's branches for these
F.SCN[:] = [sc for sc in F.SCN if sc[0] < 10] + [(10, n) for n in range(10)]
# (scenario test, [(EoS npc, x, y, facing, talk)])
# Chatot by the tent: drawn over the map's front layer (the tent's roof would hide him)
FRONT = {("NPC_PERAPPU", 46)}
SETS = [("EQ 10 1", [("NPC_PERAPPU", 46, 47.5, "NORTHWEST", "um0901"),
                     ("NPC_PUKURIN", 43, 44.5, "SOUTHEAST", "um0902")]),
        (None, [("NPC_PERAPPU", 37, 53.5, "NORTH", "um0904")])]
LINKS = {1: ((48, 51.5, "SOUTH"), (48, 49.5, "SOUTH")), 2: ((49, 49.5, "SOUTH"), (49, 51.5, "NORTH"))}
TRIGGER = (31, 35, 14, 4)
ROCK = (49, 44.5)


def build(talk):
    out, sectors, done = [], {}, set()
    out += [f"script g{G}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_02   # EoS {LEVEL} um0903 / um0905: the way on",
            "    DEBUGINFO",
            "    SKY_TEAM_POS mode=1   # m09a0201 / m09a0501 ask on the map as it is: the team where the player left them",
            "    EXECUTE_FUNCTION SKY_BASE_CAMP_WAY_ON_EVENT   # as the story's triggers: the event changes the map under this script",
            "    HALT", "end", ""]
    out += [C8.rock_script(talk, G, LEVEL), ""]
    for _, rows in SETS:
        for npc, *_r, src in rows:
            if src not in done:
                out += [S.renumber("\n".join(talk.script(f"g{G}_talk_{src}", LEVEL, src, npc))), ""]
                done.add(src)
    tx, ty, tw, th = TRIGGER
    out += ["```c", f"/* EoS {LEVEL} um09 layers 1 / 2: the way on */",
            f"static const struct GroundEventData s_gs181_g{G}_s0_evts[] = {{",
            f"    {{ {tw}, {th}, 0, 0, {{ {tx}, {ty}, 0, 0 }}, &s_gs181_g{G}_way_on_sref }},", "};", "```", ""]
    rx, ry = ROCK
    out += [f"objects g{G}_s1_objs",
            f"    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x={rx} y={ry} script2=g{G}_rock   # EoS {LEVEL} enter05 (OBJECT001)", "end", ""]
    sectors[0] = f"    sector events=g{G}_s0_evts station={G}"
    sectors[1] = f"    sector objects=g{G}_s1_objs"
    for k, (_, rows) in enumerate(SETS):
        sec = 2 + k
        out.append(f"actors g{G}_s{sec}_lives")
        for npc, x, y, f, src in rows:
            kind = E.ACTORS[npc][1]
            stand = "ch3_stand_front" if (npc, x) in FRONT else "ch3_stand"
            out.append(f"    actor kind={kind} facing={f} x={x} y={y} script={stand} script2=g{G}_talk_{src}   # EoS {npc} ({src})")
        out += ["end", ""]
        sectors[sec] = f"    sector actors=g{G}_s{sec}_lives"
    for link, ((hx, hy, hf), (px, py, pf)) in LINKS.items():
        sec = 9 + link
        out += [f"actors g{G}_s{sec}_lives", f"    actor kind=0 facing={hf} x={hx} y={hy} script=ch3_hero   # entry {link}",
                f"    actor kind=4 facing={pf} x={px} y={py} script=ch3_partner", "end", ""]
        sectors[sec] = f"    sector actors=g{G}_s{sec}_lives"
    st = [f"script g{G}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the base camp (EoS {LEVEL})",
          "    DEBUGINFO", "    SELECT_MAP SKY_BASE_CAMP_CH3",
          "    UPDATE_VARINT CALC_SET PARTNER1_KIND 2   # the partner (lives kind 4) follows the hero",
          "    SELECT_ENTITIES group=-1 sector=1   # the rock"]
    for k, (test, _) in enumerate(SETS):
        if test:
            op, a, b = test.split()
            st.append(f"    JUMPIF_SCENE_{op} SCENARIO_MAIN {a} {b} {20 + k}   # EoS um0900")
        else:
            st.append(f"    JUMP_LABEL {20 + k}")
    for k in range(len(SETS)):
        st += [f"  LABEL {20 + k}", f"    SELECT_LIVES group=-1 sector={2 + k}", "    JUMP_LABEL 1"]
    st += ["  LABEL 1", "    CJUMP_VAR GROUND_ENTER_LINK   # where the hero comes in", "    COND_EQUAL 2 102",
           "    JUMP_LABEL 101"]
    for link in LINKS:
        st += [f"  LABEL {100 + link}", f"    SELECT_LIVES group=-1 sector={9 + link}", "    JUMP_LABEL 2"]
    st += ["  LABEL 2", "    SELECT_EVENTS -1 0   # the way on", "    BGM_SWITCH SKY_FOGGY_FOREST",
           "    FADE_IN wait=FALSE frames=-1", "    RET", "end", ""]
    out += st
    rows = [f"sectors g{G}"] + [sectors.get(i, "    sector") for i in range(max(sectors) + 1)] + ["end", ""]
    return "\n".join(out), "\n".join(rows)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    s = OUT.read_text()
    if "SKY_BASE_CAMP_CH3" in s:
        s = re.sub(rf"\nscript g{G}_[^\n]*\n.*?\nend\n", "\n", s, flags=re.S)
        s = re.sub(rf"\n(actors|objects|sectors) g{G}_?[^\n]*\n.*?\nend\n", "\n", s, flags=re.S)
        s = re.sub(rf"\n```c\n/\* EoS {LEVEL} um09 layers 1 / 2: the way on \*/\n.*?```\n", "\n", s, flags=re.S)
        s = s.replace(f"\n    g{G}_s0_station", "").replace(f"\n    g{G}\n", "\n")
        s = s.replace("    COND_EQUAL MAP_SKY_BASE_CAMP_CH3 20\n", "")
        s = s.replace(f"  LABEL 20\n    JUMP_STATION {G} 0   # base camp\n", "")
    talk = F.Talk(E.Rom(sys.argv[1]))
    body, sectors = build(talk)
    anchor = s.index("\nstations\n")
    s = s[:anchor] + "\n" + body + s[anchor:]
    a = s.index("\nstations\n")
    b = s.index("\nend\n", a)
    s = s[:b] + f"\n    g{G}_s0_station" + s[b:]
    a = s.index("\ngroups\n")
    s = s[:a] + "\n" + sectors + s[a:]
    a = s.index("\ngroups\n")
    b = s.index("\nend", a + 1)
    s = s[:b] + f"\n    g{G}" + s[b:]
    s = s.replace("    COND_EQUAL MAP_SKY_MT_HORN_CH3 19\n", "    COND_EQUAL MAP_SKY_MT_HORN_CH3 19\n    COND_EQUAL MAP_SKY_BASE_CAMP_CH3 20\n", 1)
    s = s.replace("  LABEL 19\n    JUMP_STATION 68 0   # horn camp\n",
                  f"  LABEL 19\n    JUMP_STATION 68 0   # horn camp\n  LABEL 20\n    JUMP_STATION {G} 0   # base camp\n", 1)
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[k] = f"    DEBUGINFO line={k + 1}" + (m.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: the base camp (g{G})")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
