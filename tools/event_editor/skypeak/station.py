#!/usr/bin/env python3
"""The station of Sky Peak (documentation/Features/SkyPeak.md):

    python3 tools/event_editor/skypeak/station.py EOS.nds

translates EoS's S31 scripts (eos_import.py --sky-peak-station) into
events/sky/scenes/sky_d13p02_scenes.scene (station gs208) with chapter 16's
hand-made touches (EoS calls with no GBA counterpart as comments, repeated
SELECT_ENTITIES, black screens), then checks the names.
"""
import importlib.util
import re
import subprocess
import sys

import ndspy.rom
from skytemple_files.common.util import get_ppmdu_config_for_rom
from skytemple_files.script.ssa_sse_sss.handler import SsaHandler
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d13p02_scenes.scene"
_spec = importlib.util.spec_from_file_location("ch16_station", ROOT / "tools/event_editor/ch16/station.py")
C16 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(C16)
camps, E, F, C14 = C16.camps, C16.E, C16.F, C16.C14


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
    "main_EnterGround(": "(the event scripts go on: src/data/ground/sky/sky_peak_events.h)",
    "main_EnterDungeon(": "(the event script enters the dungeon)",
    "dungeon_mode(": "(the dungeon's state: the event script)",
    "MovePositionMark<": "(not moved)",
    "SlideHeight(": "(no height on the GBA)",
    "SetFunctionAttribute(": "(an actor attribute: not ported)",
    "ResetFunctionAttribute(": "(an actor attribute: not ported)",
    "SetFunctionAttribute<": "(an actor attribute: not ported)",
    "ResetFunctionAttribute<": "(an actor attribute: not ported)",
    "SetPositionLives<": "(not moved)",
}


EXTRAS = r"(?:ADVENTURE_NPC1|ADVENTURE_NPC2|PLAYER_APPOINT)"


def two_person_team(s):
    """EoS's station clearings also walk whoever else is in the party (PLAYER_APPOINT) and two
    adventurers on their way; none of them says a line. The demake's team is two, so they and
    the waits for them are left out."""
    s = re.sub(r"\nscript g\d+_s\d+_(?:adventure_npc\d|player_appoint)\b.*?\nend\n", "", s, flags=re.S)
    s = re.sub(rf"\n    actor kind=SKY_LIVES_{EXTRAS} [^\n]*", "", s)
    s = re.sub(rf"\n    AWAIT_CUE\w* [^\n]*(?:->|<-) {EXTRAS}[^\n]*", "", s)
    return s.replace("kind=SKY_LIVES_APPOINT", "kind=0")


def no_cleansing_objects(s):
    """EoS's objects for the flower field and Shaymin cleaning the summit (GROUND/d73p41a1-6,
    v37p03a1): selecting them on the GBA resets the game, so they and the waits for them are
    left out."""
    names = r"(?:D73P41A\d|V37P03A\d)"
    s = re.sub(rf"\nscript g\d+_s\d+_obj\d+_{names.lower()}\b.*?\nend\n", "", s, flags=re.S | re.I)
    s = re.sub(r"\nobjects (g\d+_s\d+_objs)\n(?:    object kind=SKY_OBJ_(?:D73P41A|V37P03A)\d[^\n]*\n)+end\n",
               lambda m: f"\n#DROP {m.group(1)}\n", s)
    for name in re.findall(r"#DROP (g\d+_s\d+_objs)", s):
        s = re.sub(rf" objects={name}\b", "", s)
    s = re.sub(r"\n#DROP [^\n]*\n", "", s)
    s = re.sub(rf"\n    AWAIT_CUE\w* [^\n]*(?:->|<-) {names}_\d+[^\n]*", "", s)
    s = re.sub(rf"\n    ALERT_CUE [^\n]*-> {names}_\d+[^\n]*", "", s)
    return s


def station_team(s):
    """EoS's stations get the hero and partner from the free roam the player arrives in, which
    is not here: the scenes get them, behind Shaymin, and the camera is set higher so they
    show above the text box."""
    for m in list(re.finditer(r"^script (g\d+)_s0_station\b.*?^end$", s, re.M | re.S)):
        g, station = m.group(1), m.group(0)
        if not re.search(r"SELECT_MAP SKY_PEAK_(?:STATION|SUMMIT_WAY)", station):
            continue
        lives = re.search(rf"^actors {g}_s0_lives\n(.*?)^end$", s, re.M | re.S)
        if not lives or "kind=0 " in lives.group(1):
            continue
        me = re.search(rf"actor kind=SKY_LIVES_SHEIMI \S+ x=([\d.]+) y=([\d.]+) script=(\w+)", lives.group(1))
        cam = re.search(r"SKY_CAMERA_SET x=(\d+) y=(\d+)", station)
        if not me or not cam:
            continue
        x, y = float(me.group(1)) * 8, float(me.group(2)) * 8
        walk = re.search(rf"^script {me.group(3)}\b.*?^end$", s, re.M | re.S).group(0)
        first = re.search(r"(?:WALK|MOVE)_RELATIVE speed=\d+ dx=(-?\d+) dy=(-?\d+)", walk)
        if first:
            x, y = x + int(first.group(1)), y + int(first.group(2))
        new_station = station.replace(cam.group(0), f"SKY_CAMERA_SET x={cam.group(1)} y={int(cam.group(2)) - 16}")
        s = s.replace(station, new_station)
        team = "".join(f"    actor kind={kind} facing=NORTH x={round((x + dx) / 4) / 2:g} y={round((y + 24) / 4) / 2:g} script={g}_s0_{name}\n"
                       for kind, name, dx in ((0, "player", -14), (34, "partner", 14)))
        scripts = "".join(f"script {g}_s0_{name}   # the free roam's {name}\n    DEBUGINFO\n    SELECT_ANIMATION 2\n"
                          f"    CLEAR_OBJ_FLAGS INTERACT_MASK   # scripted: no collision\n    HALT\nend\n\n"
                          for name in ("player", "partner"))
        s = s.replace(f"actors {g}_s0_lives\n", f"{scripts}actors {g}_s0_lives\n{team}")
    return s


def black_prompts(s):
    """EoS asks "Return to ...?" and "Climb Sky Peak?" over a black screen."""
    return re.sub(r"^script g\d+_s0_station\b.*?^end$",
                  lambda m: m.group(0).replace("    FADE_IN wait=TRUE frames=0\n", "", 1)
                  if re.search(r'ASK2 [^\n]*(?:Return to|Climb)', m.group(0)) else m.group(0),
                  s, flags=re.M | re.S)


# EoS's level of each station map, and the arrival groups that show the free roam's visitors
# (the us31.sss layers their supervision_Station calls load)
LEVELS = {"SKY_SHAYMIN_VILLAGE": "D73P11A", **{f"SKY_PEAK_STATION_{n}": f"D73P2{n}A" for n in range(1, 9)},
          "SKY_PEAK_SUMMIT_WAY": "D73P29A"}
ARRIVALS = {5: [47], 9: None, 12: None, 15: None, 18: None, 20: None, 24: None, 27: None, 36: None}
# The odd stations' stall keepers and the summit way's Delibird are for the free roam
# only: EoS's scenes do not show them.
ROAM_ONLY = ("NPC_PINPUKU", "NPC_WATAKKO", "NPC_DONMERU", "NPC_DERIBAADO")
FACING = {"Down": "SOUTH", "DownRight": "SOUTHEAST", "Right": "EAST", "UpRight": "NORTHEAST", "Up": "NORTH",
          "UpLeft": "NORTHWEST", "Left": "WEST", "DownLeft": "SOUTHWEST"}


