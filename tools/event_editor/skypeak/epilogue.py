#!/usr/bin/env python3
"""Sky Peak's epilogue (EoS's S32) as gs208 groups 76 (s32a0101, the campfire at
the 8th Station Clearing) and 77 (s32a0201, the view from the summit at night),
appended to the station's scene file (replacing them if already there). EoS's
other two S32 scripts are a question (s32a0301, "Return to the village?") and an
item exchange (s32a0401), which the demake leaves out.

    python3 tools/event_editor/skypeak/epilogue.py EOS.nds   (from the repository root)
"""
import importlib.util
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
SCRIPTS = ("D73P28A/s32a0101", "V37P03A/s32a0201")
FIRST_GROUP = 76
SCENES = ROOT / "events/sky/scenes/sky_d13p02_scenes.scene"
_spec = importlib.util.spec_from_file_location("ch16_station", ROOT / "tools/event_editor/ch16/station.py")
C16 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(C16)
E = C16.E


def translate(rom_path):
    rom = E.Rom(rom_path)
    sf = E.SceneFile("D13P02", rom, prefix="s_gs208_",
                     debug_file="src/data/ground/sky/ground_data_d13p02_station.h",
                     first_group=FIRST_GROUP, chapter=E.SKY_PEAK_CHAPTER)
    E.load_items(rom, sf)
    for name in SCRIPTS:
        sf.add(*rom.load(f"SCRIPT/{name}"), sector=0)
    return sf.text([])


def campfire(s):
    """The hero is EoS's PLAYER_APPOINT (the leader in the free roam); the partner walks
    beside. The two adventurers say nothing and are left out, as are the pieces of EoS's
    Sky Gift box: the Ampharos' gift goes into the bag."""
    g = f"g{FIRST_GROUP}"
    s = re.sub(rf"\nscript {g}_s0_adventure_npc\d\b.*?\nend\n", "", s, flags=re.S)
    s = re.sub(r"\n    actor kind=SKY_LIVES_ADVENTURE_NPC\d [^\n]*", "", s)
    s = re.sub(r"\n    AWAIT_CUE\w* [^\n]*(?:->|<-) ADVENTURE_NPC\d[^\n]*", "", s)
    s = re.sub(r"\n    # eos: SetPositionInitial<actor ACTOR_ADVENTURE[^\n]*", "", s)
    # the partner: a second walker on the hero's cues
    hero = re.search(rf"\nscript {g}_s0_player_appoint\b.*?\nend\n", s, re.S).group(0)
    partner = hero.replace(f"{g}_s0_player_appoint", f"{g}_s0_partner").replace("PLAYER_APPOINT, layer 0", "the partner")
    partner = re.sub(r"\n    AWAIT_CUE_COND 73 0[^\n]*", "", partner)
    s = s.replace(hero, hero + partner)
    s = re.sub(r"actor kind=SKY_LIVES_PLAYER_APPOINT (facing=\w+) x=([\d.]+) y=([\d.]+) script=\w+[^\n]*",
               lambda m: f"actor kind=0 {m[1]} x={m[2]} y={m[3]} script={g}_s0_player_appoint\n"
                         f"    actor kind=34 {m[1]} x={float(m[2]) - 3:g} y={m[3]} script={g}_s0_partner", s)
    a = s.index("    # TODO eos: switch ( ProcessSpecial(PROCESS_SPECIAL_IS_BAG_FULL")
    b = s.index("\nend\n", a)
    lines = s[a:b].split("\n")
    keep = [ln for ln in lines if ln.strip().startswith(("SET_ARRAYVAL", "AWAIT_CUE", "WAIT 20"))]
    end = keep[:next(i for i, ln in enumerate(keep) if "batch 9" in ln or "batch 10" in ln)] \
        if any("batch 9" in ln or "batch 10" in ln for ln in keep) else keep
    s = s[:a] + "\n".join(end + [
        "    SKY_GIVE_ITEM item=ITEM_SKY_GIFT   # EoS item_SetTableData / ADD_TABLE_ITEM_TO_BAG",
        '    MSG_INSTANT text="{CENTER_ALIGN}{NAME_0} received\\n{CENTER_ALIGN}a {COLOR PINK}Sky Gift{RESET}!"',
        "    TEXTBOX_CLEAR", "    FADE_OUT wait=TRUE frames=60", "    RET"]) + s[b:]
    return s


