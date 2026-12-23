"""Chapter 12 (EoS's m14a0901 on and its M15 scripts, its chapter 12, "The Only
Option": documentation/Features/SkyChapter12.md): `ch11lake` goes on from chapter
11's save into chapter 12's card to B2F at (15, 4); `ch12cave` takes the
crossroads' Crystal Cave (EVENT_M15_01); `ch12crystals` plays the crystal room's
hint and puzzle (EVENT_M15_05, _06) into Crystal Crossing; `ch12lake` plays
EVENT_M15_09, the Grovyle fight, EVENT_M15_10_12's save and, Continued, the
guild to the demo's end at (17, 0)."""

from harness import check, expect

from .chapter2 import maps_in_order

# Red's dungeon ids chapter 12's dungeons are on (src/sky_story.c)
CRYSTAL_CAVE, CRYSTAL_CROSSING, CRYSTAL_LAKE = 19, 20, 28


@check("ch11lake", "Continued after chapter 11's save, EVENT_M14_08_09 goes on in EoS's order (m14a0901: the "
                   "card, the dizzy spell, m15b0904's vision of Crystal Lake, m14a0903, m14d0812, m14a0905) to "
                   "the free roam on B2F at (15, 4)")
def ch12_morning(t):
    yield from t.wait_event("ch11_continued")
    r = yield from maps_in_order(t, [("m14a0901", "MAP_SKY_GUILD_B2F_CH12"), ("c00a0701", "MAP_SKY_MT_BRISTLE_PEAK"),
                                     ("m15b0904", "MAP_SKY_CRYSTAL_LAKE_PATH_4"),
                                     ("m14a0903", "MAP_SKY_GUILD_B2F_CH12"),
                                     ("m14d0812", "MAP_SKY_UNDERGROUND_LAKE_CH12"),
                                     ("m14a0905", "MAP_SKY_GUILD_B2F_CH12")],
                                 lambda f: t.events.get("ch12_b2f") == f.n)
    sc, where = t.run.data["ch12_b2f"]
    expect(sc == (15, 4), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch12cave", "The crossroads' \"Crystal Cave\" at (15, 4) plays EVENT_M15_01 (m15a0101) into Crystal Cave "
                   "at (16, 1)")
def ch12_cave(t):
    r = yield from maps_in_order(t, [("m15a0101", "MAP_SKY_CRYSTAL_CAVE")],
                                 lambda f: t.events.get("ch12_cave_dungeon") == f.n)
    sc, loc = t.run.data["ch12_cave_dungeon"]
    expect(sc == (16, 1), f"scenario {sc}")
    expect(loc[0] == CRYSTAL_CAVE, f"dungeon {loc} (expected {CRYSTAL_CAVE}: Stormy Sea plays Crystal Cave)")
    return f"{r}; into Crystal Cave at {sc}"


@check("ch12cave16", "The crossroads' \"Crystal Cave\" at (16, 0) (the day after (15, 4)'s address) plays "
                     "EVENT_M15_01 (m15a0101) into Crystal Cave at (16, 1), as EoS's >= (15, 4) (it went into "
                     "Crystal Crossing)")
def ch12_cave16(t):
    return (yield from ch12_cave(t))


@check("ch12crystals", "The crystal room draws; the partner's talk plays the hint (m15a0501); the three crystals "
                       "touched to blue play EVENT_M15_06 (m15a0601, m15a0602, m15b0603) into Crystal Crossing")
