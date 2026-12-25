#!/usr/bin/env python3
"""The station of the graduation exam (documentation/Features/SkyGraduation.md):

    python3 tools/event_editor/graduation/station.py EOS.nds

translates EoS's S01 scripts (eos_import.py --graduation-station) into
events/sky/scenes/sky_d13p01_scenes.scene (station gs207) with chapter 16's
hand-made touches (EoS calls with no GBA counterpart as comments, repeated
SELECT_ENTITIES, black screens), then checks the names.
"""
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d13p01_scenes.scene"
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
    "main_EnterGround(": "(the event scripts go on: src/data/ground/sky/sky_graduation_events.h)",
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


# the station objects EoS keeps in a level's enter.sse layer 0, which its acting
# scenes show: {group: [object line]}
ROCK = ["    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x=27 y=28   # EoS D31P11A OBJECT001"]
BEDS = [f"    object kind=SKY_OBJ_H02P99A1 w=2 h=1 x={x} y=27.5   # EoS H02P99A h02p99a1 (a straw bed)"
        for x in (33, 39)]
PROPS = {3: ROCK, 4: ROCK, 5: ROCK, 10: ROCK, 21: BEDS}


def level_props(s):
    """The Kangaskhan Rock at Mystifying Forest's way in, the beds on Sharpedo Bluff."""
    for g, objects in PROPS.items():
        a = s.index(f"\nsectors g{g}\n") + len(f"\nsectors g{g}\n")
        b = s.index("\n", a)   # its sector 0 (s01p0501's has nobody)
        assert "objects=" not in s[a:b], g
        # canonical field order: actors, objects, station (scenes.py fmt)
        row = s[a:b]
        row = (row.replace(" station=", f" objects=g{g}_s0_objs station=", 1) if " station=" in row
               else f"{row} objects=g{g}_s0_objs")
        s = s[:a] + row + s[b:]
        block = "\n".join([f"objects g{g}_s0_objs"] + objects + ["end"])
        s = s.replace(f"sectors g{g}\n", f"{block}\n\nsectors g{g}\n", 1)
    return s


def clearing_card(s):
    """EoS's back_SetDungeonBanner(45, 0) (s01p0601, s01p0801): the place's name on black, in the
    banner font (card 19, tools/make_sky_chapter_cards.py), shown at the scene's next map load."""
    out, drop = [], False
    for ln in s.split("\n"):
        if ln.lstrip().startswith("# eos: back_SetDungeonBanner(45, 0)"):
            out.append("    SKY_CHAPTER_CARD 19   # EoS back_SetDungeonBanner(45, 0): at the next map load")
            drop = True
            continue
        if drop:   # EoS's own fades around its banner
            if ln.strip().startswith("SELECT_MAP"):
                drop = False
            elif ln.strip().startswith(("FADE_IN", "WAIT", "FADE_OUT")):
                continue
        out.append(ln)
    return "\n".join(out)


def labels(s):
    """EoS colours the name a line starts with ([CS:N]Grand Master[CR]:)."""
    return re.sub(r'(text=")(Grand Master|Minion):', r"\1{COLOR CYAN}\2{RESET}:", s)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--graduation-station", str(OUT)], check=True)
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
    s = C16.one_selection(s)
    s = C16.black_screens(s)
    # a scene's closing main_EnterGround: hand back to the event script, don't stop
    s = s.replace("    HALT\n    RET\nend", "    RET\nend")
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is a placeholder (the event scripts,\n"
                  "# src/data/ground/sky/sky_graduation_events.h, select the scenes' maps).\n"
                  "# Made by tools/event_editor/graduation/station.py.")
    s = labels(clearing_card(level_props(s)))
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