def view(s):
    """EoS's object on the picture (v37p03a1) and its key wait: the picture holds a moment."""
    s = re.sub(r"\n    SELECT_OBJECTS group=-1 sector=1[^\n]*", "", s)
    s = re.sub(r"\n    (?:AWAIT_CUE\w*|ALERT_CUE)[^\n]*V37P03A1_390[^\n]*", "", s)
    s = re.sub(rf"\nscript g{FIRST_GROUP + 1}_s1_obj\d+_v37p03a1\b.*?\nend\n", "", s, flags=re.S)
    s = re.sub(rf"\nobjects g{FIRST_GROUP + 1}_s1_objs\n.*?\nend\n", "", s, flags=re.S)
    s = s.replace(f"sectors g{FIRST_GROUP + 1}\n    sector station={FIRST_GROUP + 1}\n    sector objects=g{FIRST_GROUP + 1}_s1_objs",
                  f"sectors g{FIRST_GROUP + 1}\n    sector station={FIRST_GROUP + 1}")
    s = s.replace("    # TODO eos: switch ( ProcessSpecial(PROCESS_SPECIAL_KEY_WAIT_INIT, 0, 0) ) { }   "
                  "(ProcessSpecial: see SkyChapter2.md, engine gaps)\n", "")
    s = re.sub(r"    # TODO eos: switch \( ProcessSpecial\(PROCESS_SPECIAL_KEY_WAIT_PRESS[^\n]*", "    WAIT 240   # EoS waits for a key", s)
    s = s.replace("    # TODO eos: main_EnterGround(LEVEL_D73P31A, 30);", "    # eos: main_EnterGround(LEVEL_D73P31A, 30); (the event script)")
    s = s.replace("(the event script)\n    HALT\n", "(the event script)\n")
    s = s.replace("    FANFARE_PLAY2 SE_SKY_EV_S30_TOPCUT   # EoS se_Play(11022) = SE_NUM_EV_S30_TOPCUT: not converted yet\n",
                  "    # eos: se_Play(11022) = SE_NUM_EV_S30_TOPCUT: not converted\n")
    return s


def strip(main):
    """The file without the epilogue's groups."""
    for n in range(len(SCRIPTS)):
        g = FIRST_GROUP + n
        main = re.sub(rf"\n# -+\n# group {g}: .*?(?=\n# -+\n# group |\nstations\n)", "", main, flags=re.S)
        main = re.sub(rf"\nsectors g{g}\n.*?\nend\n", "", main, flags=re.S)
        main = re.sub(rf"\n    g{g}(?:_s0_station)?(?=\n)", "", main)
    return main


def merge(main, chunk):
    """Append the translated groups' blocks to the station's scene file."""
    body = chunk[chunk.index(f"\n# group {FIRST_GROUP}:") - len("\n# " + "-" * 72):chunk.index("\nstations\n")]
    sectors = "".join(f"\n{m}\n" for m in re.findall(rf"^sectors g{FIRST_GROUP}\d*\n.*?^end$|^sectors g{FIRST_GROUP + 1}\n.*?^end$",
                                                     chunk, re.M | re.S))
    main = main.replace("\nstations\n", body + "\nstations\n", 1)
    main = main.replace("\ngroups\n", sectors + "\ngroups\n", 1)
    for n in range(len(SCRIPTS)):
        g = FIRST_GROUP + n
        main = re.sub(r"(\nstations\n(?:    \w+\n)+)", lambda m: m[1] + f"    g{g}_s0_station\n", main, count=1)
        main = re.sub(r"(\ngroups\n(?:    \w+\n)+)", lambda m: m[1] + f"    g{g}\n", main, count=1)
    return main


def main():
    chunk = translate(sys.argv[1])
    chunk = C16.one_selection(view(campfire(chunk)))
    # EoS's flags 48 / 49 are past the save array's 16 bits
    chunk = re.sub(r"(SKY_SCENARIO_MAIN_BIT_FLAG) 4([89])\b", lambda m: f"{m[1]} {int(m[2]) - 6}", chunk)
    SCENES.write_text(merge(strip(SCENES.read_text()), chunk))


if __name__ == "__main__":
    main()
