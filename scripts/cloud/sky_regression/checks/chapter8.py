"""Chapter 8 (EoS's M09 scripts, "Groudon's Heart": documentation/Features/SkyChapter8.md):
`ch8` boots at (10, 0) (DEBUG_BOOT_EVENT=SKY_CH8_START): EVENT_M09_01 (the card,
the base camp), the camp's free roam, Chatot, the way on into Foggy Forest;
`ch8forest` walks Foggy Forest and plays EVENT_M09_06_07 to its save, Continue,
m09a0701 and chapter 9's arrival at (11, 0); `ch8path` takes Forest Path from the
camp and its first clear (m09a0301: (10, 3))."""

from harness import check, expect

from .chapter2 import maps_in_order

# Red's dungeon ids the EoS dungeons are on (src/sky_story.c)
FOGGY_FOREST, FOREST_PATH = 9, 10
CLEARED_MAPS = [("m09a0601", "MAP_SKY_FOGGY_FOREST_END"), ("c00a0701", "MAP_SKY_MT_BRISTLE_PEAK"),
                ("m09d0612 (in the dark)", "MAP_SKY_FOGBOUND_LAKE_VIEW"), ("c00a1701", "MAP_SKY_MT_BRISTLE_PEAK"),
                ("m09d0613", "MAP_SKY_FOGGY_FOREST_END"), ("c00a0701", "MAP_SKY_MT_BRISTLE_PEAK"),
                ("m09d0614 (in the dark)", "MAP_SKY_FOGBOUND_LAKE_VIEW"), ("c00a1701", "MAP_SKY_MT_BRISTLE_PEAK"),
                ("m09d0615", "MAP_SKY_FOGGY_FOREST_END"), ("m09d0212", "MAP_SKY_BASE_CAMP"),
                ("m09a0605", "MAP_SKY_FOGGY_FOREST_END"), ("m09a0608", "MAP_SKY_FOGBOUND_LAKE_VIEW")]


@check("ch8", "(10, 0) plays EVENT_M09_01 (the card, m09a0101) to the base camp's free roam at (10, 1)")
def ch8_arrival(t):
    r = yield from maps_in_order(t, [("m09a0101", "MAP_SKY_BASE_CAMP"), ("the camp", "MAP_SKY_BASE_CAMP_CH3")],
                                 lambda f: t.events.get("ch8_camp_free") == f.n)
    sc, where, _ = t.run.data["ch8_camp_free"]
    expect(sc == (10, 1), f"scenario {sc}")
    return f"{r}; the camp at {sc}"


@check("ch8", "The base camp at (10, 1): Chatot talks (um0901); the way on (m09a0201, \"Foggy Forest\") enters "
              "Foggy Forest at (10, 2)")
def ch8_way_on(t):
    yield from t.wait_event("ch8_at_chatot")
    at = t.run.data.get("ch8_at_chatot")
    yield from t.wait_event("ch8_chatot")
    text = t.run.data.get("ch8_chatot") or ""
    expect("Chatot" in text, f"the talk said {text!r} (hero and the actors: {at})")
    yield from t.wait_event("ch8_dungeon")
    sc, loc = t.run.data["ch8_dungeon"]
    expect(sc == (10, 2), f"scenario {sc}")
    expect(loc[0] == FOGGY_FOREST, f"dungeon {loc} (expected {FOGGY_FOREST}: Mt. Blaze plays Foggy Forest)")
    return f"{text.strip()[:40]!r}; into Foggy Forest at {sc}"


@check("ch8forest", "Foggy Forest cleared plays EVENT_M09_06_07's scenes in EoS's order (the dizzy spells between "
                    "c00a0701 / c00a1701, the rune stone, Fogbound Lake) to its save")
def ch8_forest_cleared(t):
    yield from t.wait_event("forest_left")
    r = yield from maps_in_order(t, CLEARED_MAPS, lambda f: t.events.get("ch8_saved") == f.n)
    return r


@check("ch8forest", "Continue from m09a0608's save plays m09a0701 (the apples' sound looping to its end), then "
                    "(11, 0): chapter 9's arrival at Steam Cave, the apples stopped")
def ch8_after_save(t):
    yield from t.wait_event("ch8_saved_continued")
    where = t.run.data.get("ch8_saved_continued")
    expect(where == "MAP_SKY_FOGGY_FOREST_END", f"Continue went to {where}")
    yield from t.wait_event("ch8_apples_last_line")
    expect(t.run.data["ch8_apples_last_line"], "Team Skull's apples (SE 576) no longer playing at m09a0701's last line")
    yield from t.wait_event("ch8_next_chapter")
    sc, at, apples = t.run.data["ch8_next_chapter"]
    expect(sc == (11, 1), f"scenario {sc}")
    expect(not apples, "the apples' sound still plays after m09a0701")
    return f"Continue: {where}; the apples loop to the scene's end; chapter 9: {at} at {sc}"


@check("ch8path", "The base camp at (10, 2): \"Forest Path\" (m09a0501), its floors, the first clear's "
                  "EVENT_M09_03 (m09a0301: (10, 3)) back to the camp")
def ch8_forest_path(t):
    yield from t.wait_event("path_dungeon")
    sc, loc = t.run.data["path_dungeon"]
    expect(loc[0] == FOREST_PATH, f"dungeon {loc} (expected {FOREST_PATH}: Mt. Blaze Peak plays Forest Path)")
    yield from t.wait_event("path_left")
    r = yield from maps_in_order(t, [("m09a0301", "MAP_SKY_BASE_CAMP"), ("the camp", "MAP_SKY_BASE_CAMP_CH3")],
                                 lambda f: t.events.get("path_camp") == f.n)
    sc, where = t.run.data["path_camp"]
    expect(sc == (10, 3), f"scenario {sc}")
    return f"Forest Path {loc}; {r}; the camp at {sc}"








@check("ch8path", "The base camp's Kangaskhan Rock saves (on the camp's big streamed map: the save's heap)")
def ch8_camp_save(t):
    yield from t.wait_event("camp_saved")
    text = t.run.data.get("camp_saved") or ""
    expect("adventure has been saved" in text, f"the rock said {text!r}")
    return text.strip()[:40]
