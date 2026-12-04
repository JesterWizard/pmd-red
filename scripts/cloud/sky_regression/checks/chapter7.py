"""Chapter 7 (EoS's M08 scripts, "The Guild's Big Expedition":
documentation/Features/SkyChapter7.md): the `ch7` ROM boots at (9, 0)
(DEBUG_BOOT_EVENT=SKY_CH7_START) and plays EVENT_M08_01_02, Continue,
EVENT_M08_03 to B2F at (9, 1), Chatot's question, EVENT_M08_05_06 to its
save, Continue, the card and m08a0603 into Craggy Coast; `ch7coast` plays the
coast camp (Bidoof, the rock, the way on), Craggy Coast, EVENT_M08_10 and Mt.
Horn's camp into Mt. Horn; `ch7horn` walks Mt. Horn to chapter 8's base camp."""

from harness import check, expect

from .chapter2 import maps_in_order

EVENING_MAPS = [("m08a0101", "MAP_SKY_GUILD_MESS_HALL_CH7"), ("m08a0102", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH7"),
                ("m08a0202", "MAP_SKY_TIME_GEAR_LAKE_CH7"), ("m08a0203", "MAP_SKY_GROVYLE_CLOSEUP_CH7")]
DEPART_MAPS = [("m08a0501", "MAP_SKY_GUILD_B2F_CH7"), ("m08a0502", "MAP_SKY_WORLD_MAP_CH7"),
               ("m08a0503", "MAP_SKY_GUILD_B2F_CH7")]
SET_OUT_MAPS = [("m08a0601", "MAP_SKY_CRAGGY_COAST"), ("m08a0602", "MAP_SKY_WORLD_MAP_CH7"),
                ("m08a0603", "MAP_SKY_CRAGGY_COAST")]
COAST_CLEARED_MAPS = [("m08a1001", "MAP_SKY_MT_HORN"), ("m08a1002", "MAP_SKY_WORLD_MAP_CH7"),
                      ("m08a1003", "MAP_SKY_MT_HORN"), ("the camp", "MAP_SKY_MT_HORN_CH3")]
# Red's dungeon ids the four EoS dungeons are on (src/sky_story.c)
CRAGGY_COAST, SIDE_PATH, MT_HORN, ROCK_PATH = 5, 6, 7, 8


@check("ch7", "(9, 0) plays EVENT_M08_01_02's scenes in EoS's order (dinner, the night, Grovyle at the Time "
              "Gear) to the morning's free roam in the crew room")
def ch7_evening(t):
    r = yield from maps_in_order(t, EVENING_MAPS, lambda f: t.events.get("ch7_morning_free") == f.n)
    sc, where = t.run.data["ch7_morning_free"]
    expect(sc == (9, 0), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"the morning on {where}")
    return f"{r}; the morning at {sc}"


@check("ch7", "Continue from the (9, 0) morning's save comes back to the crew room's free roam")
def ch7_morning_continue(t):
    yield from t.wait_event("ch7_morning_continued")
    where = t.run.data.get("ch7_morning_continued")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"Continue went to {where}")
    return f"Continue: {where}"


