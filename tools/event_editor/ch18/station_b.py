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
    "main_EnterDungeon(": "(the event scripts enter the dungeon)",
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
