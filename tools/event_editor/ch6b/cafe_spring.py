#!/usr/bin/env python3
"""Spinda's Café and the Hot Spring in the free roam (gs181), with EoS's
townsfolk and their lines.

    python3 tools/event_editor/ch6b/cafe_spring.py EOS.nds

Writes gs181's placeholder groups 17 (Spinda's Café, EoS P01P04A, map
MAP_SKY_SPINDA_CAFE) and 18 (the Hot Spring, EoS P02P01A, map
MAP_SKY_HOT_SPRING_CH3) into events/sky/scenes/sky_d02p02_scenes.scene, the
hub's dispatch to them, and the crossroads' ways in:

  * the café: the crossroads' stairs (EoS P01P01A enter40, 2x2 at (16, 28)):
    from (7, 3) down to the café (EoS: scn >= [7, 3]), before that "The door
    is still closed"; back up to the crossroads' entry 5 (EoS's layer 9);
  * the Hot Spring: the crossroads' list (EoS's world map) from (7, 0); its
    way out returns to the crossroads' east side (entry 4).

Who is there (EoS's um station sectors; the talk scripts follow EoS's own
branch for each scenario): the café's keepers always (enter.sse layer 0:
Spinda, Wynaut, Wobbuffet), um06 sectors 35 + 36 at (7, 3)-(7, 5), 5 at
(7, 6), um07 sector 2 at (8, 1)-(8, 4), 65 at (8, 5)-(8, 6), 8 from (8, 7),
um08 sector 2 at (9, 0)-(9, 1); the Hot Spring um06 sector 3 at (7, 0)-(7, 5),
5 at (7, 6), um07 sector 10 at (8, 1)-(8, 2), 6 at (8, 3), 8 from (8, 4) (EoS
um0700's choices), its bathers in the water (chapter 5's SKY_ACTOR_EFFECT). EoS's Juice Bar and Recycle Shop are Red's own
(src/spinda_cafe.c, src/recycle_shop.c). Running it again does nothing; ch3/refresh_talk.py
regenerates the talk scripts for every scenario.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE.parent / "ch3"))
sys.path.insert(0, str(HERE.parent / "ch5"))
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
import free_roam_splice as S  # noqa: E402

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
FACING = F.FACING
# EoS's shop coroutines (their menus are not in the demo): the line shown instead
SHOPS = {"CORO_EVENT_S30_04": "The Recycle Shop", "CORO_EVENT_S30_05": "The Recycle Shop",
         "CORO_EVENT_S30_06": "The Recycle Shop", "CORO_EVENT_S30_07": "Spinda's Juice Bar"}
# Hot Spring bathers: the water's depth over each (chapter 5's m05a0603)
BATHERS = {"NPC_MANKII": "STUCK_IN_YELLOW_WATER_MEDIUM2", "NPC_OKORIZARU": "STUCK_IN_YELLOW_WATER_DEEP2",
           "NPC_YARUKIMONO": "STUCK_IN_YELLOW_WATER_MEDIUM"}

CAFE = dict(group=17, level="P01P04A", map="SKY_SPINDA_CAFE", bgm="SKY_SPINDAS_CAFE", what="Spinda's Café (EoS P01P04A)",
            hero=((43, 38, "NORTH"), (43, 40)), exit=(38, 43, 11, 2, "MAP_SKY_CROSSROADS", 5),
            keepers=("enter.sse", 0),
            sets=[("um06", [35, 36], [(7, 3), (7, 4), (7, 5)]), ("um06", [5], [(7, 6)]),
                  ("um07", [2], [(8, n) for n in range(1, 5)]), ("um07", [65], [(8, 5), (8, 6)]),
                  ("um07", [8], [(8, n) for n in range(7, 10)]), ("um08", [2], [(9, 0), (9, 1)])])
SPRING = dict(group=18, level="P02P01A", map="SKY_HOT_SPRING_CH3", bgm="SKY_HEARTWARMING",
              what="the Hot Spring (EoS P02P01A)",
              hero=((35, 30, "NORTH"), (31, 30)), exit=(27, 32, 10, 2, "MAP_SKY_CROSSROADS", 4),
              keepers=None,
              sets=[("um06", [3], [(7, n) for n in range(6)]), ("um06", [5], [(7, 6)]),
                    ("um07", [10], [(8, 1), (8, 2)]), ("um07", [6], [(8, 3)]),
                    ("um07", [8], [(8, n) for n in range(4, 10)])])


def ssa_actors(rom, level, sfile, layers):
    from skytemple_files.common.types.file_types import FileType
    ssa = FileType.SSA.deserialize(rom.rom.getFileByName(f"SCRIPT/{level}/{sfile}"), rom.cfg.script_data)
    out = []
    for li in layers:
        for a in ssa.layer_list[li].actors:
            if not a.actor.name.startswith("NPC_"):
                continue
            x = a.pos.x_relative + a.pos.x_offset / 2
            y = a.pos.y_relative + a.pos.y_offset / 2 + (0 if level == "P02P01A" else F.STATION_Y)
            f = FACING.get(a.pos.direction.name if a.pos.direction else "Down", "SOUTH")
            if level == "P02P01A" and a.actor.name == "NPC_KOOTASU":
                y = 21   # (EoS's 19 is out of reach: the team walks up to 22.5)
            out.append((a.actor.name, x, y, f, a.script_id))
    return out


def num(v):
    return int(v) if v == int(v) else v


def juice_bar(lab):
    """Red's Juice Bar (src/spinda_cafe.c) in place of EoS's: its menu, then each order
    (result 0) served (SPECIAL_TEXT_SPINDA_JUICE_SERVE, its menu again) until the team
    leaves. Only result 0 loops: a loop on "not -1" (Red's café station) never ends here."""
    return (f"    SPECIAL_TEXT SPECIAL_TEXT_SPINDA_JUICE_BAR 0 0   # EoS CORO_EVENT_S30_07: Red's Juice Bar\n"
            f"  LABEL {lab}\n"
            f"    COND_EQUAL 0 {lab + 1}\n"
            f"    JUMP_SCRIPT END_TALK\n"
            f"  LABEL {lab + 1}\n"
            f"    SPECIAL_TEXT SPECIAL_TEXT_SPINDA_JUICE_SERVE 0 0\n"
            f"    JUMP_LABEL {lab}")


RECYCLE = "    SPECIAL_TEXT SPECIAL_TEXT_RECYCLE_SHOP 0 0   # EoS's Recycle Shop (CORO_EVENT_S30_04-06, Project P): Red's"


def talk_script(talk, name, level, src, npc):
    lines = talk.script(name, level, src, npc)
    text = "\n".join(lines)
    labs = iter(range(980, 1000, 2))   # above the draft's labels (900..): renumbered below
    for coro, shop in SHOPS.items():
        if shop == "Spinda's Juice Bar":
            text = re.sub(rf"    # TODO eos: supervision_ExecuteCommon\({coro}\);", lambda _m: juice_bar(next(labs)), text)
        else:
            text = re.sub(rf"    # TODO eos: supervision_ExecuteCommon\({coro}\);", RECYCLE.format(coro), text)
    # EoS's Project P branch (its SUB30_* flags: which of the Recycle Shop's
    # coroutines runs): the shop
    text = re.sub(r"    JUMPIF_ARRAY SUB30_TREASURE_DISCOVER .*?\n(  LABEL (\d+)\n)(?=    JUMP_SCRIPT END_TALK)",
                  RECYCLE.format("Project P") + "\n", text, flags=re.S)
    # the same coroutine twice in a row (EoS: one per flag branch): once
    out = []
    for ln in text.split("\n"):
        if not (out and ln == out[-1] and ln.startswith("    SPECIAL_TEXT SPECIAL_TEXT_RECYCLE_SHOP")):
            out.append(ln)
    text = "\n".join(out)
    return S.renumber(text)


def build(rom, talk, m, done):
    g = m["group"]
    scripts, actors, secs, labels, jumps = [], [], {}, [], []

    def row(npc, x, y, f, sid, sfile, bathe=False):
        kind = E.ACTORS.get(npc, (None, f"SKY_LIVES_{npc}"))[1]
        stand = "ch3_stand"
        if bathe and npc in BATHERS:
            stand = f"ch6b_bathe_{BATHERS[npc].lower()}"
        t = ""
        if sid > 0:
            src = (f"{sfile}{sid:02d}" if sfile.startswith("um") else f"enter{sid:02d}")
            tn = f"g{g}_talk_{src}"
            if tn not in done:
                scripts.append(talk_script(talk, tn, m["level"], src, npc))
                scripts.append("")
                done.add(tn)
            t = f" script2={tn}"
        return f"    actor kind={kind} facing={f} x={num(x)} y={num(y)} script={stand}{t}   # EoS {npc}"

    # sector 1: the keepers (always there)
    if m["keepers"]:
        rows = [row(n, x, y, f, sid, "enter") for n, x, y, f, sid in ssa_actors(rom, m["level"], "enter.sse", [0])]
        actors += [f"actors g{g}_s1_lives"] + rows + ["end", ""]
        secs[1] = f"    sector actors=g{g}_s1_lives"
    # sectors 2..: the scenario sets
    for k, (sfile, layers, scns) in enumerate(m["sets"]):
        sec = 2 + k
        rows = [row(n, x, y, f, sid, sfile, bathe=m["level"] == "P02P01A")
                for n, x, y, f, sid in ssa_actors(rom, m["level"], f"{sfile}.sss", layers)]
        actors += [f"actors g{g}_s{sec}_lives"] + rows + ["end", ""]
        secs[sec] = f"    sector actors=g{g}_s{sec}_lives"
        jumps += [f"    JUMPIF_SCENE_EQ SCENARIO_MAIN {a} {b} {sec}   # {sfile} sector {'+'.join(map(str, layers))}" for a, b in scns]
        labels += [f"  LABEL {sec}", f"    SELECT_LIVES group=-1 sector={sec}", "    JUMP_LABEL 1"]
    # sector 10: the hero and the partner at the entry
    (hx, hy, hf), (px, py) = m["hero"]
    actors += [f"actors g{g}_s10_lives", f"    actor kind=0 facing={hf} x={hx} y={hy} script=ch3_hero   # entry 1",
               f"    actor kind=4 facing={hf} x={px} y={py} script=ch3_partner", "end", ""]
    secs[10] = f"    sector actors=g{g}_s10_lives"
    ex, ey, ew, eh, tmap, tlink = m["exit"]
    scripts += [f"script g{g}_exit0 control=GETOUT_NORMAL type=SCRIPT_TYPE_02   # to {tmap[4:]} (entry {tlink})",
                "    DEBUGINFO", f"    SKY_GOTO_MAP {tmap} {tlink}", "    HALT", "end", "",
                "```c", f"/* EoS {m['level']} enter.sse: the way out */",
                f"static const struct GroundEventData s_gs181_g{g}_s0_evts[] = {{",
                f"    {{ {ew}, {eh}, 0, 0, {{ {ex}, {ey}, 0, 0 }}, &s_gs181_g{g}_exit0_sref }},", "};", "```", ""]
    secs[0] = f"    sector events=g{g}_s0_evts station={g}"
    st = [f"script g{g}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # {m['what']}",
          "    DEBUGINFO", f"    SELECT_MAP {m['map']}",
          "    UPDATE_VARINT CALC_SET PARTNER1_KIND 2   # the partner (lives kind 4) follows the hero"]
    if 1 in secs:
        st.append("    SELECT_LIVES group=-1 sector=1   # the café's keepers")
    st += jumps + ["    JUMP_LABEL 1"] + labels + ["  LABEL 1", "    SELECT_LIVES group=-1 sector=10",
                                                       "    SELECT_EVENTS -1 0   # the way out",
                                                       f"    BGM_SWITCH {m['bgm']}", "    FADE_IN wait=FALSE frames=-1",
                                                       "    RET", "end", ""]
    sectors = [f"sectors g{g}"] + [secs.get(i, "    sector") for i in range(max(secs) + 1)] + ["end"]
    return scripts + actors + st, sectors


EXTRA_SCRIPTS = "\n".join(
    [f"""script ch6b_bathe_{d.lower()}   # in the Hot Spring's water, as chapter 5's bathers (m05a0603)
    DEBUGINFO
    SELECT_ANIMATION 4
    CLEAR_OBJ_FLAGS 0x1000000   # EoS ResetOutputAttribute(256): no shadow
    SKY_ACTOR_EFFECT effect={d} dy=-8
    HALT
end
""" for d in sorted(set(BATHERS.values()))])

CROSS_STAIRS = """script g5_cafe control=GETOUT_NORMAL type=SCRIPT_TYPE_02   # EoS P01P01A enter40: the stairs to Spinda's Café
    DEBUGINFO
    JUMPIF_SCENE_LT SCENARIO_MAIN 7 3 0
    SKY_GOTO_MAP MAP_SKY_SPINDA_CAFE 1   # EoS main_EnterGround(LEVEL_P01P04A) from scn [7, 3]
    HALT
  LABEL 0
    MSG_INSTANT text="{CENTER_ALIGN}The door is still closed, so you can't get in.{WAIT_PRESS}\\n{CENTER_ALIGN}It seems like they're still getting ready."
    JUMP_SCRIPT END_TALK
end

script g5_hot_spring control=GETOUT_NORMAL type=SCRIPT_TYPE_02   # the crossroads' list: the Hot Spring (EoS's world map)
    DEBUGINFO
    TEXTBOX_CLEAR
    SKY_GOTO_MAP MAP_SKY_HOT_SPRING_CH3 1
    HALT
end
"""


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    s = OUT.read_text()
    if "MAP_SKY_SPINDA_CAFE" in s:
        print("already there")
        return
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    done = set()
    new_text, new_sectors = [], []
    for m in (CAFE, SPRING):
        body, sectors = build(rom, talk, m, done)
        g = m["group"]
        # the placeholder station goes, the group's scripts take its place
        hdr = re.search(rf"^script g{g}_s0_station .*placeholder.*$", s, re.M).group(0)
        a, b = S.block(s, hdr)
        s = s[:a] + "\n".join(body) + "\n" + s[b:]
        sa = s.index(f"sectors g{g}\n")
        sb = s.index("\nend\n", sa) + len("\nend\n")
        s = s[:sa] + "\n".join(sectors) + "\n" + s[sb:]
    # helper scripts and the crossroads' stairs, with the other shared scripts (before
    # the tables that name them)
    anchor = s.index("script ch3_stand ")
    s = s[:anchor] + EXTRA_SCRIPTS + "\n" + CROSS_STAIRS + "\n" + s[anchor:]
    # the hub: the two maps
    s = s.replace("    COND_EQUAL MAP_SKY_GUILD_BIDOOF_ROOM 15\n",
                  "    COND_EQUAL MAP_SKY_GUILD_BIDOOF_ROOM 15\n    COND_EQUAL MAP_SKY_SPINDA_CAFE 16\n"
                  "    COND_EQUAL MAP_SKY_HOT_SPRING_CH3 17\n", 1)
    i = s.index("  LABEL 15\n", s.index("script g0_s0_station"))
    j = s.index("\n", s.index("JUMP_STATION", i)) + 1
    s = s[:j] + "  LABEL 16\n    JUMP_STATION 17 0   # cafe\n  LABEL 17\n    JUMP_STATION 18 0   # spring\n" + s[j:]
    # the crossroads: the stairs' event, entry 5 (back from the café, EoS's layer 9)
    s = s.replace("    { 3, 14, 0, 0, { 51, 17, 0, 0 }, &s_gs181_g5_cross_exploration_sref },\n",
                  "    { 3, 14, 0, 0, { 51, 17, 0, 0 }, &s_gs181_g5_cross_exploration_sref },\n"
                  "    { 4, 2, 0, 0, { 14, 28, 0, 0 }, &s_gs181_g5_cafe_sref },   /* EoS enter40: the café's door (EoS 2x2 at (16, 28), in the boulder: here the 2 tiles in front of it too) */\n", 1)
    s = s.replace("""    COND_EQUAL 4 7
    JUMP_LABEL 4
""", """    COND_EQUAL 4 7
    COND_EQUAL 5 9
    JUMP_LABEL 4
""", 1)
    s = s.replace("""  LABEL 7
    SELECT_LIVES group=-1 sector=13
    JUMP_LABEL 8
""", """  LABEL 7
    SELECT_LIVES group=-1 sector=13
    JUMP_LABEL 8
  LABEL 9
    SELECT_LIVES group=-1 sector=16   # entry 5: up the café's stairs
    JUMP_LABEL 8
""", 1)
    sa = s.index("sectors g5\n")
    sb = s.index("\nend\n", sa)
    s = s[:sb] + "\n    sector actors=g5_s16_lives" + s[sb:]
    anchor = s.index("\nstations\n")
    s = s[:anchor] + """
actors g5_s16_lives
    actor kind=0 facing=SOUTH x=15 y=25.5 script=ch3_hero   # entry 5 (from Spinda's Café, EoS layer 9)
    actor kind=4 facing=SOUTH x=18 y=25.5 script=ch3_partner
end
""" + s[anchor:]
    # the crossroads' lists from (7, 0): the Hot Spring after Waterfall Cave
    s = re.sub(r'(    CHOICE label=6 text="Waterfall Cave"\n)', r'\1    CHOICE label=12 text="Hot Spring"\n', s)
    s = s.replace("""  LABEL 11
    TEXTBOX_CLEAR
""", """  LABEL 12
    JUMP_SCRIPT g5_hot_spring_body
  LABEL 11
    TEXTBOX_CLEAR
""", 1)
    s = s.replace("    JUMP_SCRIPT g5_hot_spring_body\n", "    TEXTBOX_CLEAR\n    SKY_GOTO_MAP MAP_SKY_HOT_SPRING_CH3 1\n    HALT\n", 1)
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        mm = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if mm:
            lines[k] = f"    DEBUGINFO line={k + 1}" + (mm.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: Spinda's Café (g17), the Hot Spring (g18), {len(done)} talk scripts")
    if talk.todo:
        print("TODO in talk scripts:\n  " + "\n  ".join(talk.todo), file=sys.stderr)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
