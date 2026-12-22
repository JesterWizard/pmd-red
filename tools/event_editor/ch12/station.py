#!/usr/bin/env python3
"""Chapter 12's station file (documentation/Features/SkyChapter12.md):

    python3 tools/event_editor/ch12/station.py EOS.nds

translates EoS's m14a0901 on and its M15 scenes (eos_import.py
--chapter12-station) into events/sky/scenes/sky_d08p01_scenes.scene (station
gs193) with the hand-made touches below, then checks the names:

  * group 0's map (a placeholder: the event scripts select every map);
  * m15a0601 (the crystals all blue): EoS plays it on the free roam's map
    with the hero and partner where they stand; the scene puts them at EoS's
    marks (a sector of its own) and gives them its commands (looking around,
    turning, backing off), and the free roam's crystals it removes are not
    in the scene (comments);
  * m15a0602's first sparkles loop until supervision_RemoveActing(1): they
    run their loop once and leave at about the same time;
  * m15b1001's top-screen world map (level 4 to 5: "The clouds parted over
    Crystal Crossing...!") and its save (EoS's compulsory save 13, chapter
    12's end) as group 32 (world_map_tail.py);
  * group 0 is the station's way in: MAP_SKY_CRYSTAL_CAVE_DEPTHS (the crystal
    room, EoS D16P31A enter00) plays group 33, its free roam; any other map
    of the station is only played as a scene;
  * group 33, the crystal room (EoS D16P31A enter.sse / enter00 - enter03,
    enter08): the Kangaskhan rock (Storage, Save), the three crystals in the
    colours EoS's $CRYSTAL_COLOR_01 .. 03 hold (SKY_CRYSTAL_COLOR_1 .. 3; a
    sector each, as EoS's layers 13 - 30), touched (script2) they turn to the
    next colour (red, green, purple, orange, yellow, blue), all blue plays
    SKY_CRYSTALS_SOLVED_EVENT (EVENT_M15_06); the partner's talk plays the
    hint (m15a0501, EVENT_M15_05: SKY_CRYSTAL_HINT_EVENT);
  * m15a0501 (the hint) shows the crystals in their colours too (EoS plays it
    over the room's station);
  * EoS's calls with no GBA counterpart as comments (camera_SetDefault: the
    scene ends there; back_SetBackScrollOffset: the view's start;
    camera2_SetEffect: the top screen; supervision_SpecialActing: the screen
    effects as time stops; SetEffect 438 on Chatot: no such effect).
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools/event_editor"))
import world_map_tail  # noqa: E402
OUT = ROOT / "events/sky/scenes/sky_d08p01_scenes.scene"
NO_COUNTERPART = {
    "camera_SetDefault();": "(the camera follows the hero again: the scene ends here)",
    "back_SetBackScrollOffset(": "(the view's start: the GBA starts at the camera)",
    "camera2_SetEffect(": "(the top screen)",
    "supervision_SpecialActing(": "(EoS's screen effects as time stops: no GBA counterpart)",
    "SetEffect<actor ACTOR_NPC_PERAPPU>(438": "(no such effect on the GBA)",
}

# m15a0601: the hero and partner at EoS's marks, with the commands EoS gives them
G15_LIVES = """script g15_s9_player   # EoS actor PLAYER (on the free roam's map in EoS)
    DEBUGINFO
    SELECT_ANIMATION 2
    UPDATE_NAME kind=ACTOR_SELF who=PLAYER id=0x0
    CLEAR_OBJ_FLAGS INTERACT_MASK   # scripted: no collision
    AWAIT_CUE 80
    CALL_SCRIPT LOOK_AROUND_FUNC   # EoS ExecuteCommon(CORO_LOOK_AROUND_FUNC_SERIES)
    SELECT_ANIMATION 2
    AWAIT_CUE_COND 81 0   # done: the station waits for this
    AWAIT_CUE 80
    ROTATE_TO_LIVES speed=4 turn=DIR_TRANS_10 kind=LIVES_KIND_PARTNER   # EoS Turn2DirectionLives(4, 10, ATTENDANT1)
    AWAIT_CUE 80
    WALK_RELATIVE speed=384 dx=0 dy=176   # EoS MovePositionMark(1.5, Position<'m4', 39.5, 50.5>)
    HALT
