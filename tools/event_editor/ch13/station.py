#!/usr/bin/env python3
"""Chapter 13's station file (documentation/Features/SkyChapter13.md):

    python3 tools/event_editor/ch13/station.py EOS.nds

translates EoS's M16 scenes (eos_import.py --chapter13-station) into
events/sky/scenes/sky_d09p01_scenes.scene (station gs195), with EoS's calls
that have no GBA counterpart left as comments, then checks the names.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d09p01_scenes.scene"
NO_COUNTERPART = {
    "SetEffect<actor ACTOR_NPC_PERAPPU>": "(no sweat drops from both sides on the GBA)",
    "camera_SetDefault();": "(the camera follows the hero again: the scene ends here)",
    "main_EnterGround(": "(the event scripts take over: sky_ch13_events.h)",
    "dungeon_mode(": "(the event scripts open the dungeons: sky_ch13_events.h)",
    "SetAnimation<actor ACTOR_NPC_JUPUTORU>": "(Grovyle's bound pose: none on the GBA)",
    "MoveSpecial<": "(EoS's special path as the Dimensional Hole pulls them in: not drawn)",
    "switch ( ProcessSpecial(": "(the team is the hero and partner: sky_ch13_events.h)",
}


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter13-station", str(OUT)], check=True)
    s = OUT.read_text()
    for call, why in NO_COUNTERPART.items():
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", rf"    # eos: \1 {why}", s)
    # EoS leaves m16a0201's scene by main_EnterGround (a HALT there): here it
    # returns, and the event script goes back to the crossroads
    s = re.sub(r"(    # eos: main_EnterGround\([^\n]*\n)    HALT\n(    RET\n)", r"\1\2", s)
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is a placeholder (the event scripts, src/data/ground/sky/sky_ch13_events.h,\n"
                  "# select every map). Made by tools/event_editor/ch13/station.py.")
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