def station_details(s, rom_path):
    """The stations' free roam: its Pokemon and props (EoS's enter.sse layers 0 and 10, and on
    arrival the us31.sss layers the script loads), standing still."""
    rom = ndspy.rom.NintendoDSRom.fromFile(rom_path)
    cfg = get_ppmdu_config_for_rom(rom)

    def layers(level, name):
        return SsaHandler.deserialize(rom.getFileByName(f"SCRIPT/{level}/{name}"), scriptdata=cfg.script_data).layer_list

    def place(x):
        p = x.pos
        return f"x={p.x_relative + (0.5 if p.x_offset == 2 else 0):g} y={p.y_relative + (0.5 if p.y_offset == 2 else 0):g}"

    for m in list(re.finditer(r"^script g(\d+)_s0_station\b.*?^end$", s, re.M | re.S)):
        group, station = int(m.group(1)), m.group(0)
        g = f"g{group}"
        level = next((LEVELS[n] for n in re.findall(r"SELECT_MAP (\w+)", station) if n in LEVELS), None)
        if not level or not re.search(rf"^actors {g}_s\d+_lives$", s, re.M):
            continue
        enter = layers(level, "enter.sse")
        found = [] if level == "D73P11A" else [enter[i] for i in (0, 10) if i < len(enter)]
        if group in ARRIVALS:
            roam = layers(level, "us31.sss")
            loaded = ARRIVALS[group] or sorted({int(n) for n in re.findall(r"supervision_Station\((\d+)\)", station)})
            found += [roam[i] for i in loaded if i < len(roam)]
        here = set(re.findall(rf"actor kind=(\S+) [^\n]*script={g}_", s))
        lives, objs, scripts = "", "", ""
        for layer in found:
            for i, x in enumerate(layer.actors):
                name = x.actor.name
                if name.startswith(("PLAYER", "ADVENTURE")) or name in ROAM_ONLY:
                    continue
                sname = f"{g}_s0_roam{len(scripts.split('script ')) - 1}"
                if name == "OBJECT002":
                    objs += f"    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 {place(x)} script={sname}\n"
                else:
                    kind = ("SKY_LIVES_SHEIMI" if name.startswith("NPC_SHEIMI") else
                            C16.E.ACTORS.get(name, (None, "SKY_LIVES_" + name.removeprefix("NPC_")))[1])
                    if kind in here and not re.fullmatch(r"NPC_SHEIMI\d", name):
                        continue
                    facing = FACING[x.pos.direction.name] if x.pos.direction else "SOUTH"
                    lives += f"    actor kind={kind} facing={facing} {place(x)} script={sname}   # EoS {name}\n"
                scripts += (f"script {sname}   # EoS {name}, standing\n    DEBUGINFO\n"
                            f"    CLEAR_OBJ_FLAGS INTERACT_MASK   # scripted: no collision\n    HALT\nend\n\n")
            for x in layer.objects:
                name = x.object.unique_name.rsplit("_", 1)[0]
                if name == "NULL":
                    continue
                sname = f"{g}_s0_roam{len(scripts.split('script ')) - 1}"
                # first in the list is drawn on top (the gondola's rug over its blue mat)
                row = f"    object kind={C16.E.OBJECTS[name]} w=1 h=1 {place(x)} script={sname}\n"
                objs = row + objs if name == "d73p28a9" else objs + row
                scripts += f"script {sname}   # EoS {name}\n    DEBUGINFO\n    HALT\nend\n\n"
        if not scripts:
            continue
        first = re.search(rf"^(sectors {g}\n    sector)([^\n]*)", s, re.M)
        attrs = first.group(2)
        if lives and f" actors={g}_s0_lives" not in attrs:
            attrs = f" actors={g}_s0_lives" + attrs
        if objs:
            attrs = attrs.replace(f"actors={g}_s0_lives", f"actors={g}_s0_lives objects={g}_s0_objs") \
                if f"actors={g}_s0_lives" in attrs else f" objects={g}_s0_objs" + attrs
        s = s[:first.start(2)] + attrs + s[first.end(2):]
        if lives:
            if re.search(rf"^actors {g}_s0_lives$", s, re.M):
                s = s.replace(f"actors {g}_s0_lives\n", f"actors {g}_s0_lives\n{lives}")
            else:
                s = s.replace(m.group(0), f"{m.group(0)}\n\nactors {g}_s0_lives\n{lives}end")
        if objs:
            s = s.replace(m.group(0), f"{m.group(0)}\n\nobjects {g}_s0_objs\n{objs}end")
        s = s.replace(f"script {g}_s0_station", f"{scripts}script {g}_s0_station", 1)
        # a group whose own sector 0 was empty selected nothing
        new = re.search(rf"^script {g}_s0_station\b.*?^end$", s, re.M | re.S).group(0)
        if "SELECT_ENTITIES" not in new:
            s = s.replace(new, re.sub(r"(    SELECT_MAP [^\n]*\n)", r"\1    SELECT_ENTITIES group=-1 sector=0\n", new, 1))
    return s


def world_map(s):
    """EoS marks the Shaymin Village on the world map on its top screen while the message shows:
    the map with the mark, as a cutaway behind the message."""
    return s.replace("    # eos: worldmap_BlinkMark(176); (a world map step: not ported)\n",
                     "    SKY_CUTAWAY cg=WORLD_MAP_SHAYMIN_VILLAGE frames=150   # EoS worldmap_BlinkMark(176)\n")


def clear_of_text(s):
    """The team stands where the text box does not cover it: a station camera that leaves them
    low is moved down, which raises everyone on screen, but never so far that the scene's
    other Pokemon leave the top of it."""
    for m in list(re.finditer(r"^script (g\d+)_s0_station\b.*?^end$", s, re.M | re.S)):
        g, station = m.group(1), m.group(0)
        cam = re.search(r"SKY_CAMERA_SET x=\d+ y=(\d+)", station)
        team = re.findall(rf"actor kind=(?:0|34) [^\n]* y=([\d.]+) script={g}_\w+", s)
        if not cam or not team or not re.search(r"SELECT_MAP SKY_PEAK_STATION", station):
            continue
        low = max(int(float(y) * 8) for y in team) - int(cam.group(1))
        if not 100 < low < 200:
            continue
        others = [int(float(y) * 8) for y in re.findall(rf"actor kind=\S+ [^\n]* y=([\d.]+) script={g}_\w+", s)]
        move = max(0, min(low - 96, min(others) - 24 - int(cam.group(1))))
        s = s.replace(station, re.sub(r"(SKY_CAMERA_SET x=\d+ y=)(\d+)",
                                      lambda c: f"{c.group(1)}{int(c.group(2)) + move}", station, count=1))
    return s


def summit_haze(s):
    """The fouled summit is seen through a violet haze (the demake's own tint, text boxes
    untouched), lifted as the scene leaves it."""
    out = []
    for block in re.split(r"(?m)^(?=script )", s):
        if "SELECT_MAP SKY_PEAK_SUMMIT_SLUDGE" in block:
            on = False
            lines = []
            for line in block.split("\n"):
                sel = re.match(r"\s+SELECT_MAP (\w+)", line)
                if sel and on and sel.group(1) != "SKY_PEAK_SUMMIT_SLUDGE":
                    lines.append("    SKY_VISION_TINT FALSE")
                    on = False
                lines.append(line)
                if sel and sel.group(1) == "SKY_PEAK_SUMMIT_SLUDGE" and not on:
                    lines.append("    SKY_VISION_TINT SKY_VISION_TINT_VIOLET   # the haze")
                    on = True
            if on:
                end = max(i for i, l in enumerate(lines) if l == "end")
                if lines[end - 1].strip() in ("RET", "HALT"):
                    end -= 1
                lines.insert(end, "    SKY_VISION_TINT FALSE")
            block = "\n".join(lines)
        out.append(block)
    return "".join(out)


def team_marks(s):
    """EoS's SetPositionMark / SetDirection on the hero and partner: put them there."""
    pat = (r"    # TODO eos: SetPositionMark<actor ACTOR_PLAYER>\(Position<'m\d+', ([\d.]+), ([\d.]+)>\);\n"
           r"    # TODO eos: SetPositionMark<actor ACTOR_ATTENDANT1>\(Position<'m\d+', ([\d.]+), ([\d.]+)>\);\n"
           r"    # TODO eos: SetDirection<actor ACTOR_PLAYER>\(DIR_UP\);\n"
           r"    # TODO eos: SetDirection<actor ACTOR_ATTENDANT1>\(DIR_UP\);\n")
    return re.sub(pat, lambda m: "".join(
        f"    SKY_SET_LIVES_POS who={who} x={m[2 * who + 1]} y={m[2 * who + 2]} dir=NORTH   # EoS SetPositionMark\n"
        for who in (0, 1)), s)


