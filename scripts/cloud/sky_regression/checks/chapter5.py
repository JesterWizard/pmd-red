"""Chapter 5 (documentation/Features/SkyChapter5.md): the `ch5` ROM boots at
chapter 5's start (DEBUG_BOOT_EVENT=SKY_CH5_START, scenario (6, 0)) and plays
the card, the morning and its save, Continue, EVENT_M05_01_02 (the address,
the vision, the world map, "Understood?") to free roam at (6, 2); the
`ch5cave` ROM starts at the crossroads' "Waterfall Cave"
(SKY_WATERFALL_CAVE_ENTER_EVENT) and plays EVENT_M05_03 into the dungeon,
B1F-B8F, EVENT_M05_06_09 to the Hot Spring's save, the night, Wigglytuff
(7, 0) and the demo's end."""

import os

import numpy as np
from PIL import Image

from game import ROOT
from harness import check, expect

from .chapter2 import maps_in_order

BRIEFING_MAPS = [
    ("m05a0101", "MAP_SKY_GUILD_B2F_CH5"), ("m05a0102", "MAP_SKY_WATERFALL_VISION"),
    ("m05a0103", "MAP_SKY_WATERFALL_VISION_2"), ("m05a0104", "MAP_SKY_GUILD_B2F_CH5"),
    ("m05a0202", "MAP_SKY_WORLD_MAP"), ("m05a0203", "MAP_SKY_GUILD_B2F_CH5"),
]
ENTER_MAPS = [
    ("m05a0301", "MAP_SKY_WATERFALL"), ("m05d0314", "MAP_SKY_WATERFALL"),
    ("m05a0302", "MAP_SKY_WATERFALL_CAVE"), ("m05a0303", "MAP_SKY_WATERFALL"),
    ("m05a0304", "MAP_SKY_WATERFALL_CAVE"),
]
CLEARED_MAPS = [
    ("m05a0601", "MAP_SKY_WATERFALL_CAVE_DEPTHS"), ("m05a0602", "MAP_SKY_HOT_SPRING_SKY"),
    ("m05a0603", "MAP_SKY_HOT_SPRING"), ("m05a0604", "MAP_SKY_WORLD_MAP"), ("m05a0606", "MAP_SKY_HOT_SPRING"),
    ("m05a0701", "MAP_SKY_GUILD_B2F_CH5"), ("m05a0704", "MAP_SKY_THAT_SHAPE"),
    ("m05a0705", "MAP_SKY_GUILD_B2F_CH5"), ("c00a0601", "MAP_SKY_GUILD_MESS_HALL"),
    ("m05a0802", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5"), ("m03d0312", "MAP_SKY_TREASURE_TOWN_WEST_CH5"),
    ("m03d0412", "MAP_SKY_TREASURE_TOWN_SQUARE_CH5"), ("m05a0911", "MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH5"),
]


@check("ch5", "Chapter 5's card ('The First Official Exploration', over the waterfall) shows at its start, "
              "before the save prompt")
def ch5_chapter_card(t):
    card = np.asarray(Image.open(ROOT / "graphics/custom/chapter_cards/chapter5.png").convert("RGB")).astype(int)
    best = (1e9, 0)
    while True:
        f = yield from t.next("chapter 5's card")
        if "save your adventure" in f.text:
            break
        if f.n % 4 == 0:
            best = min(best, (float(np.abs(f.fb.astype(int) - card).mean()), f.n))
    expect(best[0] < 14, f"no frame like chapter5.png before the save prompt (closest: {best[0]:.1f} at {best[1]})")
    return f"on screen at {best[1]} (mean difference {best[0]:.1f})"


@check("ch5", "The morning at (6, 0) saves; Continue from that save comes back to the crew room's free roam")
def ch5_morning_continue(t):
    yield from t.wait_event("ch5_morning_continued")
    where = t.run.data.get("ch5_morning_continued")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"Continue went to {where}")
    return f"Continue: {where}"


@check("ch5", "Leaving the crew room at (6, 0) plays EVENT_M05_01_02's scenes in EoS's order (the vision, "
              "the world map), to free roam at (6, 2)")
def ch5_briefing(t):
    yield from t.wait_event("ch5_briefing_start")
    r = yield from maps_in_order(t, BRIEFING_MAPS, lambda f: t.events.get("ch5_briefing_free") == f.n)
    sc, where = t.run.data["ch5_briefing_free"]
    expect(sc == (6, 2), f"scenario {sc}")
    return f"{r}; free roam at {sc} on {where}"


@check("ch5cave", "The crossroads' Waterfall Cave plays EVENT_M05_03's scenes in order, then enters the "
                  "dungeon at (6, 5)")
def ch5_enter(t):
    r = yield from maps_in_order(t, ENTER_MAPS, lambda f: "ch5_cave_start" in t.events and t.events["ch5_cave_start"] <= f.n)
    sc, loc = t.run.data["ch5_cave_start"]
    expect(sc == (6, 5), f"scenario {sc}")
    expect(loc[0] == 3, f"dungeon {loc}")
    return r


@check("ch5cave", "Waterfall Cave cleared: EVENT_M05_06_09's scenes in order (the depths, the Hot Spring, "
                  "the save, 'That shape...', the night, Wigglytuff); the demo ends at (7, 0)")
def ch5_cleared(t):
    yield from t.wait_event("ch5_left_cave")
    r = yield from maps_in_order(t, CLEARED_MAPS, lambda f: t.events.get("ch5_demo_end") == f.n)
    sc = t.run.data["ch5_demo_end"]
    expect(sc == (7, 0), f"scenario {sc}")
    expect("ch5_saved" in t.events, "no save at the Hot Spring")
    return r



# Debugging (not a regression check): SKY_CH5_SNAPS=1 ... -k snaps writes a
# frame 150 frames into each new map to build/sky_tests/shots/.
if os.environ.get("SKY_CH5_SNAPS"):
    def _snaps(t):
        last, seen, pending = None, {}, None
        while True:
            f = yield
            if f is None:
                return f"{sum(seen.values())} maps"
            name = t.game.map_name(f) if t.game.map_id(f) is not None else None
            if name and name != last:
                seen[name] = seen.get(name, 0) + 1
                pending, last = (f.n + 150, f"{name}_{seen[name]}"), name
            elif pending and f.n == pending[0]:
                t.snap(f, pending[1])
                pending = None

    for _rom in ("ch5", "ch5cave"):
        check(_rom, "snaps: a frame into each new map", name=f"{_rom}_snaps")(_snaps)
