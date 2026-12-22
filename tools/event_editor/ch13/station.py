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


# (Dusknoir's grab, SetAnimation 27, 28 and 50, needs his sprite's EoS ground
# groups 18, 19 and 25: tools/convert_eos_wan_to_ax.py convert EOS.nds 519
# dusknoir --palette 6 --max-tiles 0 --ground-groups 18,19,25.)
# Fixes to the draft, per actor script: {script: [(old, new)]}
SCRIPT_FIXES = {
    # The capture's walk out (m16a0701): four actors head for one mark and each
    # waits there for its next cue, so they stacked. All walk the front one's
    # distance, keeping their 24px spacing, and make up the rest on the next leg.
    "g11_s1_grovyle": [("speed=76 dx=-256 dy=4", "speed=76 dx=-232 dy=4"),
                       ("speed=153 dx=0 dy=-40", "speed=153 dx=-24 dy=0\n    WALK_RELATIVE speed=153 dx=0 dy=-40")],
    "g11_s1_sableye2": [("speed=76 dx=-280 dy=4", "speed=76 dx=-232 dy=4"),
                        ("speed=179 dx=0 dy=-40", "speed=179 dx=-48 dy=0\n    WALK_RELATIVE speed=179 dx=0 dy=-40")],
    "g11_s1_dusknoir": [("speed=76 dx=-304 dy=4", "speed=76 dx=-232 dy=4"),
                        ("speed=128 dx=-8 dy=-24", "speed=128 dx=-80 dy=-24")],
}


# m16a0702: EoS's MoveSpecial paths 2-4 (the Dimensional Hole pulls the three
# in), timed on the DS. Each drifts in from outside the view to its centre,
# spinning a quarter turn clockwise every 2 frames, and vanishes there. Per
# actor: the cue before it, the frames it waits, the offset from the centre it
# starts at (pixels, EoS's) and the frames it takes.
VIEW_CENTRE = (160, 132)  # SKY_CAMERA_SET x=40 y=52, a 240x160 view
PULLS = {
    "g12_s1_dusknoir": ("SKY_LIVES_DUSKNOIR", 68, 58, (56, -112), 40, 16),
    "g12_s1_partner": (34, 66, 74, (140, -48), 46, 10),
    "g12_s1_player": (0, 64, 88, (-145, -108), 52, 10),
}
SPIN = ["NORTHWEST", "NORTHEAST", "SOUTHEAST", "SOUTHWEST"]


def pull(dx, dy, frames):
    out, x, y = [], 0, 0
    steps = frames // 2
    for i in range(1, steps + 1):
        nx, ny = round(-dx * i / steps), round(-dy * i / steps)
        speed = 128 * max(abs(nx - x), abs(ny - y))
        out.append(f"SET_DIR_WAIT DIRECTION_{SPIN[(i - 1) % 4]} 0")
        out.append(f"MOVE_RELATIVE speed={speed} dx={nx - x} dy={ny - y}")
        x, y = nx, ny
    out.append("MOVE_RELATIVE speed=25600 dx=0 dy=-400   # gone into the light")
    return "".join(f"    {line}\n" for line in out)


def pull_scripts(s):
    for name, (kind, cue, wait, (dx, dy), frames, anchor) in PULLS.items():
        x, y = VIEW_CENTRE[0] + dx, VIEW_CENTRE[1] + anchor + dy
        s, n = re.subn(rf"(actor kind={kind} facing=SOUTH) x=\S+ y=\S+ (script={name}\b)",
                       rf"\g<1> x={round(x / 4) / 2:g} y={round(y / 4) / 2:g} \2", s)
        head, sep, rest = s.partition(f"\nscript {name} ")
        body, end, tail = rest.partition("\nend\n")
        lines = body.split("\n")
        at = next(i for i, ln in enumerate(lines) if ln.startswith(f"    AWAIT_CUE {cue}"))
        go = at + 1
        while lines[go].strip().startswith(("SET_OBJ_FLAGS", "SELECT_ANIMATION")):
            go += 1
        if not n or not sep:
            raise SystemExit(f"no actor or script {name}")
        lines[go:go] = [f"    WAIT {wait}"] + pull(dx, dy, frames).rstrip("\n").split("\n")
        s = head + sep + "\n".join(lines) + end + tail
    return s


def fix_scripts(s):
    for name, fixes in SCRIPT_FIXES.items():
        head, sep, rest = s.partition(f"\nscript {name} ")
        if not sep:
            raise SystemExit(f"no script {name}")
        body, end, tail = rest.partition("\nend\n")
        for old, new in fixes:
            if old not in body:
                raise SystemExit(f"{name}: no {old!r}")
            body = body.replace(old, new, 1)
        s = head + sep + body + end + tail
    return s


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
    s = pull_scripts(fix_scripts(s))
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
