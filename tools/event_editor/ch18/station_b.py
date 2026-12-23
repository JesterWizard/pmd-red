#!/usr/bin/env python3
"""The station of chapter 18 (documentation/Features/SkyChapter18.md):

    python3 tools/event_editor/ch18/station_b.py EOS.nds

translates them (eos_import.py --chapter18b-station) into
events/sky/scenes/sky_d11p03_scenes.scene (station gs203) with chapter 16's
hand-made touches (EoS calls with no GBA counterpart as comments, repeated
SELECT_ENTITIES, black screens), then checks the names.
"""
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d11p03_scenes.scene"
_spec = importlib.util.spec_from_file_location("ch16_station", ROOT / "tools/event_editor/ch16/station.py")
C16 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(C16)


MORE = {
    "main_EnterDungeon(": "(the dungeon entered above)",
    "SetFunctionAttribute<": "(an actor attribute: not ported)",
    "ResetFunctionAttribute<": "(an actor attribute: not ported)",
    "SetPositionLives<": "(not moved)",
    "Turn2Direction<": "(not turned)",
    "back2_SetEffect(": "(the top screen's: no GBA counterpart)",
    "screen2_WhiteChange(": "(the top screen's: no GBA counterpart)",
    "screen_WhiteChange(": "(a white-out: not ported)",
    "worldmap_": "(a world map step: not ported)",
    "the station also": "(never reached)",
    "switch (": "(a team special: not ported)",
    "SetAnimation<": "(the pose as they stand: not ported)",
    "SetEffect<": "(an emote with no counterpart here)",
    "WaitEffect<": "(no emote to wait for)",
    "Turn2DirectionLives<": "(not turned)",
    "WaitExecuteLives(": "(nothing to wait for)",
    "bgm_ChangeVolume(": "(a volume change: not ported)",
    "back2_SetBackEffect(": "(the top screen's: no GBA counterpart)",
    "supervision_SpecialActing(": "(EoS's special effect: not ported)",
    "supervision_RemoveCommon(": "(nothing to remove)",
    "main_EnterGround(": "(the event scripts go on: src/data/ground/sky/sky_ch18_events.h)",
}


camps, E, F, C14, renumber = C16.camps, C16.E, C16.F, C16.C14, C16.renumber
ROAMS = {21: dict(level="D25P11A", map="SKY_BRINE_CAVE_MOUTH", song="SKY_BRINE_CAVE", rock="enter06",
                  what="Brine Cave's way in", event="SKY_CH18_CAVE_ON_EVENT", area=(12, 4, 26, 20, 0),
                  obj=(47, 31.5),
                  places=(((34, 29.5, "SOUTH"), (30, 29.5, "SOUTH")),       # EoS layer 1: after the scenes
                          ((47, 34.5, "SOUTH"), (47, 37.5, "NORTH"))),      # EoS layer 2: by the rock
                  talk=(("um2301", "NPC_DIGUDA", "facing=EAST x=26 y=32.5"),      # EoS um23.sss
                        ("um2302", "NPC_PERAPPU", "facing=SOUTH x=35 y=30.5"),
                        ("um2303", "NPC_BIPPA", "facing=NORTH x=28 y=26.5"),
                        ("um2304", "NPC_DAGUTORIO", "facing=EAST x=26 y=35.5"))),
         22: dict(level="D26P21A", map="SKY_LOWER_BRINE_STOP", song="SKY_LOWER_BRINE_CAVE", rock="enter02",
                  what="the stop before Lower Brine Cave", event="SKY_CH18_LOWER_ON_EVENT", area=(9, 4, 24, 8, 0),
                  obj=(28, 29),
                  places=(((30.5, 33.5, "NORTH"), (26.5, 33.5, "NORTH")),    # EoS layer 1: after the scenes
                          ((30.5, 33.5, "SOUTH"), (26.5, 33.5, "SOUTH"))),   # EoS layer 3: by the rock
                  talk=())}


