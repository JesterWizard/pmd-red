#!/usr/bin/env python3
"""Chapter 9's station file (documentation/Features/SkyChapter9.md):

    python3 tools/event_editor/ch9/station.py EOS.nds

translates EoS's M10 scenes (eos_import.py --chapter9-station) into
events/sky/scenes/sky_d06p02_scenes.scene (station gs189) with the hand-made
touches below, then checks the names:

  * group 0's map (a placeholder: the event scripts select every map);
  * m10a0201 / m10a0601's supervision_ExecuteCommon(CORO_EVENT_M10_03 / _07):
    the event script that plays it (EXECUTE_FUNCTION, as chapter 7's Chatot);
  * m10a1213: the Special Episode's unlock (Igglybuff the Prodigy,
    LEVEL_P17P01A) has no counterpart in the demo (there are no Special
    Episodes): left out, the Treasure Bag's reward and the save stay;
  * m10a1213's top-screen world map ("The clouds lifted from Fogbound
    Lake...!", EoS's level 1 to 2) and what follows it (the Federation's
    message, the save) as group 29 on the world map (world_map_tail.py);
  * EoS's effects with no GBA counterpart (SetEffect 244 / the light that
    engulfs Uxie, back_SetEffect(7), the second screen's white) as comments.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools/event_editor"))
import world_map_tail  # noqa: E402
OUT = ROOT / "events/sky/scenes/sky_d06p02_scenes.scene"

COMMENTS = {
    "screen2_WhiteOut(0, 30);": "(the second screen: none on the GBA)",
    "SetEffect<performer 3>(244, 3);": "(an effect the GBA has no counterpart for)",
    "WaitEffect<performer 3>();": "(with it)",
    "SetEffect<performer 3>(EFFECT_LIGHT_ENGULFING2, 3);": "(the light engulfing Uxie: no GBA counterpart)",
    "back_SetEffect(7, 0);": "(a background effect the GBA has no counterpart for)",
    "worldmap_ChangeLevel(2);": "(the world map's next level: the demo has no world map screen there)",
}


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter9-station", str(OUT)], check=True)
    s = OUT.read_text()
    for call, why in COMMENTS.items():
        s = s.replace(f"    # TODO eos: {call}", f"    # eos: {call} {why}")
    s = s.replace("    # TODO eos: supervision_ExecuteCommon(CORO_EVENT_M10_03);\n",
                  "    EXECUTE_FUNCTION SKY_CH9_LAKESHORE_EVENT   # EoS supervision_ExecuteCommon(CORO_EVENT_M10_03)\n")
    s = s.replace("    # TODO eos: supervision_ExecuteCommon(CORO_EVENT_M10_07);\n",
                  "    EXECUTE_FUNCTION SKY_CH9_VISION_EVENT   # EoS supervision_ExecuteCommon(CORO_EVENT_M10_07)\n")
    # m10a1213: the Treasure Bag's reward stays (SKY_SCENARIO_BALANCE_FLAG 3: the bag
    # holds 40); the Special Episode (no counterpart): from "Wait... There's one
    # more message." to the fade before the save
    a = s.index('    MSG_NPC who=-1 text="{CENTER_ALIGN}{NAME_0}\'s team was rewarded!')
    a = s.index('    MSG_NPC who=-1 text="{CENTER_ALIGN}Wait...', a)
    b = s.index("    FADE_OUT wait=TRUE frames=30\n", s.index("SELECT_MAP SKY_P17P01A", a))
    s = (s[:a] + "    TEXTBOX_CLEAR\n"
         "    # eos: \"Wait... There's one more message.\": the Special Episode \"Igglybuff the\n"
         "    # Prodigy\" is unlocked (LEVEL_P17P01A): not in the demo (no special episodes)\n" + s[b:])
    s = world_map_tail.split(s, group=27, new_group=29, select_map="SKY_WORLD_MAP_CH9", to_end=True)
    s = s.replace("# group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated.",
                  "# group 0 is a placeholder (the event scripts, src/data/ground/sky/sky_ch9_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch9/station.py.")
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_STEAM_CAVE\n    JUMP_SCRIPT COMMON_ENTER", 1)
    lines = s.split("\n")
    for i, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[i] = f"    DEBUGINFO line={i + 1}" + (m.group(1) or "")
    s = "\n".join(lines)
    OUT.write_text(s)
    print(f"{OUT}: {s.count('TODO eos:')} TODO left")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
