#!/usr/bin/env python3
"""The expedition's camps in the free roam (gs181), EoS D06P11A (Craggy Coast)
and D07P11A (Mt. Horn), with Bidoof and the storage rock.

    python3 tools/event_editor/ch7/camps.py EOS.nds

Adds groups 67 (MAP_SKY_CRAGGY_COAST_CH3) and 68 (MAP_SKY_MT_HORN_CH3) to
events/sky/scenes/sky_d02p02_scenes.scene and the hub's dispatch to them:

  * EoS's um08 layer 0 trigger (the way on): SKY_COAST_CHOICE_EVENT /
    SKY_HORN_CHOICE_EVENT (EoS um0801 -> EVENT_M08_09 / EVENT_M08_13: the
    partner asks which way; sky_ch7_events.h);
  * Bidoof: um08 sector 3 at Craggy Coast (um0802), sector 4 at Mt. Horn at
    (9, 4) (um0802) and sector 5 from (9, 5) (um0803);
  * the rock (EoS enter.sse OBJECT001, enter05): "Check Storage" / "Save"
    (Continue comes back to the camp, by the rock: entry 2);
  * entries 1 and 2: EoS enter.sse layers 1 and 2.

No exits: the camp is left by the way on. Running it again does nothing.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.remove(str(HERE)) if str(HERE) in sys.path else None
sys.path[:0] = [str(HERE.parent), str(HERE.parent / "ch3"), str(HERE.parent / "ch5")]
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
import free_roam_splice as S  # noqa: E402  (ch5's)

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
# the camps' scenarios: the talk scripts specialise EoS's branches for these
F.SCN[:] = [sc for sc in F.SCN if sc[0] < 9] + [(9, n) for n in range(7)]
CAMPS = [
    dict(group=67, level="D06P11A", map="SKY_CRAGGY_COAST_CH3", bgm="SKY_CRAGGY_COAST", what="Craggy Coast's camp (EoS D06P11A)",
         event="SKY_COAST_CHOICE_EVENT", trigger=(41, 21, 9, 4), rock=(40, 27.5),
         links={1: ((45, 31.5, "SOUTH"), (41, 31.5, "SOUTH")), 2: ((39, 29.5, "SOUTH"), (39, 32.5, "NORTH"))},
         bidoof=[(None, (49, 30.5, "WEST"), "um0802")]),
    dict(group=68, level="D07P11A", map="SKY_MT_HORN_CH3", bgm="SKY_MT_HORN", what="Mt. Horn's camp (EoS D07P11A)",
         event="SKY_HORN_CHOICE_EVENT", trigger=(42, 13, 6, 4), rock=(36, 20.5),
         links={1: ((33, 22.5, "SOUTH"), (37, 22.5, "SOUTH")), 2: ((35, 22.5, "SOUTH"), (35, 25.5, "NORTH"))},
         bidoof=[((9, 4), (41, 18.5, "SOUTH"), "um0802"), (None, (41, 24.5, "SOUTH"), "um0803")]),
]


def rock_script(talk, g, level):
    t = "\n".join(talk.script(f"g{g}_rock", level, "enter05", None))
    # EoS's bit 7 is the GBA's SKY_CH3_FLAG_MORNING: not here
    t = re.sub(r"    SET_ARRAYVAL SKY_SCENARIO_MAIN_BIT_FLAG 7 1 .*\n", "", t)
    t = t.replace("    SKY_SAVE_GAME", "    UPDATE_VARINT CALC_SET GROUND_ENTER_LINK 2   # Continue: the camp, by the rock\n    SKY_SAVE_GAME", 1)
    return S.renumber(t)


def build(talk, c):
    g, out, sectors = c["group"], [], {}
    out.append(f"script g{g}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_02   # EoS {c['level']} um0801: the way on")
    out += ["    DEBUGINFO", f"    EXECUTE_FUNCTION {c['event']}   # as the story's triggers: the event changes the map under this script",
            "    HALT", "end", ""]
    out += [rock_script(talk, g, c["level"]), ""]
    done = set()
    for _, _, src in c["bidoof"]:
        if src not in done:
            out += [S.renumber("\n".join(talk.script(f"g{g}_talk_{src}", c["level"], src, "NPC_BIPPA"))), ""]
            done.add(src)
    tx, ty, tw, th = c["trigger"]
    out += ["```c", f"/* EoS {c['level']} um08 layer 0: the way on */",
            f"static const struct GroundEventData s_gs181_g{g}_s0_evts[] = {{",
            f"    {{ {tw}, {th}, 0, 0, {{ {tx}, {ty}, 0, 0 }}, &s_gs181_g{g}_way_on_sref }},", "};", "```", ""]
    rx, ry = c["rock"]
    out += [f"objects g{g}_s1_objs",
            f"    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x={rx} y={ry} script2=g{g}_rock   # EoS {c['level']} enter05 (OBJECT001)", "end", ""]
    sectors[0] = f"    sector events=g{g}_s0_evts station={g}"
    sectors[1] = f"    sector objects=g{g}_s1_objs"
    for k, (_, (x, y, f), src) in enumerate(c["bidoof"]):
        sec = 2 + k
        out += [f"actors g{g}_s{sec}_lives",
                f"    actor kind=SKY_LIVES_BIDOOF facing={f} x={x} y={y} script=ch3_stand script2=g{g}_talk_{src}   # EoS NPC_BIPPA ({src})",
                "end", ""]
        sectors[sec] = f"    sector actors=g{g}_s{sec}_lives"
    for link, ((hx, hy, hf), (px, py, pf)) in c["links"].items():
        sec = 9 + link
        out += [f"actors g{g}_s{sec}_lives", f"    actor kind=0 facing={hf} x={hx} y={hy} script=ch3_hero   # entry {link}",
                f"    actor kind=4 facing={pf} x={px} y={py} script=ch3_partner", "end", ""]
        sectors[sec] = f"    sector actors=g{g}_s{sec}_lives"
    st = [f"script g{g}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # {c['what']}",
          "    DEBUGINFO", f"    SELECT_MAP {c['map']}",
          "    UPDATE_VARINT CALC_SET PARTNER1_KIND 2   # the partner (lives kind 4) follows the hero",
          "    SELECT_ENTITIES group=-1 sector=1   # the rock"]
    for k, (scn, _, src) in enumerate(c["bidoof"]):
        if scn:
            st += [f"    JUMPIF_SCENE_EQ SCENARIO_MAIN {scn[0]} {scn[1]} {20 + k}   # Bidoof ({src})"]
        else:
            st += [f"    JUMP_LABEL {20 + k}"]
    for k, (_, _, src) in enumerate(c["bidoof"]):
        st += [f"  LABEL {20 + k}", f"    SELECT_LIVES group=-1 sector={2 + k}   # Bidoof ({src})", "    JUMP_LABEL 1"]
    st += ["  LABEL 1", "    CJUMP_VAR GROUND_ENTER_LINK   # where the hero comes in", "    COND_EQUAL 2 102",
           "    JUMP_LABEL 101"]
    for link in c["links"]:
        st += [f"  LABEL {100 + link}", f"    SELECT_LIVES group=-1 sector={9 + link}", "    JUMP_LABEL 2"]
    st += ["  LABEL 2", "    SELECT_EVENTS -1 0   # the way on", f"    BGM_SWITCH {c['bgm']}",
           "    FADE_IN wait=FALSE frames=-1", "    RET", "end", ""]
    out += st
    rows = [f"sectors g{g}"] + [sectors.get(i, "    sector") for i in range(max(sectors) + 1)] + ["end", ""]
    return "\n".join(out), "\n".join(rows)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    s = OUT.read_text()
    if "SKY_CRAGGY_COAST_CH3" in s:
        # made before: take the camps out and make them again
        for g in (67, 68):
            s = re.sub(rf"\nscript g{g}_[^\n]*\n.*?\nend\n", "\n", s, flags=re.S)
            s = re.sub(rf"\n(actors|objects|sectors) g{g}_?[^\n]*\n.*?\nend\n", "\n", s, flags=re.S)
            s = re.sub(rf"\n```c\n/\* EoS D0[67]P11A um08 layer 0: the way on \*/\n.*?```\n", "\n", s, flags=re.S)
            s = s.replace(f"\n    g{g}_s0_station", "").replace(f"\n    g{g}\n", "\n")
        s = re.sub(r"    COND_EQUAL MAP_SKY_CRAGGY_COAST_CH3 18\n    COND_EQUAL MAP_SKY_MT_HORN_CH3 19\n", "", s)
        s = re.sub(r"  LABEL 18\n    JUMP_STATION 67 0   # coast camp\n  LABEL 19\n    JUMP_STATION 68 0   # horn camp\n", "", s)
    talk = F.Talk(E.Rom(sys.argv[1]))
    for c in CAMPS:
        g = c["group"]
        body, sectors = build(talk, c)
        anchor = s.index("\nstations\n")
        s = s[:anchor] + "\n" + body + s[anchor:]
        a = s.index("\nstations\n")
        b = s.index("\nend\n", a)
        s = s[:b] + f"\n    g{g}_s0_station" + s[b:]
        a = s.index("\ngroups\n")
        s = s[:a] + "\n" + sectors + s[a:]
        a = s.index("\ngroups\n")
        b = s.index("\nend", a + 1)
        s = s[:b] + f"\n    g{g}" + s[b:]
    # the hub
    s = s.replace("    COND_EQUAL MAP_SKY_HOT_SPRING_CH3 17\n",
                  "    COND_EQUAL MAP_SKY_HOT_SPRING_CH3 17\n    COND_EQUAL MAP_SKY_CRAGGY_COAST_CH3 18\n"
                  "    COND_EQUAL MAP_SKY_MT_HORN_CH3 19\n", 1)
    s = s.replace("  LABEL 17\n    JUMP_STATION 18 0   # spring\n",
                  "  LABEL 17\n    JUMP_STATION 18 0   # spring\n  LABEL 18\n    JUMP_STATION 67 0   # coast camp\n"
                  "  LABEL 19\n    JUMP_STATION 68 0   # horn camp\n", 1)
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[k] = f"    DEBUGINFO line={k + 1}" + (m.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: the camps (g67, g68)")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
