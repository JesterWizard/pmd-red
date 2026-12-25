#!/usr/bin/env python3
"""The station of chapter 20 (documentation/Features/SkyChapter21.md):

    python3 tools/event_editor/ch21/station.py EOS.nds

translates them (eos_import.py --chapter21-station) into
events/sky/scenes/sky_d12p04_scenes.scene (station gs205) with chapter 16's
hand-made touches (EoS calls with no GBA counterpart as comments, repeated
SELECT_ENTITIES, black screens), then checks the names.
"""
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d12p04_scenes.scene"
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
    "main_EnterGround(": "(the event scripts go on: src/data/ground/sky/sky_ch21_events.h)",
    "main_EnterDungeon(": "(the dungeon entered above)",
    "SetFunctionAttribute<": "(an actor attribute: not ported)",
    "ResetFunctionAttribute<": "(an actor attribute: not ported)",
    "SetPositionLives<": "(not moved)",
}


def two_palettes(s):
    """m26a0102 shows sectors 1, 4 and 2 together: three object palettes, and
    Red's ground sprites have two slots (FatalError "extend palette buffer").
    So sector 1 (which sector 2 draws over, place for place; EoS removes it
    later, behind the top screen's picture) goes before sector 2 comes."""
    a = s.index("\nscript g2_s0_station")
    b = s.index("\n# -------", a)
    head, body, tail = s[:a], s[a:b], s[b:]
    lines = body.split("\n")
    ones = [ln for ln in lines if ln.startswith("    AWAIT_CUE_COND ") and "-> V25P04A1_313" in ln]
    lines = [ln for ln in lines if ln not in ones]
    i = next(i for i, ln in enumerate(lines) if ln.startswith("    SELECT_OBJECTS group=-1 sector=2"))
    lines = lines[:i] + ones + ["    WAIT 2"] + lines[i:]
    return head + "\n".join(lines) + tail


def bubbles(s):
    """EoS's bubbles are the beach's (melonDS: none in the flashbacks' caves or
    rooms, there again on the beach); Red's stay on until a script stops them."""
    out, on, seen = [], False, False
    for ln in s.split("\n"):
        out.append(ln)
        if ln.startswith("    SKY_BUBBLES "):
            on, seen = True, True
        m = re.match(r"    SELECT_MAP (\w+)", ln)
        if not m or not seen:
            continue
        name = m.group(1)
        if name.startswith("SKY_BEACH_DUSK") and not on:
            out.append("    SKY_BUBBLES KRABBY_SUNSET   # the beach again")
            on = True
        elif on and not any(k in name for k in ("BEACH", "KRABBY", "SHORE")):
            out.append("    SKY_BUBBLES OFF")
            on = False
    return "\n".join(out)


def totem_poles(s):
    """The celebration before the guild: its two totem poles stand there (EoS
    enter.sse, as chapter 1's scenes have them). Their palettes and the gate's
    make two, which is what Red has."""
    gate = next(ln for ln in s.split("\n") if "SKY_OBJ_GUILD_GATE" in ln and "script=g16_" in ln)
    poles = "".join(f"\n    object kind=SKY_OBJ_TOTEM_POLE_{n} w=2 h=1 x={x} y=22.5 script=g16_totem   # EoS enter.sse"
                    for n, x in ((1, 18), (2, 42)))
    s = s.replace(gate, gate + poles, 1)
    return s.replace("\nobjects g16_s11_objs",
                     "\nscript g16_totem\n    DEBUGINFO\n    HALT\nend\n\nobjects g16_s11_objs", 1)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--chapter21-station", str(OUT)], check=True)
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
    # NPC_DIARUGA takes Primal Dialga's kind: actor kinds are one byte (255 max)
    s = s.replace("SKY_LIVES_DIARUGA", "SKY_LIVES_DARK_DIARUGA")
    s = C16.one_selection(s)
    s = C16.black_screens(s)
    # a scene's closing main_EnterGround: hand back to the event script, don't stop
    s = s.replace("    HALT\n    RET\nend", "    RET\nend")
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is a placeholder (the event scripts,\n"
                  "# src/data/ground/sky/sky_ch21_events.h, select the scenes' maps).\n"
                  "# Made by tools/event_editor/ch21/station.py.")
    s = s.replace("    SELECT_ANIMATION 23\n    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation",
                  "    SELECT_ANIMATION 23\n    WAIT 30   # EoS WaitAnimation (the pose loops)")
    # and V25P04A2's pose 4 (the last of its five copies reports "done" after it)
    a = s.index("\nscript g2_s2_obj4_v25p04a2")
    b = s.index("\nend\n", a)
    s = s[:a] + s[a:b].replace("    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation",
                               "    WAIT 90   # EoS WaitAnimation (the pose loops)") + s[b:]
    s = two_palettes(s)
    s = bubbles(s)
    s = totem_poles(s)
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