def asked_menu(s):
    """A menu EoS opens under its question's message: the message becomes the menu's question."""
    pat = (r'    MSG_NPC who=(\w+) (text="[^\n]*")\n((?:  LABEL \d+\n)+)'
           r'    # TODO eos: a menu without a question before it\n'
           r'    ASK2 flag=FALSE default=-1 who=-1 text=""\n')
    return re.sub(pat, lambda m: f"{m[3]}    ASK2 flag=FALSE default=-1 who={m[1]} {m[2]}\n", s)


def fog_effects(s):
    """EoS's summit weather and screen effects, translated (src/sky_fog.c):
    back_SetWeather(11) and supervision_SpecialActing(34) on the fouled
    summit are the drifting haze (SKY_FOG, replacing the violet tint stand-in,
    lifted as a scene leaves the sludge); back_SetEffect(17, 180) at the
    cleansing is SKY_SLUDGE_SPARKLE; supervision_SpecialActing(16, 20, 120)
    over the restored sky is SKY_STAR, and its (3, 0, 0) stop ends it."""
    s = s.replace("    # TODO eos: back_SetWeather(11);\n    # eos: supervision_SpecialActing(34, 0, 0); (EoS's special effect: not ported)\n",
                  "    SKY_FOG TRUE   # EoS back_SetWeather(11) / supervision_SpecialActing(34, 0, 0): the summit haze\n")
    s = s.replace("    # TODO eos: back_SetWeather(11);\n",
                  "    SKY_FOG TRUE   # EoS back_SetWeather(11): the summit haze\n")
    s = s.replace("    # eos: back_SetEffect(17, 180); (a screen effect: not ported)\n",
                  "    SKY_SLUDGE_SPARKLE 180   # EoS back_SetEffect(17, 180)\n")
    s = s.replace("    # eos: supervision_SpecialActing(16, 20, 120); (EoS's special effect: not ported)\n",
                  "    SKY_STAR 120   # EoS supervision_SpecialActing(16, 20, 120)\n")
    s = s.replace("    # eos: supervision_SpecialActing(3, 0, 0); (EoS's special effect: not ported)\n",
                  "    SKY_STAR 0   # EoS supervision_SpecialActing(3, 0, 0): the star ends\n")
    out = []
    for block in re.split(r"(?m)^(?=script )", s):
        if "SELECT_MAP SKY_PEAK_SUMMIT_SLUDGE" in block:
            on = False
            lines = []
            for line in block.split("\n"):
                sel = re.match(r"\s+SELECT_MAP (\w+)", line)
                if sel and on and sel.group(1) != "SKY_PEAK_SUMMIT_SLUDGE":
                    lines.append("    SKY_FOG FALSE")
                    on = False
                lines.append(line)
                if sel and sel.group(1) == "SKY_PEAK_SUMMIT_SLUDGE":
                    on = True
            if on:
                end = max(i for i, l in enumerate(lines) if l == "end")
                if lines[end - 1].strip() in ("RET", "HALT"):
                    end -= 1
                lines.insert(end, "    SKY_FOG FALSE")
            block = "\n".join(lines)
        out.append(block)
    return "".join(out)


# --------------------------------------------------------------- free roams
# Groups 53..63 (station gs208): the village, the eight station clearings,
# the summit way and the crossroads, as free roams (EoS's us31 stations):
# walking, talking (the us31/enterNN talks, specialised by scenario), the
# Kangaskhan Rock, the stations' item-exchange Pokémon (their enterNN
# talks), Drifblim's Gondola and the village's signs. The way on (upper
# exit) asks "Would you like to go on?" (EoS's enter01) or, in the village,
# s31a0401's question; the way back asks with the return scene's question
# (asked here, in the roam, as EoS asks it over black; "No" stays). The
# event scripts (src/data/ground/sky/sky_peak_events.h) play the stripped
# prompt scenes (groups 65..75) and the arrivals, the dungeons between
# them left out.

ROAMS = [
    dict(g=53, level="D73P11A", map="SKY_SHAYMIN_VILLAGE", song="SKY_SHAYMIN_VILLAGE", what="Shaymin Village",
         upper=("prompt", 7), lower=("prompt", 6), upper_area=(13, 4, 35, 12), lower_area=(21, 4, 30, 56),
         links={1: 1, 2: 3, 3: 4, 4: 2}, gondola=0, village=True),
    dict(g=54, level="D73P21A", map="SKY_PEAK_STATION_1", song="SKY_SKY_PEAK_FOREST", what="Sky Peak 1st Station Clearing",
         upper=("enter01",), lower=("prompt", 10), upper_area=(9, 4, 24, 14), lower_area=(9, 4, 24, 48),
         links={1: 1, 2: 4, 3: 6}),
    dict(g=55, level="D73P22A", map="SKY_PEAK_STATION_2", song="SKY_SKY_PEAK_CAVE", what="Sky Peak 2nd Station Clearing",
         upper=("enter01",), lower=("prompt", 13), upper_area=(9, 4, 24, 14), lower_area=(9, 4, 24, 48),
         links={1: 1, 2: 4, 3: 6, 4: 2}, gondola=1),
    dict(g=56, level="D73P23A", map="SKY_PEAK_STATION_3", song="SKY_SKY_PEAK_PRAIRIE", what="Sky Peak 3rd Station Clearing",
         upper=("enter01",), lower=("prompt", 16), upper_area=(9, 4, 24, 14), lower_area=(9, 4, 24, 48),
         links={1: 1, 2: 4, 3: 6}),
    dict(g=57, level="D73P24A", map="SKY_PEAK_STATION_4", song="SKY_SKY_PEAK_PRAIRIE", what="Sky Peak 4th Station Clearing",
         upper=("enter01",), lower=("prompt", 19), upper_area=(9, 4, 24, 14), lower_area=(9, 4, 24, 48),
         links={1: 1, 2: 4, 3: 6, 4: 2}, gondola=2),
    dict(g=58, level="D73P25A", map="SKY_PEAK_STATION_5", song="SKY_SKY_PEAK_PRAIRIE", what="Sky Peak 5th Station Clearing",
         upper=("enter01",), lower=("prompt", 49), upper_area=(9, 4, 24, 11), lower_area=(9, 4, 24, 45),
         links={1: 1, 2: 4, 3: 6}),
    dict(g=59, level="D73P26A", map="SKY_PEAK_STATION_6", song="SKY_SKY_PEAK_SNOWFIELD", what="Sky Peak 6th Station Clearing",
         upper=("enter01",), lower=("prompt", 25), upper_area=(9, 4, 24, 14), lower_area=(9, 4, 24, 48),
         links={1: 1, 2: 4, 3: 6, 4: 2}, gondola=3),
    dict(g=60, level="D73P27A", map="SKY_PEAK_STATION_7", song="SKY_SKY_PEAK_SNOWFIELD", what="Sky Peak 7th Station Clearing",
         upper=("enter01",), lower=("prompt", 28), upper_area=(9, 4, 24, 11), lower_area=(9, 4, 24, 45),
         links={1: 1, 2: 4, 3: 6}),
    dict(g=61, level="D73P28A", map="SKY_PEAK_STATION_8", song="SKY_SKY_PEAK_SNOWFIELD", what="Sky Peak 8th Station Clearing",
         upper=("enter01",), lower=("prompt", 34), upper_area=(16, 4, 21, 11), lower_area=(17, 4, 20, 46),
         links={1: 1, 2: 4, 3: 6}),
    dict(g=62, level="D73P29A", map="SKY_PEAK_SUMMIT_WAY", song="SKY_SKY_PEAK_FINAL_PASS", what="Sky Peak summit way",
         upper=("enter01",), lower=("prompt", 37), upper_area=(9, 4, 24, 11), lower_area=(9, 4, 24, 45),
         links={1: 1, 2: 4, 3: 6}),
    dict(g=63, level="P01P01A", map="SKY_CROSSROADS_PEAK", song="SKY_TREASURE_TOWN", what="the crossroads",
         upper=("crossroads",), lower=("crossroads_south",), upper_area=(10, 2, 22, 2), lower_area=(45, 3, 5, 54),
         links={1: 1, 2: 2}),
]
# the prompt scenes with their questions asked in the free roam instead:
# new group -> EoS group (the village's climb and town prompts, each station's
# return prompt; the 5th station's is s31a3801, its only return prompt)
STRIPPED = {65: 7, 66: 6, 67: 10, 68: 13, 69: 16, 70: 19, 71: 25, 72: 49, 73: 28, 74: 34, 75: 37}
# Drifblim's destinations (EoS enterNN gondola scripts): index, menu label,
# confirm line; unlocked at the scenario that clearing is first reached
GONDOLA_DESTS = [(0, "Shaymin Village", "To the Shaymin Village?"),
                 (1, "Sky Peak 2nd Station Clearing", "Sky Peak 2nd Station Clearing?"),
                 (2, "Sky Peak 4th Station Clearing", "Sky Peak 4th Station Clearing?"),
                 (3, "Sky Peak 6th Station Clearing", "Sky Peak 6th Station Clearing?")]