end

script g15_s9_partner   # EoS actor ATTENDANT1 (on the free roam's map in EoS)
    DEBUGINFO
    SELECT_ANIMATION 2
    UPDATE_NAME kind=ACTOR_SELF who=PARTNER id=0x0
    CLEAR_OBJ_FLAGS INTERACT_MASK   # scripted: no collision
    AWAIT_CUE 82
    CALL_SCRIPT LOOK_AROUND_FUNC   # EoS ExecuteCommon(CORO_LOOK_AROUND_FUNC_SERIES)
    SELECT_ANIMATION 2
    AWAIT_CUE_COND 83 0   # done: the station waits for this
    AWAIT_CUE 82
    ROTATE_TO_LIVES speed=4 turn=DIR_TRANS_10 kind=LIVES_KIND_PLAYER   # EoS Turn2DirectionLives(4, 10, PLAYER)
    AWAIT_CUE_COND 83 0   # done: the station waits for this
    AWAIT_CUE 82
    WALK_RELATIVE speed=384 dx=0 dy=176   # EoS Move2PositionMark(1.5, Position<'m3', 35.5, 50.5>)
    HALT
end

actors g15_s9_lives
    actor kind=0 facing=NORTH x=39.5 y=28.5 script=g15_s9_player   # EoS PLAYER: SetPositionMark m1
    actor kind=34 facing=NORTH x=35.5 y=28.5 script=g15_s9_partner   # EoS ATTENDANT1: SetPositionMark m2
end
"""
G15_STATION = [
    # (the draft's lines, what they become)
    ("""    # TODO eos: supervision_RemoveCommon(13);
    # TODO eos: supervision_RemoveCommon(14);
    # TODO eos: supervision_RemoveCommon(15);
""", """    # eos: supervision_RemoveCommon(13); .. (15): the free roam's blue crystals (not in this scene: layer 1's are)
"""),
    ("""    # TODO eos: SetFunctionAttribute<actor ACTOR_PLAYER>(2);
    # TODO eos: SetFunctionAttribute<actor ACTOR_ATTENDANT1>(2);
    # TODO eos: SetAnimation<actor ACTOR_PLAYER>(2);
    # TODO eos: SetAnimation<actor ACTOR_ATTENDANT1>(2);
    # TODO eos: SetPositionMark<actor ACTOR_PLAYER>(Position<'m1', 39.5, 28.5>);
    # TODO eos: SetPositionMark<actor ACTOR_ATTENDANT1>(Position<'m2', 35.5, 28.5>);
    # TODO eos: SetDirection<actor ACTOR_PLAYER>(DIR_UP);
    # TODO eos: SetDirection<actor ACTOR_ATTENDANT1>(DIR_UP);
""", """    SELECT_LIVES group=-1 sector=9   # EoS SetPositionMark / SetDirection(DIR_UP) of the hero (m1) and partner (m2)
"""),
    ("""    # TODO eos: ExecuteCommon<actor ACTOR_ATTENDANT1>(CORO_LOOK_AROUND_FUNC_SERIES, 0);
    WAIT 15
    # TODO eos: ExecuteCommon<actor ACTOR_PLAYER>(CORO_LOOK_AROUND_FUNC_SERIES, 0);
    # TODO eos: WaitExecuteLives(ACTOR_ATTENDANT1);
    # TODO eos: WaitExecuteLives(ACTOR_PLAYER);
    # TODO eos: SetAnimation<actor ACTOR_PLAYER>(2);
    # TODO eos: SetAnimation<actor ACTOR_ATTENDANT1>(2);