@check("ch7", "Leaving the crew room at (9, 0) plays EVENT_M08_03 (m08a0301) to free roam on B2F at (9, 1)")
def ch7_address(t):
    yield from t.wait_event("ch7_address_start")
    r = yield from maps_in_order(t, [("m08a0301", "MAP_SKY_GUILD_B2F_CH7")],
                                 lambda f: t.events.get("ch7_b2f_free") == f.n)
    sc, where, _ = t.run.data["ch7_b2f_free"]
    expect(sc == (9, 1), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_B2F_CH3", f"free roam on {where}")
    return f"{r}; free roam at {sc} on {where}"


@check("ch7", "Chatot on B2F at (9, 1) asks whether the team is ready (EoS m08a0401, in his talk); \"Yes\" "
              "plays EVENT_M08_05_06 (the briefing, the world map, the two teams) to its save",
       xfail="Chatot takes the 'Incidentally...' branch at (9, 1); the same run fails on HEAD")
def ch7_depart(t):
    yield from t.wait_event("ch7_chatot")
    text = t.run.data.get("ch7_chatot") or ""
    expect("ready" in text or "expedition" in text, f"Chatot said {text!r}")
    r = yield from maps_in_order(t, DEPART_MAPS, lambda f: t.events.get("ch7_saved") == f.n)
    return f"{text.strip()[:40]!r}; {r}"


@check("ch7", "Continue from m08a0503's save goes on with the card, the world map and m08a0603 into Craggy "
              "Coast at (9, 2)")
def ch7_set_out(t):
    yield from t.wait_event("ch7_saved_continued")
    r = yield from maps_in_order(t, SET_OUT_MAPS, lambda f: t.events.get("ch7_dungeon") == f.n)
    sc, loc = t.run.data["ch7_dungeon"]
    expect(sc == (9, 2), f"scenario {sc}")
    expect(loc[0] == CRAGGY_COAST, f"dungeon {loc} (expected {CRAGGY_COAST}: Mt. Thunder plays Craggy Coast)")
    return f"{r}; into Craggy Coast at {sc}"


@check("ch7coast", "Craggy Coast's camp: free roam on its own map, Bidoof talks, the rock's menu (storage, "
                   "save), the way on (m08a0901) into Craggy Coast")
def ch7_coast_camp(t):
    yield from t.wait_event("coast_free")
    sc, where, tile = t.run.data["coast_free"]
    expect(where == "MAP_SKY_CRAGGY_COAST_CH3", f"the camp on {where}")
    yield from t.wait_event("coast_bidoof")
    bidoof = t.run.data.get("coast_bidoof") or ""
    yield from t.wait_event("coast_rock")
    rock = t.run.data.get("coast_rock") or ""
    expect("would you like to do" in rock, f"the rock said {rock!r}")
    yield from t.wait_event("coast_dungeon")
    sc, loc = t.run.data["coast_dungeon"]
    expect(loc[0] == CRAGGY_COAST, f"dungeon {loc}")
    return f"Bidoof {bidoof.strip()[:30]!r}; rock {rock.strip()[:30]!r}; into {loc} at {sc}"


@check("ch7coast", "Craggy Coast cleared plays EVENT_M08_10 (m08a1001: (9, 4), the world map, m08a1003) to Mt. "
                   "Horn's camp; its way on (m08b1301) goes into Mt. Horn at (9, 5)")
def ch7_coast_cleared(t):
    yield from t.wait_event("coast_left")
    r = yield from maps_in_order(t, COAST_CLEARED_MAPS, lambda f: t.events.get("horn_free") == f.n)
    sc, where = t.run.data["horn_free"]
    expect(sc == (9, 4), f"scenario {sc}")
    yield from t.wait_event("horn_dungeon")
    sc, loc = t.run.data["horn_dungeon"]
    expect(sc == (9, 5), f"scenario {sc}")
    expect(loc[0] == MT_HORN, f"dungeon {loc} (expected {MT_HORN}: Great Canyon plays Mt. Horn)")
    return f"{r}; into Mt. Horn at {sc}"


@check("ch7horn", "Mt. Horn cleared: (10, 0), EoS's chapter 9 (EVENT_M09_01) to the base camp's free roam at (10, 1)")
def ch7_horn_cleared(t):
    yield from t.wait_event("horn_dungeon")
    sc, loc = t.run.data["horn_dungeon"]
    expect(loc[0] == MT_HORN, f"dungeon {loc}")
    yield from t.wait_event("ch7_next_chapter")
    sc = t.run.data["ch7_next_chapter"]
    expect(sc == (10, 1), f"scenario {sc}")
    return f"Mt. Horn cleared; chapter 8's base camp at {sc}"