GONDOLA_UNLOCK = {1: 15, 2: 19, 3: 23}


def ask_lines(s, g):
    """Group g's question (ASK2..CHOICE..JUMP_LABEL) and its Yes/No labels."""
    a = s.index(f"script g{g}_s0_station ")
    body = s[a:s.index("\nend\n", a)].split("\n")
    i = next(k for k, ln in enumerate(body) if ln.strip().startswith("ASK2"))
    j = next(k for k in range(i, len(body)) if body[k].strip().startswith("JUMP_LABEL"))
    lines = body[i:j + 1]
    text = "\n".join(lines)
    yes = int(re.search(r'CHOICE label=(\d+) text="Yes"', text).group(1))
    no = int(re.search(r'CHOICE label=(\d+) text="No"', text).group(1))
    return lines, yes, no


def getout_prompt(g, name, what, s, src_group, event):
    lines, yes, no = ask_lines(s, src_group)
    out = [f"script g{g}_{name} control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # {what}",
           "    DEBUGINFO", "    FADE_OUT wait=TRUE frames=0   # EoS asks over black"] + lines + [
           f"  LABEL {yes}", "    TEXTBOX_CLEAR", f"    EXECUTE_FUNCTION {event}   # the event script goes on",
           "    HALT", f"  LABEL {no}", "    TEXTBOX_CLEAR", "    FADE_IN wait=TRUE frames=30",
           "    JUMP_SCRIPT END_TALK", "end", ""]
    return "\n".join(out)


def getout_go_on(g):
    """The upper exit's generic question (EoS enter01: "Would you like to go on?")."""
    return "\n".join([
        f"script g{g}_upper control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS {''}enter01: the way on",
        "    DEBUGINFO", "    FADE_OUT wait=TRUE frames=0   # EoS asks over black",
        '    ASK2 flag=FALSE default=-1 who=-1 text="{CENTER_ALIGN}Would you like to go on?"',
        '    CHOICE label=0 text="Yes"', '    CHOICE label=1 text="No"', "    JUMP_LABEL 0",
        "  LABEL 0", "    TEXTBOX_CLEAR", "    EXECUTE_FUNCTION SKY_PEAK_CLIMB_EVENT   # the event script goes on",
        "    HALT", "  LABEL 1", "    TEXTBOX_CLEAR", "    FADE_IN wait=TRUE frames=30",
        "    JUMP_SCRIPT END_TALK", "end", ""])


def gondola_script(g, cur):
    """Drifblim's gondola (EoS enterNN): the destination menu (unlocked by
    scenario, the current stop left out), the confirm, and the ride
    (SKY_PEAK_GONDOLA_EVENT by EVENT_LOCAL)."""
    def menu(dests):
        out = ['    ASK2 flag=FALSE default=-1 who=TALK_A text=""']
        for idx, label, _ in dests:
            out.append(f'    CHOICE label={50 + idx} text="{label}"')
        out.append('    CHOICE label=90 text="Cancel"')
        out.append("    JUMP_LABEL 90   # (B / no choice: Cancel)")
        return out

    def subset(unlock):
        return [d for d in GONDOLA_DESTS if d[0] != cur and GONDOLA_UNLOCK.get(d[0], 0) <= unlock]

    out = [f"script g{g}_gondola   # EoS Drifblim's Gondola (enterNN)",
           "    DEBUGINFO",
           "    UPDATE_NAME kind=ACTOR_TYPE who=TALK_A id=SKY_LIVES_DRIFBLIM   # the text names it",
           "    WAIT 1", "  LABEL 0",
           '    MSG_NPC who=TALK_A text=" Hi!\\nThis is Drifblim\'s Gondola.\\nWhere would you like to go?"',
           "    JUMPIF_SCENE_GT SCENARIO_MAIN 29 22 40", "    JUMPIF_SCENE_GT SCENARIO_MAIN 29 18 30",
           "    JUMPIF_SCENE_GT SCENARIO_MAIN 29 14 20"]
    out += menu(subset(0)) + ["  LABEL 20"]
    out += menu(subset(15)) + ["  LABEL 30"]
    out += menu(subset(19)) + ["  LABEL 40"]
    out += menu(subset(23)) + ["  LABEL 90",
           '    MSG_NPC who=TALK_A text=" Thank you for your patronage."',
           "    TEXTBOX_CLEAR", "    JUMP_SCRIPT END_TALK"]
    for idx, _label, confirm in GONDOLA_DESTS:
        out += [f"  LABEL {50 + idx}",
                f'    MSG_NPC who=TALK_A text=" {confirm}"',
                '    ASK2 flag=FALSE default=-1 who=TALK_A text=""',
                '    CHOICE label=%d text="Yes"' % (60 + idx),
                '    CHOICE label=0 text="No"', "    JUMP_LABEL 0   # (B / no choice)",
                f"  LABEL {60 + idx}",
                f"    UPDATE_VARINT CALC_SET EVENT_LOCAL {idx}",
                '    MSG_NPC who=TALK_A text=" Now...here we go!"',
                "    TEXTBOX_CLEAR",
                "    EXECUTE_FUNCTION SKY_PEAK_GONDOLA_EVENT   # the event script goes on",
                "    HALT"]
    out += ["end", ""]
    return "\n".join(out)


def sign_scripts(g):
    """The village's signs (EoS enter17/enter22): Chimecho's assembly post and
    the mountain path notice."""
    return "\n".join([
        f"script g{g}_sign_assembly   # EoS D73P11A enter17: the assembly post sign",
        "    DEBUGINFO", "    WAIT 1",
        '    MSG_INSTANT text="{CENTER_ALIGN}- Assembly Post -\\n{CENTER_ALIGN}For service, please ring bell!\\n{CENTER_ALIGN}-Chimecho"',
        '    MSG_INSTANT text="{CENTER_ALIGN}Ring the bell and\\n{CENTER_ALIGN}summon Chimecho?"',
        '    ASK2 flag=FALSE default=-1 who=-1 text=""',
        '    CHOICE label=0 text="Yes"', '    CHOICE label=1 text="No"', "    JUMP_LABEL 1",
        "  LABEL 0", "    TEXTBOX_CLEAR", "    UPDATE_VARINT CALC_SET EVENT_LOCAL 9",
        "    EXECUTE_FUNCTION SKY_PEAK_GONDOLA_EVENT   # s31a4001, at the post",
        "    HALT", "  LABEL 1", "    TEXTBOX_CLEAR", "    JUMP_SCRIPT END_TALK", "end", "",
        f"script g{g}_sign_path   # EoS D73P11A enter22: the mountain path sign",
        "    DEBUGINFO", "    WAIT 1",
        '    MSG_INSTANT text="{CENTER_ALIGN}Sky Peak Mountain Path"',
        "    JUMP_SCRIPT END_TALK", "end", ""])