def ch12_crystals(t):
    yield from t.wait_event("ch12_room")
    sc, where, _, colours = t.run.data["ch12_room"]
    expect(where == "MAP_SKY_CRYSTAL_CAVE_DEPTHS", f"free roam on {where}")
    expect(colours >= 8, f"the map drew {colours} colours (a broken map draws a few)")
    yield from t.wait_event("ch12_hint")
    expect("three crystals" in (t.run.data["ch12_hint"] or ""), f"the hint: {t.run.data['ch12_hint']!r}")
    r = yield from maps_in_order(t, [("m15a0601", "MAP_SKY_CRYSTAL_CAVE_DEPTHS"), ("m15a0602", "MAP_SKY_CRYSTAL_CAVE_VIEW"),
                                     ("m15b0603", "MAP_SKY_CRYSTAL_CROSSING")],
                                 lambda f: t.events.get("ch12_crossing_dungeon") == f.n)
    sc2, loc = t.run.data["ch12_crossing_dungeon"]
    expect(loc[0] == CRYSTAL_CROSSING, f"dungeon {loc} (expected {CRYSTAL_CROSSING}: Silver Trench plays Crystal Crossing)")
    return f"{where} at {sc} ({colours} colours), the hint; {r}; into Crystal Crossing at {sc2}"


@check("ch12lake", "Crystal Crossing cleared plays EVENT_M15_09 in EoS's order (m15b0901 .. m15b0909) into "
                   "Crystal Lake")
def ch12_lake(t):
    r = yield from maps_in_order(t, [("m15b0901", "MAP_SKY_CRYSTAL_LAKE_PATH"), ("m15b0902", "MAP_SKY_CRYSTAL_LAKE_VIEW"),
                                     ("m15b0903", "MAP_SKY_CRYSTAL_LAKE_PATH_2"), ("m15b0904", "MAP_SKY_CRYSTAL_LAKE_PATH_4"),
                                     ("m15b0905", "MAP_SKY_CRYSTAL_LAKE_PATH_2"), ("m15b0906", "MAP_SKY_CRYSTAL_LAKE_PATH_4"),
                                     ("m15b0907", "MAP_SKY_CRYSTAL_LAKE_PATH_3"), ("m15b0908", "MAP_SKY_CRYSTAL_LAKE_VIEW_2"),
                                     ("m15b0909", "MAP_SKY_CRYSTAL_LAKE")],
                                 lambda f: t.events.get("ch12_lake") == f.n)
    sc, loc = t.run.data["ch12_lake"]
    expect(loc[0] == CRYSTAL_LAKE, f"dungeon {loc} (expected {CRYSTAL_LAKE}: Pitfall Valley plays Crystal Lake)")
    return f"{r}; Crystal Lake {loc} at {sc}"


@check("ch12lake", "The Grovyle fight; EVENT_M15_10_12 (m15b1001, the world map's clouds parting over Crystal "
                   "Crossing) to its save; Continued: the crew room (m15b1101), B2F (m15b1201) to the demo's end "
                   "at (17, 0)")
def ch12_grovyle(t):
    yield from t.wait_event("ch12_lake_left")
    expect("ch12lake_fight" in t.events, "no fight on the lake's floor")
    r = yield from maps_in_order(t, [("m15b1001", "MAP_SKY_CRYSTAL_LAKE"), ("the world map", "MAP_SKY_WORLD_MAP_4"),
                                     ("the clouds part", "MAP_SKY_WORLD_MAP_5")],
                                 lambda f: t.events.get("ch12_saved") == f.n)
    r2 = yield from maps_in_order(t, [("m15b1101", "MAP_SKY_GUILD_CREW_ROOM_CH12"), ("m15b1201", "MAP_SKY_GUILD_B2F_CH12")],
                                  lambda f: t.events.get("ch12_demo_end") == f.n)
    sc = t.run.data["ch12_demo_end"]
    expect(sc == (17, 0), f"scenario {sc}")
    return f"{r}; saved; {r2}; the demo's end at {sc}"


@check("ch12lake", "After the demo's end: its note (\"You may continue to play the game normally, but no new events "
                   "will occur until an update is released\"), then the free roam at the crossroads at (17, 0)")
def ch12_after_demo(t):
    yield from t.wait_event("ch12_after_demo")
    note = (t.run.data.get("ch12_demo_note") or "").replace("\n", " ")
    expect("continue to play the game" in note and "until an update is released" in note, f"the note {note!r}")
    sc, where = t.run.data["ch12_after_demo"]
    expect(sc == (17, 0), f"scenario {sc} in the free roam")
    return f"the note, then the free roam on {where} at {sc}"