""", """    AWAIT_CUE_COND 82 0   # -> PARTNER: EoS ExecuteCommon(CORO_LOOK_AROUND_FUNC_SERIES)
    WAIT 15
    AWAIT_CUE_COND 80 0   # -> PLAYER: the same
    AWAIT_CUE 83   # <- PARTNER done (EoS WaitExecuteLives)
    AWAIT_CUE 81   # <- PLAYER done
"""),
    ("""    # TODO eos: Turn2DirectionLives<actor ACTOR_ATTENDANT1>(4, 10, ACTOR_PLAYER);
    WAIT 10
    # TODO eos: Turn2DirectionLives<actor ACTOR_PLAYER>(4, 10, ACTOR_ATTENDANT1);
    # TODO eos: WaitExecuteLives(ACTOR_ATTENDANT1);
""", """    AWAIT_CUE_COND 82 0   # -> PARTNER: EoS Turn2DirectionLives(4, 10, PLAYER)
    WAIT 10
    AWAIT_CUE_COND 80 0   # -> PLAYER: EoS Turn2DirectionLives(4, 10, ATTENDANT1)
    AWAIT_CUE 83   # <- PARTNER done (EoS WaitExecuteLives)
"""),
    ("""    # TODO eos: Move2PositionMark<actor ACTOR_ATTENDANT1>(1.5, Position<'m3', 35.5, 50.5>);
    WAIT 10
    # TODO eos: MovePositionMark<actor ACTOR_PLAYER>(1.5, Position<'m4', 39.5, 50.5>);
""", """    AWAIT_CUE_COND 82 0   # -> PARTNER: EoS Move2PositionMark(1.5, m3)
    WAIT 10
    AWAIT_CUE_COND 80 0   # -> PLAYER: EoS MovePositionMark(1.5, m4)
"""),
]


# EoS's colour values (enter01: 0 red, 1 green, 2 purple, 3 orange, 4 yellow, 5 blue)
# -> the object (EoS d16p31a2 .. a7) and its layer for crystal 1 (crystals 2, 3: +1, +2)
COLOURS = [("RED", 19), ("GREEN", 28), ("PURPLE", 16), ("ORANGE", 22), ("YELLOW", 25), ("BLUE", 13)]
CRYSTALS = [(28.5, 29), (37.5, 19), (46.5, 29)]   # EoS layer 0's NULL objects / layers 13 - 31
APPEAR = 40   # sectors 40 - 57: the same, as they appear (EoS SetAnimation(17) once)
GLOW = 31     # sectors 31 - 33: the glow over each crystal (EoS d16p31a8, layer 31)
ROOM = 33     # the crystal room's group


def colour_sector(c, value, appear=False):
    return COLOURS[value][1] + c + (APPEAR - 13 if appear else 0)


def select_colour(c, labels, group="-1", appear=False):
    """Rows that put crystal c's object of its colour (SKY_CRYSTAL_COLOR_c+1) on the map."""
    var = f"SKY_CRYSTAL_COLOR_{c + 1}"
    base, end = labels, labels + 6
    rows = [f"    CJUMP_VAR {var}"] + [f"    COND_EQUAL {v} {base + v}" for v in range(5)] + [f"    JUMP_LABEL {base + 5}"]
    for v in range(6):
        rows += [f"  LABEL {base + v}", f"    SELECT_OBJECTS group={group} sector={colour_sector(c, v, appear)}   # {COLOURS[v][0].lower()}",
                 f"    JUMP_LABEL {end}"]
    rows.append(f"  LABEL {end}")
    return rows