def station_layers_at(talk, level, sub):
    """The us31 layers EoS's us3100 setup loads at scenario (29, sub)."""
    text = talk.load(level, "us3100")
    segs = [(int(m.group(1)), m.start()) for m in re.finditer(r">=\s*\[29,\s*(\d+)\]", text)]
    for i, (thr, pos) in enumerate(segs):
        if sub >= thr:
            end = segs[i + 1][1] if i + 1 < len(segs) else len(text)
            return [n for n in (int(x) for x in re.findall(r"supervision_Station\((\d+)\)", text[pos:end])) if n > 0]
    if segs:
        thr, pos = segs[-1]
        return [n for n in (int(x) for x in re.findall(r"supervision_Station\((\d+)\)", text[pos:])) if n > 0]
    return []


def ssa_layers(rom, level, fname):
    return SsaHandler.deserialize(rom.getFileByName(f"SCRIPT/{level}/{fname}"),
                                  scriptdata=get_ppmdu_config_for_rom(rom).script_data).layer_list


def ssa_place(x):
    p = x.pos
    return (p.x_relative + (0.5 if p.x_offset == 2 else 0), p.y_relative + (0.5 if p.y_offset == 2 else 0))


TABLE_SPECIALS = ("PROCESS_SPECIAL_COUNT_TABLE_ITEM_TYPE_IN_BAG", "PROCESS_SPECIAL_REMOVE_TABLE_ITEMS_TYPE_IN_BAG",
                  "PROCESS_SPECIAL_ADD_TABLE_ITEM_TO_BAG", "PROCESS_SPECIAL_IS_BAG_FULL",
                  "PROCESS_SPECIAL_COUNT_ITEM_TYPE_IN_BAG", "PROCESS_SPECIAL_REMOVE_ITEMS_TYPE_IN_BAG",
                  "PROCESS_SPECIAL_SEND_SKY_GIFT_TO_GUILDMASTER")


def truncate_exchange(body):
    """The stations' item exchanges and the Sky Gift sending (EoS's item
    tables: no GBA counterpart, as chapter 3's swap shop): keep the talk up
    to the exchange, then the notice. Jumps into the cut region go to the
    notice too."""
    lines = body.split("\n")
    cut = next((k for k, ln in enumerate(lines)
                if ln.strip().startswith("# TODO eos:") and any(t in ln for t in TABLE_SPECIALS)), None)
    if cut is None:
        return body
    keep = lines[:cut]
    defined = {int(m.group(1)) for ln in keep for m in [re.match(r"  LABEL (\d+)\s*(?:#.*)?$", ln)] if m}
    gone = {int(m.group(1)) for ln in lines[cut:] for m in [re.match(r"  LABEL (\d+)\s*(?:#.*)?$", ln)] if m} - defined

    def redir(m):
        return m.group(1) + ("250" if int(m.group(2)) in gone else m.group(2)) + m.group(3)

    pats = [r"(\blabel=)(\d+)(\b.*)?$", r"^(    JUMP_LABEL )(\d+)(\s*(?:#.*)?)$",
            r"^(    COND_EQUAL \S+ )(\d+)(\s*(?:#.*)?)$",
            r"^(    JUMPIF_SCENE_EQ \S+ \S+ \S+ )(\d+)(\s*(?:#.*)?)$",
            r"^(    JUMPIF_SCENE_GT \S+ \S+ \S+ )(\d+)(\s*(?:#.*)?)$",
            r"^(    JUMPIF_EQUAL \S+ \S+ )(\d+)(\s*(?:#.*)?)$",
            r"^(    JUMPIF_ARRAY \S+ \S+ )(\d+)(\s*(?:#.*)?)$"]
    out = []
    for ln in keep:
        for p in pats:
            ln2 = re.sub(p, redir, ln)
            if ln2 != ln:
                ln = ln2
                break
        out.append(ln)
    out += ["  LABEL 250", "    TEXTBOX_CLEAR",
            '    MSG_INSTANT text="{CENTER_ALIGN}This service is not in this demo."',
            "    JUMP_SCRIPT END_TALK", "end"]
    return "\n".join(out)


class TalkCache:
    """One generated talk script per distinct (content, speaker kind), reused
    across groups (the us31 talks repeat from level to level)."""

    def __init__(self, talk):
        self.talk = talk
        self.by_key = {}
        self.scripts = []

    def take(self):
        """The scripts generated since the last take (to emit before the
        actors that use them)."""
        out, self.scripts = self.scripts, []
        return out

    def script_for(self, g, level, src, npc):
        import hashlib
        kind = C16.E.ACTORS.get(npc, (None, "SKY_LIVES_" + npc.removeprefix("NPC_")))[1]
        key = (hashlib.sha1(self.talk.load(level, src).encode()).hexdigest(), kind)
        if key in self.by_key:
            return self.by_key[key]
        name = f"g{g}_talk_{src}"
        try:
            body = "\n".join(self.talk.script(name, level, src, npc))
            # kinds the talk binder names by their EoS name (SKY_LIVES_NPC_X
            # for the kinds sky_story.h spells without the prefix), and turns
            # to the appointed Shaymin (the demake's team is two: not turned)
            body = body.replace("SKY_LIVES_NPC_", "SKY_LIVES_")
            body = "\n".join("    # eos: (the turn to the appointed Shaymin: not ported)"
                             if "SKY_LIVES_APPOINT" in ln else ln for ln in body.split("\n"))
            body = body.replace("item None", "item")
            body = truncate_exchange(body)
            body = C16.renumber(body)   # labels are bytes: 900.. as 0..
        except Exception as ex:
            print(f"talk {level} {src} ({npc}) failed: {ex!r} (stands silent)")
            self.by_key[key] = "peak_stand"
            return "peak_stand"
        self.by_key[key] = name
        self.scripts.append(body + "\n")
        return name


def cast_rows(cache, g, cfg, talk, rom, layers):
    """The free roam's actors: EoS's enter layer 0 and the us31 layers its
    setup loads, each with its talk (enterNN / us31NN by script_id). The
    appointed Shaymin and the adventurers are left out, as in the scenes."""
    level = cfg["level"]
    rows, seen = [], set()

    def add(fname, layer_list, idxs):
        for li in idxs:
            if li >= len(layer_list):
                continue
            for x in layer_list[li].actors:
                name = x.actor.name
                if name.startswith(("PLAYER", "ADVENTURE")) or name in ("OBJECT002", "NPC_SHEIMI"):
                    continue
                px, py = ssa_place(x)
                if (name, px, py) in seen:
                    continue
                seen.add((name, px, py))
                kind = C16.E.ACTORS.get(name, (None, "SKY_LIVES_" + name.removeprefix("NPC_")))[1]
                facing = FACING[x.pos.direction.name] if x.pos.direction else "SOUTH"
                script2 = "peak_stand"
                if name == "NPC_FUWARAIDO" and "gondola" in cfg:
                    script2 = f"g{g}_gondola"
                elif x.script_id >= 0:
                    src = f"enter{x.script_id:02d}" if fname == "enter.sse" else f"us31{x.script_id:02d}"
                    script2 = cache.script_for(g, level, src, name)
                rows.append(f"    actor kind={kind} facing={facing} x={px:g} y={py:g} script=peak_stand "
                            f"script2={script2}   # EoS {level} {fname} L{li} {name}")

    add("enter.sse", ssa_layers(rom, level, "enter.sse"), [0])
    try:
        us = station_layers_at(talk, level, 19)
    except Exception:
        us = []
    add("us31.sss", ssa_layers(rom, level, "us31.sss"), us)
    return rows


def link_places(rom, level, links):
    """(hero, partner) places per GROUND_ENTER_LINK, from EoS's enter layers."""
    layers = ssa_layers(rom, level, "enter.sse")
    out = {}
    for link, li in links.items():
        if li >= len(layers):
            continue
        hero = partner = None
        for x in layers[li].actors:
            if x.actor.name in ("PLAYER", "PLAYER_APPOINT"):
                hero = x
            elif x.actor.name == "ATTENDANT1":
                partner = x
        if hero is None:
            continue
        hx, hy = ssa_place(hero)
        hf = FACING[hero.pos.direction.name] if hero.pos.direction else "SOUTH"
        if partner is not None:
            px, py = ssa_place(partner)
            pf = FACING[partner.pos.direction.name] if partner.pos.direction else "SOUTH"
        else:
            px, py, pf = hx - 4, hy + 2, hf
        out[link] = ((hx, hy, hf), (px, py, pf))
    return out


