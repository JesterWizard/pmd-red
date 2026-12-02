#!/usr/bin/env python3
"""Chapter 11's station file (documentation/Features/SkyChapter11.md):

    python3 tools/event_editor/ch11/station.py EOS.nds

translates EoS's M13 scenes (eos_import.py --chapter11-station) into
events/sky/scenes/sky_d07p02_scenes.scene (station gs192) with the hand-made
touches below, then checks the names:

  * group 0's map (a placeholder: the event scripts select every map);
  * m13a0104's moves of Treasure Town's folk (Bidoof, Corphish, Dusknoir,
    Spoink), who are its station's, not this scene's: comments (the free
    roam's um13 sets place them);
  * m13a0101's turn of Zubat, who is not in the scene: a comment;
  * dungeon_mode(): comments (the crossroads' list opens Northern Desert by
    the scenario: sky_d02p02_scenes.scene);
  * Dusknoir's emotes without their WAIT_EFFECT (as chapter 10's);
  * an actor's WaitAnimation after an EoS animation Red has none of as a
    comment too (as chapter 10b's);
  * m13a0302 (Chatot's map, EoS's world map level 2) selects the level-2
    panel itself rather than swapping to it after the fade-in;
  * m13a0701's top-screen world map ("The clouds parted over the Northern
    Desert!") as group 32 on the world map's level-2 panel, m14a0804's ("The
    clouds lifted over Quicksand Cave...!", level 3 to 4) and its save as
    group 33 (world_map_tail.py);
  * m14a0501's "Yes" sets (15, 2) the first time (EoS's else branch);
  * m14a0103's slides into the sand (Set/ResetFunctionAttribute,
    SlideHeight), m14a0501's moves of the rest stop's team (the free
    roam's), m14a0802 / m14a0803's supervision_SpecialActing (EoS's
    screen effects as time stops) as comments;
  * EoS's calls with no GBA counterpart as comments.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools/event_editor"))
import world_map_tail  # noqa: E402
OUT = ROOT / "events/sky/scenes/sky_d07p02_scenes.scene"
NO_COUNTERPART = ("screen_FadeChange", "back_SetBackEffect", "back_SetWeather", "back2_SetEffect",
                  "bgm_ChangeVolume", "SetEffect<performer", "WaitEffect<performer", "MovePositionOffset<performer",
                  "WaitBgm2", "SetAnimation<actor ACTOR_PLAYER>", "SetAnimation<actor ACTOR_ATTENDANT1>")
TOWNSFOLK = ("ACTOR_NPC_BIPPA", "ACTOR_NPC_HEIGANI", "ACTOR_NPC_YONOWAARU", "ACTOR_NPC_BANEBUU")


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter11-station", str(OUT)], check=True)
    s = OUT.read_text()
    for who in TOWNSFOLK:
        s = re.sub(rf"    # TODO eos: ((?:SetPositionInitial|SetAnimation)<actor {who}>[^\n]*)",
                   r"    # eos: \1 (Treasure Town's folk are the free roam's: um13)", s)
    s = re.sub(r"    # TODO eos: (Turn2Direction<actor ACTOR_NPC_ZUBATTO>[^\n]*)",
               r"    # eos: \1 (Zubat is not in this scene)", s)
    s = re.sub(r"    # TODO eos: (dungeon_mode\(\d+\) = \w+;)[^\n]*",
               r"    # eos: \1 (the crossroads' list opens the story's dungeon by the scenario)", s)
    for call in NO_COUNTERPART:
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", r"    # eos: \1 (no GBA counterpart)", s)

    def no_wait(m):
        body = m.group(0)
        for func in ("NOTICE", "QUESTION", "SWEAT", "SHOCK"):
            body = body.replace(f"    CALL_SCRIPT {func}_FUNC\n",
                                f"    EMOTION_EFFECT {func}   # ({func}_FUNC without its WAIT_EFFECT: Dusknoir's sprite never ends it)\n")
        return body
    s = re.sub(r"^script g\d+_s\d+_dusknoir .*?\nend\n", no_wait, s, flags=re.S | re.M)
    s = re.sub(r"(    # eos: SetAnimation<actor \w+>\(\d+\); \(no such Red animation id\)[^\n]*\n)"
               r"    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation\n",
               r"\1    # eos: WaitAnimation (the animation above is not on the GBA)\n", s)
    s = s.replace("# group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated.",
                  "# group 0 is a placeholder (the event scripts, src/data/ground/sky/sky_ch11_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch11/station.py.")
    s = re.sub(r"    SELECT_MAP SKY_WORLD_MAP_CH11(   # [^\n]*)\n(.*?)    SKY_CHANGE_GROUND map=SKY_WORLD_MAP_2   # EoS (worldmap_SetLevel\(2\);)[^\n]*\n",
               r"    SELECT_MAP SKY_WORLD_MAP_2   # EoS \3: S01P01A's level-2 panel\n\2", s, count=1, flags=re.S)
    s = world_map_tail.split(s, group=11, new_group=32, select_map="SKY_WORLD_MAP_2")
    s = world_map_tail.split(s, group=30, new_group=33, select_map="SKY_WORLD_MAP_3", to_end=True)
    for call in ("ResetFunctionAttribute", "SetFunctionAttribute", "SlideHeight", "supervision_SpecialActing"):
        s = re.sub(rf"    # TODO eos: ({call}\([^\n]*)", r"    # eos: \1 (no GBA counterpart)", s)
    a = s.index("script g24_s0_station ")
    b = s.index("\nend\n", a)
    t = re.sub(r"    # TODO eos: ((?:MovePositionMark|WaitExecuteLives|SetAnimation)[^\n]*)",
               r"    # eos: \1 (the rest stop's team is not in this scene)", s[a:b])
    s = s[:a] + t + s[b:]
    # m14a0501: "Yes" sets (15, 2) the first time (EoS's else branch)
    s = s.replace("    # TODO eos: if ( scn($SCENARIO_MAIN) >= [15, 2] ): taken as true\n    JUMP_LABEL 2\n",
                  "    JUMPIF_SCENE_GT SCENARIO_MAIN 15 1 2   # EoS if ( scn($SCENARIO_MAIN) >= [15, 2] )\n"
                  "    SCENARIO_CALC SCENARIO_MAIN 15 2   # its else: $SCENARIO_MAIN = scn[15, 2]\n"
                  "    JUMP_LABEL 2\n", 1)
    # m14a0202 (the address at (15, x)) only plays from (15, 1)
    s = s.replace("    # TODO eos: if ( scn($SCENARIO_MAIN) >= [15, 1] ): taken as true\n",
                  "    # eos: if ( scn($SCENARIO_MAIN) >= [15, 1] ): always, where it plays\n", 1)
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_GUILD_B2F_CH11\n    JUMP_SCRIPT COMMON_ENTER", 1)
    # m14a0103: the drops land straight below (the importer had already moved
    # the actors by the station's closing walk when it read their own
    # coroutines), and getting up (EoS 63, Red's 23 here) loops: a WAIT
    a = s.index("script g19_s0_player")
    b = s.index("\nactors g19_s0_lives", a)
    t = s[a:b].replace("MOVE_RELATIVE speed=1536 dx=180 dy=188", "MOVE_RELATIVE speed=1536 dx=4 dy=188")
    t = t.replace("    SELECT_ANIMATION 23   # EoS SetAnimation(63)\n    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation\n",
                  "    SELECT_ANIMATION 23   # EoS SetAnimation(63)\n    WAIT 30   # EoS WaitAnimation (the pose loops)\n")
    s = s[:a] + t + s[b:]
    # D14P12A is cropped to chunks (5, 1) 13x12 (tools/convert_eos_ground_map.py
    # --crop-chunks 5 1 13 12) so it fits VRAM and its sand BPA flows: the
    # scene's camera and actors move by (-120, -24) px (15, 3 tiles)
    a = s.index("script g19_s0_station")
    b = s.index("\nend\n", s.index("actors g19_s0_lives", a))
    t = s[a:b].replace("SKY_CAMERA_SET x=180 y=144", "SKY_CAMERA_SET x=60 y=120")

    def shift(m):
        x, y = float(m.group(2)) - 15, float(m.group(3)) - 3
        return f"{m.group(1)} x={x:g} y={y:g} "
    t = re.sub(r"(facing=\w+) x=([\d.]+) y=([\d.]+) ", shift, t)
    s = s[:a] + t + s[b:]
    # m14a0802 / m14a0803: SpecialActing(17) / (18), the time stop (its bolt
    # leftwards / rightwards), until SpecialActing(3)
    for grp, act, d in (("g28", 17, 1), ("g29", 18, 2)):
        a = s.index(f"script {grp}_s0_station")
        b = s.index("\nend\n", a)
        t = s[a:b].replace(f"    # eos: supervision_SpecialActing({act}, 0, 0); (no GBA counterpart)",
                           f"    SKY_TIME_STOP dir={d}   # EoS supervision_SpecialActing({act}, 0, 0)")
        t = t.replace("    # eos: supervision_SpecialActing(3, 0, 0); (no GBA counterpart)",
                      "    SKY_TIME_STOP dir=0   # EoS supervision_SpecialActing(3, 0, 0)")
        s = s[:a] + t + s[b:]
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
