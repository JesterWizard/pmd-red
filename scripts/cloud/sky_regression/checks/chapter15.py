"""Chapter 15 (EoS's m18b1401 and M19 scripts, its chapter 15, "The Secret of the
Planet's Paralysis": documentation/Features/SkyChapter15.md): `ch15` plays the
start to Dusk Forest's way in, its rock's save, Dusk Forest and Celebi;
`ch15faint` fainting there; `ch15deep` fainting in Deep Dusk Forest, the forest,
the Passage of Time to the save and the demo's end."""

from harness import check, expect

from .chapter2 import maps_in_order

# Red's dungeon ids chapter 15's dungeons are on (src/sky_story.c)
DUSK_FOREST, DEEP_DUSK_FOREST = 32, 33


@check("ch15", "The start in EoS's order (m18b1401 .. m19a0201) to the free roam at Dusk Forest's way in at (20, 1)")
def ch15_start(t):
    r = yield from maps_in_order(t, [("m18b1401", "MAP_SKY_FUTURE_HIDEOUT"), ("m19a0101", "MAP_SKY_FUTURE_CLIFFS_CH15"),
                                     ("m19a0102", "MAP_SKY_FUTURE_THRONE_CH15"),
                                     ("m19a0201", "MAP_SKY_DUSK_FOREST_WAY_IN")],
                                 lambda f: t.events.get("ch15_way_in") == f.n)
    sc, where = t.run.data["ch15_way_in"]
    expect(sc == (20, 1), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch15", "Dusk Forest's way in: the Kangaskhan Rock's save and Continue; \"No\" gives control back; \"Yes\" "
               "plays EVENT_M19_04 (the base camp remembered) into Dusk Forest at (20, 2)")
def ch15_dusk_forest(t):
    yield from t.wait_event("ch15_rock_continued")
    expect(t.run.data["ch15_rock_saved"] == (20, 1), f"scenario {t.run.data['ch15_rock_saved']} at the rock")
    yield from t.wait_event("ch15_no")
    r = yield from maps_in_order(t, [("m09d0112", "MAP_SKY_BASE_CAMP"), ("m19a0403", "MAP_SKY_DUSK_FOREST_WAY_IN")],
                                 lambda f: t.events.get("ch15_dusk") == f.n)
    sc, loc = t.run.data["ch15_dusk"]
    expect(sc == (20, 2), f"scenario {sc}")
    expect(loc[0] == DUSK_FOREST, f"dungeon {loc} (expected {DUSK_FOREST}: Southern Cavern plays Dusk Forest)")
    return f"saved and continued at the rock; {r}; into Dusk Forest at {sc}"


@check("ch15", "Dusk Forest cleared plays EVENT_M19_06_07 (m19a0601: Celebi, m19b0701) to Deep Dusk Forest's way in at "
               "(20, 3)")
def ch15_celebi(t):
    yield from t.wait_event("ch15_dusk")
    r = yield from maps_in_order(t, [("m19a0601", "MAP_SKY_DUSK_FOREST_CLEARING"),
                                     ("m19b0701", "MAP_SKY_DEEP_DUSK_FOREST_WAY_IN")],
                                 lambda f: t.events.get("ch15_deep_way_in") == f.n)
    sc, where = t.run.data["ch15_deep_way_in"]
    expect(sc == (20, 3), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch15faint", "Fainted in Dusk Forest: EVENT_M19_05 (m19a0501) to its way in at (20, 2); \"Yes\" goes straight "
                    "into Dusk Forest")
def ch15_faint(t):
    yield from t.wait_event("ch15_fainted")
    sc, where = t.run.data["ch15_fainted"]
    expect(sc == (20, 2), f"scenario {sc}")
    yield from t.wait_event("ch15_dusk")
    sc, loc = t.run.data["ch15_dusk"]
    expect(loc[0] == DUSK_FOREST and sc == (20, 2), f"dungeon {loc} at {sc}")
    return f"the free roam on {where}, then Dusk Forest at {sc}"


@check("ch15deep", "Fainted in Deep Dusk Forest: EVENT_M19_09 (m19b0901) to its way in at (20, 4); \"No\" gives "
                   "control back; \"Yes\" (m19b0801) goes into Deep Dusk Forest")
def ch15_deep_faint(t):
    yield from t.wait_event("ch15_deep_fainted")
    sc, where = t.run.data["ch15_deep_fainted"]
    expect(sc == (20, 4), f"scenario {sc}")
    yield from t.wait_event("ch15_no")
    yield from t.wait_event("ch15_deep")
    sc, loc = t.run.data["ch15_deep"]
    expect(loc[0] == DEEP_DUSK_FOREST,
           f"dungeon {loc} (expected {DEEP_DUSK_FOREST}: Wyvern Hill plays Deep Dusk Forest)")
    return f"the free roam on {where}, then Deep Dusk Forest at {sc}"


@check("ch15deep", "Deep Dusk Forest cleared plays EVENT_M19_10 in EoS's order (the Passage of Time, the remembered "
                   "scenes, Primal Dialga) to m19b1014's save at (21, 0)")
def ch15_passage(t):
    yield from t.wait_event("ch15_deep")
    r = yield from maps_in_order(t, [("m19b1001", "MAP_SKY_PASSAGE_OF_TIME"), ("its top screen", "MAP_SKY_DIALGA_EYES"),
                                     ("m19b1001's rest", "MAP_SKY_PASSAGE_OF_TIME"),
                                     ("m11d0512", "MAP_SKY_TREASURE_TOWN_WEST_CH10"),
                                     ("m12d1112", "MAP_SKY_TREASURE_TOWN_WEST_CH10B"),
                                     ("m12d1212", "MAP_SKY_BEACH_DAY_CH10B"), ("m19b1007", "MAP_SKY_PASSAGE_OF_TIME"),
                                     ("its top screen", "MAP_SKY_DIALGA_BLAST"), ("m19b1008", "MAP_SKY_TIME_BREAKS"),
                                     ("m19b1009", "MAP_SKY_PASSAGE_OF_TIME"),
                                     ("m19b1014", "MAP_SKY_CAPTURE_VIEW_CH15")],
                                 lambda f: t.events.get("ch15_saved") == f.n)
    sc, where = t.run.data["ch15_saved"]
    expect(sc == (21, 0), f"scenario {sc} at the save")
    return f"{r}; saved on {where} at {sc}"


@check("ch15deep", "Continue after chapter 15's save is the demo's end: its note, then the free roam at the crossroads")
def ch15_after_demo(t):
    yield from t.wait_event("ch15_after_demo")
    note = (t.run.data.get("ch15_demo_note") or "").replace("\n", " ")
    expect("continue to play the game" in note and "until an update is released" in note, f"the note {note!r}")
    sc, where = t.run.data["ch15_after_demo"]
    expect(sc == (21, 0), f"scenario {sc} in the free roam")
    return f"the note, then the free roam on {where} at {sc}"