def rock_src(rom, level):
    """The Kangaskhan Rock's enterNN (OBJECT002's script_id), or None."""
    for li in (0, 10):
        layers = ssa_layers(rom, level, "enter.sse")
        if li >= len(layers):
            continue
        for x in layers[li].actors:
            if x.actor.name == "OBJECT002" and x.script_id >= 0:
                px, py = ssa_place(x)
                return f"enter{x.script_id:02d}", (px, py)
    return None, None


def events_data(g, level, entries):
    out = ["```c", f"/* EoS {level} enter.sse: the way on and back */",
           f"static const struct GroundEventData s_gs208_g{g}_s0_evts[] = {{"]
    for (w, h, x, y), sref in entries:
        out.append(f"    {{ {w}, {h}, 0, 0, {{ {x}, {y}, 0, 0 }}, &s_gs208_{sref}_sref }},")
    out += ["};", "```", ""]
    return "\n".join(out)


def roam_station(g, cfg):
    rows = [f"script g{g}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # {cfg['what']} (EoS {cfg['level']})",
            "    DEBUGINFO", f"    SELECT_MAP {cfg['map']}",
            "    UPDATE_VARINT CALC_SET PARTNER1_KIND 2   # the partner (lives kind 4) follows the hero"]
    if cfg.get("objects"):
        rows.append("    SELECT_OBJECTS group=-1 sector=1   # the rock, the props")
    if cfg.get("village"):
        rows += ["    JUMPIF_SCENE_GT SCENARIO_MAIN 29 30 90   # EoS us3100: after the summit the village's folk are gone",
                 "    SELECT_LIVES group=-1 sector=2", "    JUMP_LABEL 91", "  LABEL 90",
                 "    SELECT_LIVES group=-1 sector=3", "  LABEL 91"]
    else:
        rows.append("    SELECT_LIVES group=-1 sector=2   # EoS enter.sse + the station's layers")
    rows += ["    CJUMP_VAR GROUND_ENTER_LINK   # where the hero comes in", "    COND_EQUAL 0 99"]
    rows += [f"    COND_EQUAL {k} {k}" for k in sorted(cfg["links"]) if k != 1]
    rows += ["    JUMP_LABEL 1"]
    for k in sorted(cfg["links"]):
        rows += [f"  LABEL {k}", f"    SELECT_LIVES group=-1 sector={9 + k}", "    JUMP_LABEL 100"]
    rows += ["  LABEL 99", "    SELECT_LIVES group=-1 sector=10",
             "    SKY_TEAM_POS mode=2   # the scene's places (SKY_CH3_FREE_ROAM_KEEP)", "  LABEL 100",
             "    SELECT_EVENTS -1 0   # the ways on and back", f"    BGM_SWITCH {cfg['song']}",
             "    FADE_IN wait=FALSE frames=-1", "    RET", "end", ""]
    return "\n".join(rows)


def free_roam(s, cache, talk, rom, cfg):
    g, level = cfg["g"], cfg["level"]
    out, evts = [], []
    if cfg["upper"][0] == "prompt":
        out.append(getout_prompt(g, "upper", f"EoS {level}: the way on (s31a0401's question)", s,
                                 cfg["upper"][1], "SKY_PEAK_CLIMB_EVENT"))
    elif cfg["upper"][0] == "enter01":
        out.append(getout_go_on(g).replace("EoS enter01", f"EoS {level} enter01"))
    else:   # the crossroads' north way back to the village
        out.append("\n".join([f"script g{g}_upper control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS {level}: back to the village",
                              "    DEBUGINFO", "    UPDATE_VARINT CALC_SET EVENT_LOCAL 0",
                              "    EXECUTE_FUNCTION SKY_PEAK_RETURN_EVENT", "    HALT", "end", ""]))
    evts.append((cfg["upper_area"], f"g{g}_upper"))
    if cfg["lower"][0] == "prompt":
        out.append(getout_prompt(g, "lower", f"EoS {level}: the way back", s,
                                 cfg["lower"][1], "SKY_PEAK_RETURN_EVENT"))
    elif cfg["lower"][0] == "crossroads_south":
        out.append("\n".join([f"script g{g}_lower control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS {level}: to Treasure Town",
                              "    DEBUGINFO", "    UPDATE_VARINT CALC_SET EVENT_LOCAL 1",
                              "    EXECUTE_FUNCTION SKY_PEAK_RETURN_EVENT", "    HALT", "end", ""]))
    evts.append((cfg["lower_area"], f"g{g}_lower"))
    out.append(events_data(g, level, evts))
    # the rock
    src, rockpos = rock_src(rom, level)
    objs = []
    if src:
        out.append(camps.rock_script(talk, g, level, src) + "\n")
        objs.append(f"    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x={rockpos[0]:g} y={rockpos[1]:g} "
                    f"script2=g{g}_rock   # EoS {level} {src} (the rock)")
    # the station props (EoS enter layer 10)
    layers = ssa_layers(rom, level, "enter.sse")
    if len(layers) > 10:
        props = []
        for x in layers[10].objects:
            name = x.object.unique_name.rsplit("_", 1)[0]
            if name == "NULL" or name not in C16.E.OBJECTS:
                continue
            px, py = ssa_place(x)
            sname = f"g{g}_prop{len(props)}"
            row = (f"    object kind={C16.E.OBJECTS[name]} w={x.hitbox_w} h={x.hitbox_h} x={px:g} y={py:g} "
                   f"script={sname}   # EoS {level} {name}")
            if "gondola" in cfg and (px, py) == (18, 29):
                # the gondola's pad (EoS's enter29 there): talking to it rides too
                row = row.replace(f"script={sname}", f"script={sname} script2=g{g}_gondola")
            props.append(row if name != "d73p28a9" else "@TOP@" + row)
            out.append(f"script {sname}   # EoS {level} {name}\n    DEBUGINFO\n    HALT\nend\n")
        objs += [r[5:] if r.startswith("@TOP@") else r for r in props if r.startswith("@TOP@")]
        objs += [r for r in props if not r.startswith("@TOP@")]
    if cfg.get("village"):
        out.append(sign_scripts(g))
        objs.append(f"    object kind=SKY_OBJ_ASSEMBLY_SIGN w=2 h=1 x=37 y=17 script2=g{g}_sign_assembly   # EoS D73P11A enter17")
        objs.append(f"    object kind=SKY_OBJ_ASSEMBLY_SIGN w=3 h=1 x=49 y=19 script2=g{g}_sign_path   # EoS D73P11A enter22")
    if "gondola" in cfg:
        out.append(gondola_script(g, cfg["gondola"]))
    cfg["objects"] = bool(objs)
    if objs:
        out.append("objects g%d_s1_objs\n" % g + "\n".join(objs) + "\nend\n")
    rows = {0: f"    sector events=g{g}_s0_evts station={g}"}
    if objs:
        rows[1] = f"    sector objects=g{g}_s1_objs"
    cast = cast_rows(cache, g, cfg, talk, rom, None)
    out += cache.take()
    out.append(f"actors g{g}_s2_lives\n" + "\n".join(cast) + "\nend\n")
    rows[2] = f"    sector actors=g{g}_s2_lives"
    if cfg.get("village"):
        # after the summit (29, 31) EoS's village is the us3100 late set
        late = cast_rows_late(cache, g, cfg, talk, rom)
        out += cache.take()
        out.append(f"actors g{g}_s3_lives\n" + "\n".join(late) + "\nend\n")
        rows[3] = f"    sector actors=g{g}_s3_lives"
    for link, (hero, partner) in sorted(link_places(rom, level, cfg["links"]).items()):
        out.append(C14.lives(f"g{g}_s{9 + link}_lives", f"EoS {level} enter layer {cfg['links'][link]}",
                             hero, partner).replace("ch14_", "peak_") + "\n")
        rows[9 + link] = f"    sector actors=g{g}_s{9 + link}_lives"
    out.append(roam_station(g, cfg))
    return "\n".join(out), C14.sectors(g, rows)


