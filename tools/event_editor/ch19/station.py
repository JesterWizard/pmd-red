#!/usr/bin/env python3
"""The station of chapter 19 (documentation/Features/SkyChapter19.md):

    python3 tools/event_editor/ch19/station.py EOS.nds

translates them (eos_import.py --chapter19-station) into
events/sky/scenes/sky_d12p01_scenes.scene (station gs204) with chapter 16's
hand-made touches (EoS calls with no GBA counterpart as comments, repeated
SELECT_ENTITIES, black screens), then checks the names.
"""
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d12p01_scenes.scene"
_spec = importlib.util.spec_from_file_location("ch16_station", ROOT / "tools/event_editor/ch16/station.py")
C16 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(C16)


MORE = {
    "SetAnimation<": "(the pose as they stand: not ported)",
    "SetEffect<": "(an emote with no counterpart here)",
    "WaitEffect<": "(no emote to wait for)",
    "Turn2Direction<": "(not turned)",
    "Turn2DirectionLives<": "(not turned)",
    "WaitExecuteLives(": "(nothing to wait for)",
    "bgm_ChangeVolume(": "(a volume change: not ported)",
    "back2_SetBackEffect(": "(the top screen's: no GBA counterpart)",
    "back2_SetEffect(": "(the top screen's: no GBA counterpart)",
    "screen2_WhiteChange(": "(the top screen's: no GBA counterpart)",
    "screen_WhiteChange(": "(a white-out: not ported)",
    "worldmap_": "(a world map step: not ported)",
    "supervision_SpecialActing(": "(EoS's special effect: not ported)",
    "supervision_RemoveCommon(": "(nothing to remove)",
    "main_EnterGround(": "(the event scripts go on: src/data/ground/sky/sky_ch19_events.h)",
    "main_EnterDungeon(": "(the dungeon entered above)",
    "SetFunctionAttribute<": "(an actor attribute: not ported)",
    "ResetFunctionAttribute<": "(an actor attribute: not ported)",
    "SetPositionLives<": "(not moved)",
}


camps, E, F, C14, renumber = C16.camps, C16.E, C16.F, C16.C14, C16.renumber
ROAMS = {30: dict(level="D27P11A", map="SKY_HIDDEN_LAND", song="SKY_HIDDEN_LAND", rock="enter02",
                  what="the Hidden Land's shore", event="SKY_CH19_ON_EVENT", area=(12, 4, 19, 30, 0),
                  obj=(25, 31.5),
                  places=(((30, 45, "SOUTHEAST"), (24, 43, "WEST")),       # EoS layer 0 of m24a0301: after the scenes
                          ((30, 45, "SOUTHEAST"), (24, 43, "WEST"))),      # by the rock (Continue): as after the scenes
                  talk=(("um2401", "NPC_RAPURASU", "facing=NORTH x=28 y=50"),      # EoS um24.sss layer 1
                        ("um2402", "NPC_JUPUTORU", "facing=SOUTHWEST x=33 y=42"))),
         31: dict(level="D28P21A", map="SKY_TEMPORAL_TOWER", song="SKY_HIDDEN_HIGHLAND", rock=None,
                  what="the Temporal Tower's entrance", event="SKY_CH19_TOWER_ON_EVENT", area=(12, 4, 22, 29, 0),
                  obj=None,
                  places=(((30, 24, "SOUTH"), (26, 24, "SOUTH")),       # EoS layer 0 of m24a0701: after the scenes
                          ((30, 24, "SOUTH"), (26, 24, "SOUTH"))),      # as after the scenes
                  talk=(("um2401", "NPC_JUPUTORU", "facing=SOUTH x=28 y=20"),))}  # EoS um24.sss layer 3


def free_roam(talk, g, c):
    """A free roam's scripts, actors and sectors (0 the way on, 1 the rock (if any), then the talks)."""
    level = c["level"]
    out = [f"script g{g}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS {level}: the way on",
           "    DEBUGINFO", f"    EXECUTE_FUNCTION {c['event']}   # the event asks, under the scene's actors",
           "    HALT", "end", ""]
    rows = {0: f"    sector events=g{g}_s0_evts station={g}"}
    if c["rock"]:
        out += [camps.rock_script(talk, g, level, c["rock"]), ""]
        rows[1] = f"    sector objects=g{g}_s1_objs"
    lives = []
    for k, (src, npc, at) in enumerate(c["talk"]):
        name = f"g{g}_talk_{src}"
        out += [renumber("\n".join(talk.script(name, level, src, npc))), ""]
        lives += [f"actors g{g}_s{2 + k}_lives   # EoS {level} um24.sss",
                  f"    actor kind={E.ACTORS[npc][1]} {at} script=ch19_stand script2={name}   # EoS {npc}", "end", ""]
        rows[2 + k] = f"    sector actors=g{g}_s{2 + k}_lives"
    body = "\n".join(out + lives) + "\n"
    body += C14.event(g, "way_on", f"EoS {level} enter.sse layer 0: the way on", c["area"]).replace("gs196", "gs204") + "\n"
    if c["rock"]:
        ox, oy = c["obj"]
        body += (f"objects g{g}_s1_objs\n    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x={ox} y={oy} "
                 f"script2=g{g}_rock   # EoS {level} {c['rock']} (the rock)\nend\n\n")
    for k, places in enumerate(c["places"]):
        body += C14.lives(f"g{g}_s{10 + k}_lives", "after the scenes" if k == 0 else "by the rock (Continue)",
                          *places).replace("ch14_", "ch19_") + "\n"
        rows[10 + k] = f"    sector actors=g{g}_s{10 + k}_lives"
    st = C14.roam_station(g, f"{c['what']} (EoS {level})", c["song"], c["map"], [1, 2], objects=bool(c["rock"]))
    if c["talk"]:
        at = "    CJUMP_VAR GROUND_ENTER_LINK"
        st = st.replace(at, "\n".join(f"    SELECT_LIVES group=-1 sector={2 + k}" for k in range(len(c["talk"])))
                        + "\n" + at, 1)
    return body + st, C14.sectors(g, rows)