def room(talk):
    g, out = ROOM, []
    hub = ["script g0_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the station's way in (ch12/station.py)",
           "    DEBUGINFO", "    CJUMP_VAR GROUND_ENTER", "    COND_EQUAL MAP_SKY_CRYSTAL_CAVE_DEPTHS 0",
           "    SELECT_MAP SKY_GUILD_B2F   # (no other map of the station is entered: its scenes select theirs)",
           "    JUMP_SCRIPT COMMON_ENTER", "  LABEL 0", f"    JUMP_STATION {g} 0   # the crystal room", "end"]
    # the crystal room's station (EoS D16P31A enter00)
    st = [f"script g{g}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the crystal room (EoS D16P31A enter00)",
          "    DEBUGINFO", "    SELECT_MAP SKY_CRYSTAL_CAVE_DEPTHS",
          "    UPDATE_VARINT CALC_SET PARTNER1_KIND 2   # the partner (lives kind 4) follows the hero",
          "    SELECT_OBJECTS group=-1 sector=1   # the Kangaskhan rock"]
    for c in range(3):
        st += select_colour(c, 100 + 10 * c)
    st += ["    CJUMP_VAR GROUND_ENTER_LINK   # where the hero comes in", "    COND_EQUAL 2 2", "    COND_EQUAL 3 3",
           "    SELECT_LIVES group=-1 sector=4   # EoS layer 1: after the scenes", "    JUMP_LABEL 5",
           "  LABEL 2", "    SELECT_LIVES group=-1 sector=5   # EoS layer 2: by the rock (Continue)", "    JUMP_LABEL 5",
           "  LABEL 3", "    SELECT_LIVES group=-1 sector=6   # where the hint (m15a0501) left them", "  LABEL 5",
           "    BGM_SWITCH SKY_IN_THE_DEPTHS_OF_THE_PIT   # EoS bgm_PlayFadeIn(BGM_IN_THE_DEPTHS_OF_THE_PIT)",
           "    FADE_IN wait=FALSE frames=-1", "    RET", "end", ""]
    out += st
    # the rock (EoS enter08: Storage, Save), as the rest stops' (ch9/camps.py)
    sys.path[:0] = [str(ROOT / "tools/event_editor/ch9")]
    import camps as C
    out += [C.rock_script(talk, g, "D16P31A", "enter08"), ""]
    # the crystals: their idle scripts and the touch (EoS enter01 - enter03). EoS
    # touches invisible objects over them (layer 0's NULL objects, 3x2): kind 15
    # objects here (Red's plain props are no talk targets); a crystal's
    # colour object leaves on its cue (20 + the crystal)
    for c in range(3):
        cue = 20 + c
        leave = [f"    AWAIT_CUE {cue}", "    SELECT_ANIMATION 4   # EoS SetAnimation(18): to white, once",
                 "    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation",
                 "    END_DELETE   # EoS supervision_RemoveCommon: the old colour", "end", ""]
        out += [f"script g{g}_crystal{c + 1}   # crystal {c + 1} at rest; leaves when touched", "    DEBUGINFO",
                "    SELECT_ANIMATION 3   # its colour, held (Red's default, 0x800, loops the appearing)"] + leave
        out += [f"script g{g}_crystal{c + 1}_appear   # crystal {c + 1}'s new colour (EoS SetAnimation(17), WaitAnimation)",
                "    DEBUGINFO", "    SELECT_ANIMATION 3   # EoS SetAnimation(17): from white, once, held",
                "    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation"] + leave
    out += [f"script g{g}_glow   # the glow over the touched crystal (EoS D16P31A8_55: SetAnimation(17), WaitAnimation)",
            "    DEBUGINFO", "    CLEAR_OBJ_FLAGS INTERACT_MASK", "    SELECT_ANIMATION 3   # EoS SetAnimation(17): once",
            "    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation", "    END_DELETE", "end", ""]
    for c in range(3):
        var = f"SKY_CRYSTAL_COLOR_{c + 1}"
        t = [f"script g{g}_touch{c + 1}   # crystal {c + 1} touched (EoS D16P31A enter0{c + 1})", "    DEBUGINFO",
             "    FANFARE_PLAY2 SE_SKY_CRYSTAL_CHANGE   # EoS se_Play(7175)",
             f"    SELECT_OBJECTS group=-1 sector={GLOW + c}   # EoS SetPositionMark / SetAnimation(17) of D16P31A8_55",
             f"    ALERT_CUE {20 + c}   # the old colour goes to white and leaves (EoS SetAnimation(18), WaitAnimation, supervision_RemoveCommon)",
             "    WAIT 16   # (its 14 frames)",
             f"    UPDATE_VARINT CALC_ADD {var} 1   # EoS ${var.replace('SKY_CRYSTAL_COLOR_', 'CRYSTAL_COLOR_0')} += 1",
             f"    JUMPIF_EQUAL {var} 6 1", "    JUMP_LABEL 2", "  LABEL 1",
             f"    UPDATE_VARINT CALC_SET {var} 0   # (after blue, red)", "  LABEL 2"]
        t += select_colour(c, 10, appear=True)
        t += ["    WAIT 30   # EoS WaitAnimation (the new colour)",
              "    JUMPIF_EQUAL SKY_CRYSTAL_COLOR_1 5 20", "    JUMP_LABEL 30", "  LABEL 20",
              "    JUMPIF_EQUAL SKY_CRYSTAL_COLOR_2 5 21", "    JUMP_LABEL 30", "  LABEL 21",
              "    JUMPIF_EQUAL SKY_CRYSTAL_COLOR_3 5 22", "    JUMP_LABEL 30", "  LABEL 22",
              "    EXECUTE_FUNCTION SKY_CRYSTALS_SOLVED_EVENT   # EoS supervision_ExecuteCommon(CORO_EVENT_M15_06)",
              "    HALT", "  LABEL 30", "    JUMP_SCRIPT END_TALK   # EoS CORO_END_TALK", "end", ""]
        out += t
    for who in ("hero", "partner"):
        talk = (["    SET_OBJ_FLAGS 0x80   # a talk target (Red's following partner is none): EoS's partner talk"]
                if who == "partner" else [])
        out += [f"script g{g}_{who}   # as gs181's ch3_{who}", "    DEBUGINFO", "    SELECT_ANIMATION 2"] + talk + [
                "    CALL_SCRIPT WAIT_START_FUNC", "    RET", "end", ""]
    out += [f"script g{g}_hint   # the partner's talk (EoS S00P01A partner2: case 38, CORO_EVENT_M15_05)", "    DEBUGINFO",
            "    EXECUTE_FUNCTION SKY_CRYSTAL_HINT_EVENT   # m15a0501, then this room again", "    HALT", "end", ""]
    sectors = {0: f"    sector station={g}", 1: f"    sector objects=g{g}_s1_objs"}   # 1: the rock, the touches
    out += [f"objects g{g}_s1_objs", f"    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x=27 y=38 script2=g{g}_rock   # EoS D16P31A OBJECT001 (enter08: the rock)"]
    out += [f"    object kind=15 w=3 h=2 x={x} y={y + 1} script2=g{g}_touch{c + 1}   # EoS layer 0's NULL object (enter0{c + 1})"
            for c, (x, y) in enumerate(CRYSTALS)]
    out += ["end", ""]
    for name, (hx, hy), (px, py), sec in (("after the scenes (EoS layer 1)", (37, 53), (37, 57), 4),
                                          ("by the rock (EoS layer 2)", (29, 41), (25, 41), 5),
                                          ("after the hint (m15a0501's layer 0)", (25, 27.5), (25, 22.5), 6)):
        out += [f"actors g{g}_s{sec}_lives", f"    actor kind=0 facing=NORTH x={hx} y={hy} script=g{g}_hero   # {name}",
                f"    actor kind=4 facing=NORTH x={px} y={py} script=g{g}_partner script2=g{g}_hint", "end", ""]
        sectors[sec] = f"    sector actors=g{g}_s{sec}_lives"
    kinds = {"RED": "SKY_OBJ_CRYSTAL_RED", "GREEN": "SKY_OBJ_CRYSTAL_GREEN", "PURPLE": "SKY_OBJ_CRYSTAL_PURPLE",
             "ORANGE": "SKY_OBJ_CRYSTAL_ORANGE", "YELLOW": "SKY_OBJ_CRYSTAL_YELLOW", "BLUE": "SKY_OBJ_CRYSTAL_BLUE"}
    for appear in (False, True):
        for v, (col, _) in enumerate(COLOURS):
            for c, (x, y) in enumerate(CRYSTALS):
                sec = colour_sector(c, v, appear)
                scr = f"g{g}_crystal{c + 1}_appear" if appear else f"g{g}_crystal{c + 1}"
                out += [f"objects g{g}_s{sec}_objs",
                        f"    object kind={kinds[col]} w=3 h=2 x={x} y={y} script={scr}"
                        f"   # crystal {c + 1}, {col.lower()} (EoS layer {COLOURS[v][1] + c})", "end", ""]
                sectors[sec] = f"    sector objects=g{g}_s{sec}_objs"
    for c, (x, y) in enumerate(CRYSTALS):
        out += [f"objects g{g}_s{GLOW + c}_objs", f"    object kind=SKY_OBJ_CRYSTAL_GLOW w=2 h=1 x={x} y={y} script=g{g}_glow"
                f"   # EoS D16P31A8_55 over crystal {c + 1}", "end", ""]
        sectors[GLOW + c] = f"    sector objects=g{g}_s{GLOW + c}_objs"
    rows = [f"sectors g{g}"] + [sectors.get(i, "    sector") for i in range(max(sectors) + 1)] + ["end", ""]
    return "\n".join(hub), "\n".join(out), "\n".join(rows)


