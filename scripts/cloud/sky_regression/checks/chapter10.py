"""Chapter 10 (EoS's M10 scripts, "The Mystery of Fogbound Lake":
documentation/Features/SkyChapter10.md): `ch10` boots at (11, 0)
(DEBUG_BOOT_EVENT=SKY_CH10_START): EVENT_M10_01 (the card, Steam Cave's way in),
the free roam, the way on, EVENT_M10_03 (the guild at the lake) into Steam Cave;
`ch10peak` plays EVENT_M10_09 into Steam Cave Peak, the Groudon fight,
m10a1101's save, Continue, Fogbound Lake and chapter 11's start at (12, 0)."""

from harness import check, expect

from .chapter2 import maps_in_order

# Red's dungeon ids the EoS dungeons are on (src/sky_story.c)
STEAM_CAVE, UPPER_STEAM_CAVE, STEAM_CAVE_PEAK = 11, 12, 16
PEAK_MAPS = [("m10a0901", "MAP_SKY_STEAM_CAVE_PEAK"), ("m10a0902", "MAP_SKY_FOGGY_FOREST_END_CH10"),
             ("m10a0903", "MAP_SKY_STEAM_CAVE_PEAK"), ("m10a0904", "MAP_SKY_STEAM_CAVE"),
             ("m10a0905", "MAP_SKY_STEAM_CAVE_PEAK")]
LAKE_MAPS = [("m10a1201", "MAP_SKY_FOGBOUND_LAKE"), ("m10a1202", "MAP_SKY_FOGBOUND_LAKE_GEYSERS"),
             ("m10a1204", "MAP_SKY_FOGBOUND_LAKE"), ("m10a1205", "MAP_SKY_TIME_FLOW_CH10"),
             ("m10a1206", "MAP_SKY_FOGBOUND_LAKE"), ("m10a1207", "MAP_SKY_FOGBOUND_LAKE_GEYSERS"),
             ("m10a1208", "MAP_SKY_FOGBOUND_LAKE"), ("m10a1209", "MAP_SKY_FOGBOUND_LAKE_TIME_GEAR"),
             ("m10a1210", "MAP_SKY_FOGBOUND_LAKE"), ("m10a1211", "MAP_SKY_FOGBOUND_LAKE_TIME_GEAR"),
             ("m10a1212", "MAP_SKY_TIME_FLOW_CH10"), ("m10a1213", "MAP_SKY_FOGBOUND_LAKE"),
             ("m10a1213's world map", "MAP_SKY_WORLD_MAP_CH10"), ("the clouds lift", "MAP_SKY_WORLD_MAP_2")]


@check("ch10", "(11, 0) plays EVENT_M10_01 (the card, m10a0101) to the free roam at Steam Cave's way in (11, 1)")
def ch10_arrival(t):
    r = yield from maps_in_order(t, [("m10a0101", "MAP_SKY_STEAM_CAVE"), ("the way in", "MAP_SKY_STEAM_CAVE_CH3")],
                                 lambda f: t.events.get("ch10_free") == f.n)
    sc, where, _ = t.run.data["ch10_free"]
    expect(sc == (11, 1), f"scenario {sc}")
    return f"{r}; the free roam at {sc}"


@check("ch10", "The way on (m10a0201, \"Yes\") plays EVENT_M10_03 (m10a0301: the guild at the lake, Team Skull's "
               "gas) and enters Steam Cave at (11, 2)")
def ch10_way_on(t):
    r = yield from maps_in_order(t, [("m10a0201", "MAP_SKY_STEAM_CAVE"), ("m10a0301", "MAP_SKY_FOGGY_FOREST_END_CH10")],
                                 lambda f: t.events.get("ch10_dungeon") == f.n)
    sc, loc = t.run.data["ch10_dungeon"]
    expect(sc == (11, 2), f"scenario {sc}")
    expect(loc[0] == STEAM_CAVE, f"dungeon {loc} (expected {STEAM_CAVE}: Frosty Forest plays Steam Cave)")
    return f"{r}; into Steam Cave at {sc}"


@check("ch10peak", "Upper Steam Cave cleared at (11, 4) plays EVENT_M10_09 in EoS's order (the peak, the guild at "
                   "the lake, the base camp, Groudon) into Steam Cave Peak at (11, 5)")
def ch10_peak(t):
    r = yield from maps_in_order(t, PEAK_MAPS, lambda f: t.events.get("ch10_peak") == f.n)
    sc, loc = t.run.data["ch10_peak"]
    expect(sc == (11, 5), f"scenario {sc}")
    expect(loc[0] == STEAM_CAVE_PEAK, f"dungeon {loc} (expected {STEAM_CAVE_PEAK}: Magma Cavern Pit plays the peak)")
    return f"{r}; the peak {loc} at {sc}"


@check("ch10peak", "The Groudon fight is won; EVENT_M10_11_12: m10a1101 (Uxie) to its save")
def ch10_groudon(t):
    yield from t.wait_event("ch10_peak_left")
    expect("ch10peak_fight" in t.events, "no fight on the peak's floor")
    yield from t.wait_event("ch10_saved")
    sc, where = t.run.data["ch10_saved"]
    expect(where == "MAP_SKY_STEAM_CAVE_PEAK", f"saved on {where}")
    return f"saved on {where} at {sc}"


@check("ch10peak", "Continue from m10a1101's save plays Fogbound Lake's scenes in EoS's order (m10a1201 .. "
                   "m10a1213), then (12, 0): chapter 11's card and crew room")
def ch10_lake(t):
    yield from t.wait_event("ch10_continued")
    r = yield from maps_in_order(t, LAKE_MAPS + [("m11a0101", "MAP_SKY_GUILD_CREW_ROOM_CH11")],
                                 lambda f: t.events.get("ch10_next_chapter") == f.n)
    sc, where = t.run.data["ch10_next_chapter"]
    expect(sc == (12, 0), f"scenario {sc}")
    return f"{r}; chapter 11: {where} at {sc}"


@check("ch10rest", "Upper Steam Cave's rest stop (a one-layer EoS map) draws, and its way on (m10a0601) enters "
                   "Upper Steam Cave at (11, 4)")
def ch10_rest_stop(t):
    yield from t.wait_event("rest_free")
    sc, where, colours = t.run.data["rest_free"]
    expect(where == "MAP_SKY_UPPER_STEAM_CAVE_CH3", f"free roam on {where}")
    expect(colours >= 8, f"the map drew {colours} colours (a broken map draws a few)")
    yield from t.wait_event("rest_dungeon")
    sc2, loc = t.run.data["rest_dungeon"]
    expect(loc[0] == UPPER_STEAM_CAVE, f"dungeon {loc} (expected {UPPER_STEAM_CAVE}: Frosty Grotto plays Upper Steam Cave)")
    return f"{where} at {sc} ({colours} colours); into Upper Steam Cave at {sc2}"
