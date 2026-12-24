"""Chapter 19 (EoS's M24 scripts: documentation/Features/SkyChapter19.md):
`ch19` plays the guild farewell and the crossing to the Hidden Land's shore."""

import re
from pathlib import Path

from harness import check, expect


@check("ch19", "The guild's farewell and the crossing: ashore on the Hidden Land (m24a0301)")
def ch19_shore(t):
    yield from t.wait_event("ch19_shore")
    sc, where = t.run.data["ch19_shore"]
    expect(where == "MAP_SKY_HIDDEN_LAND", f"map {where}")
    return f"ashore on the Hidden Land at {sc}"


@check("ch19tower", "The Hidden Highland cleared: the ascent (m24a0801..0804) into EoS 40")
def ch19_ascent(t):
    yield from t.wait_event("ch19_summit")
    sc, loc = t.run.data["ch19_summit"]
    expect(loc[0] == 23, f"dungeon {loc}")   # EoS 40 on Red's Western Cave
    return f"up the tower into EoS 40 at {sc}"


@check("ch19faint", "Beaten back out of the Hidden Highland: m24a0701 to the tower entrance's free roam")
def ch19_beaten(t):
    yield from t.wait_event("ch19_beaten")
    sc, where = t.run.data["ch19_beaten"]
    expect(where == "MAP_SKY_TEMPORAL_TOWER", f"map {where}")
    return f"back at the tower entrance at {sc}"


@check("ch19highland", "Into the Hidden Highland: the team keeps its levels (not Joyous Tower's Lv. 1)")
def ch19_levels(t):
    yield from t.wait_event("ch19_highland")
    loc, levels = t.run.data["ch19_highland"]
    expect(loc[0] != 23 and levels, f"dungeon {loc}, levels {levels}")
    expect(all(v == 50 for v in levels), f"levels {levels}, not 50")
    return f"in the Hidden Highland at Lv. {levels}"


@check("tools", "Chapter 19's floors: generated ones on tileset ids below 64, the summit room's one leader slot")
def ch19_floors(t):
    root = Path(t.env["root"])
    ids = dict(re.findall(r"#define (SKY_\w+_TILESET) (0x[0-9A-Fa-f]+|\d+)",
                          (root / "include" / "sky_story.h").read_text()))
    # ids from 64 up are drawn as pre-drawn boss rooms: a generated floor there is black
    story = (root / "src" / "sky_story.c").read_text()
    high = [name for name, ts in re.findall(
        r"struct SkyDungeon (\w+) = \{\s*\w+, \w+, (SKY_\w+_TILESET), FIXED_ROOM_NONE", story)
        if int(ids[ts], 0) >= 64]
    expect(not high, f"generated floors on pre-drawn ids: {high}")
    # room code 22 is the leader's team slot (a boss on it moves the leader out of the room)
    text = (root / "src" / "data" / "sky_temporal_summit_floors.h").read_text()
    room = re.search(r"sTemporalSummitRoom1\[\] = \{(.*?)\};", text, re.S).group(1)
    cells = [int(x, 16) for x in re.findall(r"0x([0-9a-f]{2})", room)][3:]
    leaders = sum(1 for i, v in enumerate(cells) if v == 22 and cells[i - 1] == 0x0E)
    expect(leaders == 1, f"{leaders} leader slots in the summit room")
    # room code 17 is Red's Diglett slot: nothing can hit a boss spawned on it
    stuck = [f.name for f in (root / "src" / "data").glob("sky_*_floors.h")
             for block in re.findall(r"struct SkyBoss \w+\[\] = \{(.*?)\n\};", f.read_text(), re.S)
             if re.search(r"\{ MONSTER_\w+, 17,", block)]
    expect(not stuck, f"bosses on the Diglett room code: {stuck}")
    return "leader slot 1, generated floors below id 64, no boss on code 17"