def same_named(s):
    """EoS gives an object's commands by its name: every object of that name in
    the layer runs them. The importer sends them to the last one; the others
    (CLEAR_OBJ_FLAGS, HALT) get its script too, without its "done" cues."""
    scripts = {m.group(1): m for m in re.finditer(r"^script (g\d+_s\d+_obj\d+_\w+)   # EoS object (\w+?)_\d+, layer \d+\n(.*?)\nend\n",
                                                  s, re.S | re.M)}
    by = {}
    for name, m in scripts.items():
        g, sec = name.split("_")[:2]
        by.setdefault((g, sec, m.group(2)), []).append(name)
    repl = {}
    for names in by.values():
        if len(names) < 2:
            continue
        busy = [n for n in names if "AWAIT_CUE" in scripts[n].group(3)]
        idle = [n for n in names if n not in busy and scripts[n].group(3).split("\n")[-1].strip() == "HALT"]
        if len(busy) != 1 or not idle:
            continue
        body = [ln for ln in scripts[busy[0]].group(3).split("\n")[1:] if "# done: the station waits" not in ln]
        for n in idle:
            head = scripts[n].group(0).split("\n")[:2]
            repl[n] = "\n".join(head + body) + "\nend\n"
    for n, text in repl.items():
        m = scripts[n]
        s = s.replace(m.group(0), text.replace(scripts[n].group(0).split("\n")[1], scripts[n].group(0).split("\n")[1]), 1)
    return s