def cast_rows_late(cache, g, cfg, talk, rom):
    """The village cast after the summit (us3100's >= [29, 31] layers)."""
    level = cfg["level"]
    rows, seen = [], set()
    layers = ssa_layers(rom, level, "enter.sse")
    todo = [("enter.sse", layers, [0])]
    try:
        todo.append(("us31.sss", ssa_layers(rom, level, "us31.sss"), station_layers_at(talk, level, 31)))
    except Exception:
        pass
    for fname, layer_list, idxs in todo:
        for li in idxs:
            if li >= len(layer_list):
                continue
            for x in layer_list[li].actors:
                name = x.actor.name
                if name.startswith(("PLAYER", "ADVENTURE")) or name in ("OBJECT002", "NPC_SHEIMI"):
                    continue
                px, py = ssa_place(x)
                if (name, px, py) in seen:
                    continue
                seen.add((name, px, py))
                kind = C16.E.ACTORS.get(name, (None, "SKY_LIVES_" + name.removeprefix("NPC_")))[1]
                facing = FACING[x.pos.direction.name] if x.pos.direction else "SOUTH"
                script2 = "peak_stand"
                if name == "NPC_FUWARAIDO" and "gondola" in cfg:
                    script2 = f"g{g}_gondola"
                elif x.script_id >= 0:
                    src = f"enter{x.script_id:02d}" if fname == "enter.sse" else f"us31{x.script_id:02d}"
                    script2 = cache.script_for(g, level, src, name)
                rows.append(f"    actor kind={kind} facing={facing} x={px:g} y={py:g} script=peak_stand "
                            f"script2={script2}   # EoS {level} {fname} L{li} {name}")
    return rows


def group_chunk(s, g):
    """Group g's chunk (from its `# group g:` header to the next group's)."""
    a = s.index(f"# group {g}:")
    b = s.index("\n# group ", a + 1) if "\n# group " in s[a + 1:] else s.index("\nstations\n", a)
    return s[a:b + 1]


def sectors_block(s, g):
    m = re.search(rf"^sectors g{g}\n.*?^end$", s, re.M | re.S)
    return m.group(0) + "\n" if m else ""


def insert_group(s, body, rows, g):
    a = s.index("\nstations\n")
    s = s[:a] + "\n" + body + s[a:]
    a = s.index("\nend\n", s.index("\nstations\n"))
    s = s[:a] + f"\n    g{g}_s0_station" + s[a:]
    a = s.index("\ngroups\n")
    s = s[:a] + "\n" + rows + "\n" + s[a:]
    a = s.index("\nend", s.index("\ngroups\n") + 1)
    s = s[:a] + f"\n    g{g}" + s[a:]
    return s


def split_worldmap(s):
    """g4 (s31a0104) at its world map moment: the scene stops at the fade-out,
    group 52 shows the marked world map with the message over it (as chapter
    4's g6), and group 64 goes on in the cafe. Each actor's script is cut at
    the same moment: the cues sent before it stay in g4, the rest go to g64."""
    chunk = group_chunk(s, 4)
    blocks = re.findall(r"^script (g4_\w+)([^\n]*)\n(.*?)^end$", chunk, re.M | re.S)
    station = blocks[0][2].rstrip("\n").split("\n")
    assert blocks[0][0] == "g4_s0_station"
    i = next(k for k, ln in enumerate(station) if "# eos: worldmap_SetMode(4);" in ln)
    r = next(k for k in range(i, len(station)) if station[k].strip().startswith("AWAIT_CUE_COND 68"))
    head, tail = station[:i], station[r:]
    # ALERT_CUE and the station's AWAIT_CUE_COND each release one AWAIT_CUE
    alerts = [ln.split()[1] for ln in head if ln.strip().startswith(("ALERT_CUE ", "AWAIT_CUE_COND "))]
    names = [ln for ln in station if ln.strip().startswith("UPDATE_NAME")]

    def script(name, attrs, body):
        return "\n".join([f"script {name}{attrs}"] + body + ["end", ""])

    # the cafe's loading lines again: every layer of actors, and the camera
    load = [ln for ln in head if ln.strip().startswith(("SELECT_LIVES", "SKY_CAMERA_SET"))]
    load = load[:next((k + 1 for k, ln in enumerate(load) if ln.strip().startswith("SKY_CAMERA")), len(load))]
    g4 = [script(blocks[0][0], blocks[0][1], head + ["    RET"])]
    g64 = [script("g64_s0_station", blocks[0][1],
                  ["    DEBUGINFO", "    SET_PLACE_MODE 1", "    FADE_OUT wait=TRUE frames=0"] + names +
                  ["    SELECT_MAP SKY_SPINDA_CAFE_PEAK",
                   "    SELECT_ENTITIES group=-1 sector=0   # (its layer 0: who is there)"] + load + tail)]
    for name, attrs, body in blocks[1:]:
        lines = body.rstrip("\n").split("\n")
        waits = [k for k, ln in enumerate(lines) if ln.strip().startswith("AWAIT_CUE ")]
        first = waits[0] if waits else len(lines)
        done = alerts.count(lines[first].split()[1]) if waits else 0
        cut = waits[done] if done < len(waits) else len(lines)
        setup, before, after = lines[:first], lines[first:cut], lines[cut:]
        # up to the next wait, which the fade-out never ends
        g4.append(script(name, attrs, setup + before + after[:1] + ["    HALT"]))
        state = {}   # the pose the cues before the map left it in
        for ln in before:
            op = ln.split()[0]
            if op in ("SELECT_ANIMATION", "EMOTION_EFFECT") or op.startswith("ROTATE_TO"):
                state["ROTATE" if op.startswith("ROTATE") else op] = ln
        g64.append(script(name.replace("g4_", "g64_"), attrs, setup + list(state.values()) + (after or ["    HALT"])))
    lives = re.findall(r"^actors g4_\w+\n.*?^end$", chunk, re.M | re.S)
    g4 += [x + "\n" for x in lives]
    g64 += [x.replace("g4_", "g64_") + "\n" for x in lives]
    g4 = "# group 4: " + chunk.split("# group 4: ", 1)[1].split("\nscript ", 1)[0] + "\n" + "\n".join(g4)
    g64 = "\n".join([f"# group 64: EoS s31a0104 (P01P01A) continued, after the world map (skypeak/station.py)", ""] + g64)
    # the world map group itself
    g52 = """# group 52: EoS s31a0104 (S01P01A)
# ------------------------------------------------------------------------

script g52_s0_station control=EVENT_CONTROL type=SCRIPT_TYPE_07
    DEBUGINFO
    SET_PLACE_MODE 1
    FADE_OUT wait=TRUE frames=0
    SELECT_MAP SKY_WORLD_MAP_PEAK   # EoS worldmap_SetMode(4): S01P01A's level-1 panel
    SELECT_ENTITIES group=-1 sector=0   # (its layer 0: who is there)
    FADE_IN wait=TRUE frames=0
    SET_PLACE_MODE 4
    SKY_CAMERA_SET x=251 y=72   # EoS worldmap_SetCamera(176)
    WAIT 30
    SKY_WORLD_MARK what=1 x=371 y=163   # EoS worldmap_SetMark(176)
    SKY_WORLD_MARK what=2 x=371 y=163   # EoS worldmap_SetArrow(176); BlinkMark: the arrow blinks
    FANFARE_PLAY 205   # EoS me_Play(6)
    MSG_INSTANT text="{CENTER_ALIGN}You can now go to\\n{CENTER_ALIGN}the Shaymin Village!"   # EoS message_Mail
    WAIT_FANFARE1 205
    TEXTBOX_CLEAR
    SKY_WORLD_MARK what=3 x=0 y=0   # EoS worldmap_DeleteArrow()
    RET
end

"""
    a = s.index("# group 4:")
    b = s.index("# group 5:", a)
    s = s[:a] + g4 + "\n# " + "-" * 72 + "\n" + g52 + "# " + "-" * 72 + "\n" + g64 + "\n" + s[b:]
    # group 64's actors and objects are g4's, renamed
    sec64 = sectors_block(s, 4).replace("g4_", "g64_").replace("sectors g4\n", "sectors g64\n") \
        .replace("station=4", "station=64")
    a = s.index("\ngroups\n")
    s = s[:a] + "\n" + sec64 + "\nsectors g52\n    sector station=52\nend\n" + s[a:]
    for g in (52, 64):
        a = s.index("\nend\n", s.index("\nstations\n"))
        s = s[:a] + f"\n    g{g}_s0_station" + s[a:]
        a = s.index("\nend", s.index("\ngroups\n") + 1)
        s = s[:a] + f"\n    g{g}" + s[a:]
    return s