def add_free_roams(s, rom):
    F.SCN[:] = [(25, n) for n in (1, 2, 3, 4)]   # the talks specialise EoS's branches for these
    talk = F.Talk(E.Rom(rom))
    hub = ["script g0_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the station's way in (ch19/station.py)",
           "    DEBUGINFO", "    CJUMP_VAR GROUND_ENTER"]
    hub += [f"    COND_EQUAL MAP_{c['map']} {k}" for k, c in enumerate(ROAMS.values())]
    hub += ["    SELECT_MAP SKY_GUILD_B2F   # (no other map of the station is entered: its scenes select theirs)",
            "    JUMP_SCRIPT COMMON_ENTER"]
    for k, g in enumerate(ROAMS):
        hub += [f"  LABEL {k}", f"    JUMP_STATION {g} 0"]
    a = s.index("script g0_s0_station ")
    s = s[:a] + C14.TEAM.replace("ch14_", "ch19_") + "\n" + C16.STAND.replace("ch16_", "ch19_") + "\n" \
        + "\n".join(hub + ["end"]) + s[s.index("\nend\n", a) + len("\nend"):]
    for g, c in ROAMS.items():
        body, rows = free_roam(talk, g, c)
        a = s.index("\nstations\n")
        s = s[:a] + "\n# " + "-" * 72 + f"\n# group {g}: {c['what']}, the free roam (EoS {c['level']})\n# " \
            + "-" * 72 + "\n\n" + body + s[a:]
        a = s.index("\nend\n", s.index("\nstations\n"))
        s = s[:a] + f"\n    g{g}_s0_station" + s[a:]
        a = s.index("\ngroups\n")
        s = s[:a] + "\n" + rows + "\n" + s[a:]
        a = s.index("\nend", s.index("\ngroups\n") + 1)
        s = s[:a] + f"\n    g{g}" + s[a:]
    return s.replace("#define NPC_", "#define NPC_TALK_A 9\n#define NPC_", 1)   # the free roams' speaker


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--chapter19-station", str(OUT)], check=True)
    s = OUT.read_text()
    # two actors of one name in a sector (m24a0108's two Grovyles): rename the
    # later script defs (and their actor refs, in order) so C names stay unique
    seen = {}
    out_lines = []
    for ln in s.split("\n"):
        mm = re.match(r"script (\S+)", ln)
        if mm:
            name = mm.group(1)
            seen[name] = seen.get(name, 0) + 1
            if seen[name] > 1:
                ln = ln.replace(f"script {name}", f"script {name}{seen[name]}", 1)
        out_lines.append(ln)
    s = "\n".join(out_lines)
    refs = {}
    out_lines = []
    for ln in s.split("\n"):
        mm = re.search(r"script=(g\d+_s\d+_\w+)(?=\s|$)", ln)
        if mm and seen.get(mm.group(1), 0) > 1 and ln.lstrip().startswith("actor "):
            k = refs.get(mm.group(1), 0) + 1
            refs[mm.group(1)] = k
            if k > 1:
                ln = ln.replace(f"script={mm.group(1)}", f"script={mm.group(1)}{k}", 1)
        out_lines.append(ln)
    s = "\n".join(out_lines)
    for call, why in {**C16.NO_COUNTERPART, **MORE}.items():
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", rf"    # eos: \1 {why}", s)
    s = C16.one_selection(s)
    s = C16.black_screens(s)
    # a scene's closing main_EnterGround: hand back to the event script, don't stop
    s = s.replace("    HALT\n    RET\nend", "    RET\nend")
    s = add_free_roams(s, sys.argv[1])
    # Lapras's return-to-Town talk gates on EoS's talked-to flags (none here)
    s = re.sub(r"    JUMPIF_ARRAY SCENARIO_TALK_BIT_FLAG (\d+) (\d+)\n",
               r"    # eos: if ($SCENARIO_TALK_BIT_FLAG[\1]) (EoS's talked-to flags: none here)\n", s)
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is a placeholder (the event scripts,\n"
                  "# src/data/ground/sky/sky_ch19_events.h, select the scenes' maps).\n"
                  "# Made by tools/event_editor/ch19/station.py.")
    lines = s.split("\n")
    for i, ln in enumerate(lines):
        mm = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if mm:
            lines[i] = f"    DEBUGINFO line={i + 1}" + (mm.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: {OUT.read_text().count('TODO eos:')} TODO left")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