def group_bounds(s, g):
    a = s.index(f"\n# group {g}: ")
    b = s.index("\n# group ", a + 1) if f"\n# group {g + 1}: " in s else s.index("\nstations\n", a)
    return a, b


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter12-station", str(OUT)], check=True)
    s = OUT.read_text()
    s = same_named(s)
    for call, why in NO_COUNTERPART.items():
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", rf"    # eos: \1 {why}", s)

    # m15a0601 (group 15): the hero and partner of the free roam
    a, b = group_bounds(s, 15)
    g = s[a:b]
    assert "EoS m15a0601" in g
    for old, new in G15_STATION:
        assert old in g, old[:60]
        g = g.replace(old, new, 1)
    s = s[:a] + g + "\n" + G15_LIVES + s[b:]
    s = re.sub(r"(\nsectors g15\n(?:    sector[^\n]*\n){9})", r"\1", s)
    m = re.search(r"\nsectors g15\n((?:    sector[^\n]*\n)*)end\n", s)
    rows = m.group(1).split("\n")[:-1]
    while len(rows) < 9:
        rows.append("    sector")
    rows = rows[:9] + ["    sector actors=g15_s9_lives"]
    s = s[:m.start(1)] + "\n".join(rows) + "\n" + s[m.end(1):]

    # m15a0602 (group 16): layer 1's sparkles run their loop once, then leave
    # (EoS's supervision_RemoveActing(1), 210 frames in)
    def once(mm):
        body = mm.group(0)
        return re.sub(r"    WAIT 1   # \(a forever loop\)\n    JUMP_LABEL 1\n  LABEL 2\n"
                      r"    # TODO eos: the station also sends this one commands \(below\), which its own coroutine never reaches\n"
                      r"    AWAIT_CUE \d+\n    END_DELETE   # EoS supervision_RemoveActing\(1\)\n",
                      "    END_DELETE   # EoS supervision_RemoveActing(1): its loop once (about the same time)\n", body)
    s = re.sub(r"^script g16_s1_obj\d+_\w+ .*?\nend\n", once, s, flags=re.S | re.M)

    # m15a0501 (group 14, the hint): the crystals in their colours (the room's sectors)
    a = s.index("script g14_s0_station ")
    b = s.index("\nend\n", a)
    st = s[a:b]
    anchor = "    SELECT_ENTITIES group=-1 sector=0   # (its layer 0: who is there)\n"
    assert anchor in st
    extra = []
    for c in range(3):
        extra += select_colour(c, 100 + 10 * c, group=str(ROOM))
    st = st.replace(anchor, anchor + "    # the crystals in their colours (EoS: the room's station's)\n" + "\n".join(extra) + "\n", 1)
    s = s[:a] + st + s[b:]

    # m15b1001 (group 29): the top-screen world map and the save after the scene
    s = world_map_tail.split(s, group=29, new_group=32, select_map="SKY_WORLD_MAP_4", to_end=True)

    # group 0: the station's way in; group 33: the crystal room
    sys.path[:0] = [str(ROOT / "tools/event_editor/ch3")]
    import free_roam as F
    import eos_import as E
    talk = F.Talk(E.Rom(sys.argv[1]))
    hub, body, sectors = room(talk)
    a = s.index("script g0_s0_station ")
    b = s.index("\nend\n", a) + len("\nend")
    s = s[:a] + hub + s[b:]
    anchor = s.index("\nstations\n")
    s = s[:anchor] + "\n# " + "-" * 72 + f"\n# group {ROOM}: the crystal room's free roam (EoS D16P31A)\n# " + "-" * 72 + "\n\n" + body + s[anchor:]
    a = s.index("\nstations\n")
    b = s.index("\nend\n", a)
    s = s[:b] + f"\n    g{ROOM}_s0_station" + s[b:]
    a = s.index("\ngroups\n")
    s = s[:a] + "\n" + sectors + s[a:]
    a = s.index("\ngroups\n")
    b = s.index("\nend", a + 1)
    s = s[:b] + f"\n    g{ROOM}" + s[b:]

    s = s.replace("group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was\n# not translated.",
                  "group 0 is a placeholder (the event scripts, src/data/ground/sky/sky_ch12_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch12/station.py.")
    lines = s.split("\n")
    for i, ln in enumerate(lines):
        mm = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if mm:
            lines[i] = f"    DEBUGINFO line={i + 1}" + (mm.group(1) or "")
    s = "\n".join(lines)
    OUT.write_text(s)
    print(f"{OUT}: {s.count('TODO eos:')} TODO left")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