def free_roam(talk, g, c):
    """A free roam's scripts, actors and sectors (0 the way on, 1 the rock, then the guild's talks)."""
    level = c["level"]
    out = [f"script g{g}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS {level}: the way on",
           "    DEBUGINFO", f"    EXECUTE_FUNCTION {c['event']}   # the event asks, under the scene's actors",
           "    HALT", "end", ""]
    out += [camps.rock_script(talk, g, level, c["rock"]), ""]
    rows = {0: f"    sector events=g{g}_s0_evts station={g}", 1: f"    sector objects=g{g}_s1_objs"}
    lives = []
    for k, (src, npc, at) in enumerate(c["talk"]):
        name = f"g{g}_talk_{src}"
        out += [renumber("\n".join(talk.script(name, level, src, npc))), ""]
        lives += [f"actors g{g}_s{2 + k}_lives   # EoS {level} um23.sss",
                  f"    actor kind={E.ACTORS[npc][1]} {at} script=ch18_stand script2={name}   # EoS {npc}", "end", ""]
        rows[2 + k] = f"    sector actors=g{g}_s{2 + k}_lives"
    body = "\n".join(out + lives) + "\n"
    body += C14.event(g, "way_on", f"EoS {level} enter.sse layer 0: the way on", c["area"]).replace("gs196", "gs203") + "\n"
    ox, oy = c["obj"]
    body += (f"objects g{g}_s1_objs\n    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x={ox} y={oy} "
             f"script2=g{g}_rock   # EoS {level} OBJECT (the rock)\nend\n\n")
    for k, places in enumerate(c["places"]):
        body += C14.lives(f"g{g}_s{10 + k}_lives", "after the scenes" if k == 0 else "by the rock (Continue)",
                          *places).replace("ch14_", "ch18_") + "\n"
        rows[10 + k] = f"    sector actors=g{g}_s{10 + k}_lives"
    st = C14.roam_station(g, f"{c['what']} (EoS {level})", c["song"], c["map"], [1, 2], objects=True)
    if c["talk"]:
        at = "    CJUMP_VAR GROUND_ENTER_LINK"
        st = st.replace(at, "\n".join(f"    SELECT_LIVES group=-1 sector={2 + k}" for k in range(len(c["talk"])))
                        + "\n" + at, 1)
    return body + st, C14.sectors(g, rows)


def add_free_roams(s, rom):
    talk = F.Talk(E.Rom(rom))
    hub = ["script g0_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the station's way in (ch18/station_b.py)",
           "    DEBUGINFO", "    CJUMP_VAR GROUND_ENTER"]
    hub += [f"    COND_EQUAL MAP_{c['map']} {k}" for k, c in enumerate(ROAMS.values())]
    hub += ["    SELECT_MAP SKY_GUILD_B2F   # (no other map of the station is entered: its scenes select theirs)",
            "    JUMP_SCRIPT COMMON_ENTER"]
    for k, g in enumerate(ROAMS):
        hub += [f"  LABEL {k}", f"    JUMP_STATION {g} 0"]
    a = s.index("script g0_s0_station ")
    s = s[:a] + C14.TEAM.replace("ch14_", "ch18_") + "\n" + C16.STAND.replace("ch16_", "ch18_") + "\n" \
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
                    "--chapter18b-station", str(OUT)], check=True)
    s = OUT.read_text()
    for call, why in {**C16.NO_COUNTERPART, **MORE}.items():
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", rf"    # eos: \1 {why}", s)
    s = C16.one_selection(s)
    s = C16.black_screens(s)
    # a scene's closing main_EnterGround: hand back to the event script, don't stop
    s = s.replace("    HALT\n    RET\nend", "    RET\nend")
    # EoS's glowing hum has no converted song; its debug actor is not in the game
    s = re.sub(r"SKY_AMBIENCE song=SKY_GLOWING_NOISE[^\n]*", "BGM_STOP   # EoS BGM_GLOWING_NOISE: not converted", s)
    s = re.sub(r"    actor kind=SKY_LIVES_DEBUG [^\n]*\n", "", s)
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is a placeholder (the event scripts,\n"
                  "# src/data/ground/sky/sky_ch18_events.h, select the scenes' maps).\n"
                  "# Made by tools/event_editor/ch18/station_b.py.")
    # EoS saves at m23a1008's end; the demo ends right there, with its own save
    s, n = re.subn(r'    ASK2 [^\n]*Would you like to save your adventure\?"\n(?:(?!    RET\n).*\n)*?    RET\n(?=end\n\nscript g20_)',
                   "    # eos: CORO_HANYOU_SAVE_FUNC (the demo's end saves)\n    RET\n", s)
    assert n == 1, "m23a1008's save"
    # m23a1003 ends in a white-out; a scene's FADE_IN does not lift it, so the next
    # one (m23a1007) clears the white under its black first
    a = s.index("script g19_s0_station ")
    b = s.index("    FADE_OUT wait=TRUE frames=0\n", a) + len("    FADE_OUT wait=TRUE frames=0\n")
    s = s[:b] + "    FLASH_FROM wait=TRUE kind=PALUTIL_KIND_05 frames=0 color=RGB_U32(0xFF, 0xFF, 0xFF)\n" + s[b:]
    # m23a1007: EoS's station drives the beam and the swimmer itself; translated into the
    # objects' own scripts, their commands must not sit behind the objects' `hold`
    s, n = re.subn(r"(\nscript g19_s\d_obj0_v23p04a\d [^\n]*(?:\n(?!    HALT|end)[^\n]*)*)\n    HALT(?=\n    # eos: the station also sends)",
                   r"\1", s)
    assert n == 2, "m23a1007's objects"
    s = add_free_roams(s, sys.argv[1])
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