def stripped_group(s, src, new):
    """Group src (a prompt scene) again as group new, without its question:
    the free roam's GETOUT asks it, and this plays on "Yes"."""
    chunk = group_chunk(s, src)
    lines = chunk.split("\n")
    a = next(k for k, ln in enumerate(lines) if ln.strip().startswith("ASK2"))
    b = next(k for k in range(a, len(lines)) if lines[k].strip() == "LABEL 0")
    lines = lines[:a] + lines[b:]
    chunk = "\n".join(lines).replace(f"g{src}_", f"g{new}_")
    chunk = chunk.replace(f"# group {src}:", f"# group {new}:", 1)
    sec = sectors_block(s, src).replace(f"g{src}", f"g{new}")
    return chunk, sec


def add_roams(s, rom_path):
    """The hub (g0), the team scripts, the free roams (53..63) and the
    prompt scenes stripped of their questions (65..75)."""
    import ndspy.rom
    from skytemple_files.common.util import get_ppmdu_config_for_rom as _cfg
    F.SCN[:] = [(29, n) for n in (8, 10, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31)]
    talk = F.Talk(E.Rom(rom_path))
    rom = ndspy.rom.NintendoDSRom.fromFile(rom_path)
    cache = TalkCache(talk)
    # the stripped prompts first (their ask lines are read from the originals)
    chunks = []
    for new, src in STRIPPED.items():
        chunk, sec = stripped_group(s, src, new)
        chunks.append((new, chunk, sec))
    s = split_worldmap(s)
    for new, chunk, sec in chunks:
        a = s.index("\nstations\n")
        s = s[:a] + "\n# " + "-" * 72 + "\n" + chunk + s[a:]
        a = s.index("\nend\n", s.index("\nstations\n"))
        s = s[:a] + f"\n    g{new}_s0_station" + s[a:]
        a = s.index("\ngroups\n")
        s = s[:a] + "\n" + sec + "\n" + s[a:]
        a = s.index("\nend", s.index("\ngroups\n") + 1)
        s = s[:a] + f"\n    g{new}" + s[a:]
    # the hub and the team scripts, replacing the placeholder g0
    hub = ["script g0_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the station's way in (skypeak/station.py)",
           "    DEBUGINFO", "    CJUMP_VAR GROUND_ENTER"]
    hub += [f"    COND_EQUAL MAP_{c['map']} {k}" for k, c in enumerate(ROAMS)]
    hub += ["    SELECT_MAP SKY_GUILD_B2F   # (no other map of the station is entered: its scenes select theirs)",
            "    JUMP_SCRIPT COMMON_ENTER"]
    for k, c in enumerate(ROAMS):
        hub += [f"  LABEL {k}", f"    JUMP_STATION {c['g']} 0   # {c['what']}"]
    a = s.index("script g0_s0_station ")
    s = s[:a] + C14.TEAM.replace("ch14_", "peak_") + "\n" + C16.STAND.replace("ch16_", "peak_") + "\n" \
        + "\n".join(hub + ["end"]) + s[s.index("\nend\n", a) + len("\nend"):]
    for cfg in ROAMS:
        body, rows = free_roam(s, cache, talk, rom, cfg)
        a = s.index("\nstations\n")
        s = s[:a] + "\n# " + "-" * 72 + f"\n# group {cfg['g']}: {cfg['what']}, the free roam (EoS {cfg['level']})\n# " \
            + "-" * 72 + "\n\n" + body + s[a:]
        a = s.index("\nend\n", s.index("\nstations\n"))
        s = s[:a] + f"\n    g{cfg['g']}_s0_station" + s[a:]
        a = s.index("\ngroups\n")
        s = s[:a] + "\n" + rows + "\n" + s[a:]
        a = s.index("\nend", s.index("\ngroups\n") + 1)
        s = s[:a] + f"\n    g{cfg['g']}" + s[a:]
    for t in talk.todo[:20]:
        print("talk todo:", t)
    return sort_group_lists(s)


def sort_group_lists(s):
    """The stations and groups lists are indexed by group number (a
    substation runs groups[N], whose sector's station=N runs
    stations[N]): keep both in group-number order whatever order the
    groups were added in."""
    for head, pat in (("stations", r"g(\d+)_s0_station"), ("groups", r"g(\d+)")):
        m = re.search(rf"^{head}$\n(.*?)^end$", s, re.M | re.S)
        if not m:
            continue
        lines = m.group(1).split("\n")
        named = sorted((ln for ln in lines if re.search(rf"^\s*{pat}\s*$", ln)),
                       key=lambda ln: int(re.search(pat, ln).group(1)))
        other = [ln for ln in lines if not re.search(rf"^\s*{pat}\s*$", ln)]
        body = "\n".join(other[:1] + named + other[1:]).strip("\n")
        s = s[:m.start(1)] + body + "\n" + s[m.end(1):]
    return s


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--sky-peak-station", str(OUT)], check=True)
    s = OUT.read_text()
    # two actors of one name in a sector: rename the later script defs (and
    # their actor refs, in order) so C names stay unique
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
    s = two_person_team(s)
    # EoS's special poses (13 on) that the new actors' sprites do not have would read past
    # their animation tables: they stand idle
    s = re.sub(r"\nscript g\d+_s\d+_(?:sheimi|betobet[a-z]+|masukippa|kinogassa|kuchiito|goorikii|denryuu)\d?\b.*?\nend\n",
               lambda m: re.sub(r"SELECT_ANIMATION (?:1[3-9]|[2-9]\d)\b[^\n]*",
                                "SELECT_ANIMATION 2   # (EoS's special pose: not ported)", m.group(0)), s, flags=re.S)
    s = no_cleansing_objects(s)
    # EoS's assembly menu changes the two-person team, which is fixed here
    s = re.sub(r"SPECIAL_TEXT SPECIAL_TEXT_TEAM_ASSEMBLY[^\n]*", "WAIT 1   # (EoS's team assembly menu: not ported)", s)
    s = C16.one_selection(s)
    s = station_team(black_prompts(s))
    s = fog_effects(clear_of_text(station_details(s, sys.argv[1])))
    s = asked_menu(team_marks(s))
    s = C16.black_screens(s)
    s = add_roams(s, sys.argv[1])
    # a scene's closing main_EnterGround: hand back to the event script, don't stop
    # a scene's main_EnterGround / main_EnterDungeon (in its station script, also behind a
    # choice): hand back to the event script, don't stop
    s = re.sub(r"\nscript g\d+_s\d+_station\b.*?\nend\n",
               lambda m: re.sub(r"(?m)^    HALT$", "    RET", m.group(0)), s, flags=re.S)
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is the station's way in (the event scripts,\n"
                  "# src/data/ground/sky/sky_peak_events.h, select the scenes' maps); groups 53-63\n"
                  "# are the free roams, 52 the world map, 64 the cafe after it, 65-75 the prompt\n"
                  "# scenes with their questions asked in the free roams.\n"
                  "# Made by tools/event_editor/skypeak/station.py.")
    s = s.replace("#define NPC_", "#define NPC_TALK_A 9\n#define NPC_", 1)   # the free roams' speaker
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
    # Shaymin's Delivery Service and the replies at the café, on top
    subprocess.run([sys.executable, str(Path(__file__).parent / "sky_gift.py")], check=True)
