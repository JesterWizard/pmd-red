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
ARRIVALS = {5: [47], 9: None, 12: None, 15: None, 18: None, 24: None, 27: None, 36: None}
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
                if name.startswith(("PLAYER", "ADVENTURE")):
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
    low is moved down, which raises everyone on screen."""
    for m in list(re.finditer(r"^script (g\d+)_s0_station\b.*?^end$", s, re.M | re.S)):
        g, station = m.group(1), m.group(0)
        cam = re.search(r"SKY_CAMERA_SET x=\d+ y=(\d+)", station)
        team = re.findall(rf"actor kind=(?:0|34) [^\n]* y=([\d.]+) script={g}_\w+", s)
        if not cam or not team or not re.search(r"SELECT_MAP SKY_PEAK_STATION", station):
            continue
        low = max(int(float(y) * 8) for y in team) - int(cam.group(1))
        if not 100 < low < 200:
            continue
        s = s.replace(station, re.sub(r"(SKY_CAMERA_SET x=\d+ y=)(\d+)",
                                      lambda c: f"{c.group(1)}{int(c.group(2)) + low - 96}", station))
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
    s = summit_haze(clear_of_text(world_map(station_details(s, sys.argv[1]))))
    s = asked_menu(team_marks(s))
    s = C16.black_screens(s)
    # a scene's closing main_EnterGround: hand back to the event script, don't stop
    # a scene's main_EnterGround / main_EnterDungeon (in its station script, also behind a
    # choice): hand back to the event script, don't stop
    s = re.sub(r"\nscript g\d+_s\d+_station\b.*?\nend\n",
               lambda m: re.sub(r"(?m)^    HALT$", "    RET", m.group(0)), s, flags=re.S)
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is a placeholder (the event scripts,\n"
                  "# src/data/ground/sky/sky_peak_events.h, select the scenes' maps).\n"
                  "# Made by tools/event_editor/skypeak/station.py.")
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
