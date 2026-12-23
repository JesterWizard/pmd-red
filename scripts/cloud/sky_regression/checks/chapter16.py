"""Chapter 16 (EoS's M20 scripts, its chapter 16, "A New Dawn":
documentation/Features/SkyChapter16.md): `ch16` plays the start to the demo's
end through both saves on the way, Brine Cave's way in and Brine Cave;
`ch16faint` fainting there."""

from harness import check, expect

from .chapter2 import maps_in_order

# Red's dungeon id Brine Cave is on (src/sky_story.c): Meteor Cave
BRINE_CAVE = 21


@check("ch16", "The card and its save at (21, 1); Continue plays on to m20a0207's save; Continue plays on in EoS's "
               "order (the bluff, the remembered scenes, the world map) to Brine Cave's way in")
def ch16_start(t):
    yield from t.wait_event("ch16_card_continued")
    expect(t.run.data["ch16_card_saved"][0] == (21, 1), f"card save {t.run.data['ch16_card_saved']}")
    r = yield from maps_in_order(t, [("m20a0201", "MAP_SKY_BLUFF_VIEW_CH16"),
                                     ("m20a0202", "MAP_SKY_SHARPEDO_BLUFF_CH16"),
                                     ("m20a0203", "MAP_SKY_BLUFF_INSIDE"), ("m20a0205", "MAP_SKY_BLUFF_INSIDE_NIGHT"),
                                     ("m18d0112", "MAP_SKY_DARK_HILL_WAY_IN_CH16"),
                                     ("m20a0207", "MAP_SKY_BLUFF_INSIDE_NIGHT")],
                                 lambda f: t.events.get("ch16_bluff_continued") == f.n)
    r2 = yield from maps_in_order(t, [("m20a0302", "MAP_SKY_SHARPEDO_BLUFF_DUSK"), ("m19d1072", "MAP_SKY_PASSAGE_CH16"),
                                      ("m20a0305", "MAP_SKY_SHARPEDO_BLUFF_NIGHT"),
                                      ("m05d0332", "MAP_SKY_WATERFALL_CH16"), ("m10d0952", "MAP_SKY_STEAM_CAVE_CH16"),
                                      ("m20a0310", "MAP_SKY_BLUFF_INSIDE"), ("m20a0311", "MAP_SKY_WORLD_MAP"),
                                      ("m20a0401", "MAP_SKY_BRINE_CAVE_WAY_IN")],
                                  lambda f: t.events.get("ch16_way_in") == f.n)
    sc, where = t.run.data["ch16_way_in"]
    expect(sc == (21, 1), f"scenario {sc}")
    return f"{r}; {r2}; the free roam on {where} at {sc}"


@check("ch16", "Brine Cave's way in: the Kangaskhan Rock's save and Continue; \"No\" gives control back; \"Yes\" "
               "goes into Brine Cave at (21, 2)")
def ch16_brine_cave(t):
    yield from t.wait_event("ch16_rock_continued")
    expect(t.run.data["ch16_rock_saved"] == (21, 1), f"scenario {t.run.data['ch16_rock_saved']} at the rock")
    yield from t.wait_event("ch15_no")
    yield from t.wait_event("ch16_dungeon")
    sc, loc = t.run.data["ch16_dungeon"]
    expect(sc == (21, 2), f"scenario {sc}")
    expect(loc[0] == BRINE_CAVE, f"dungeon {loc} (expected {BRINE_CAVE}: Meteor Cave plays Brine Cave)")
    return f"saved and continued at the rock; into Brine Cave at {sc}"


@check("ch16", "Brine Cave cleared plays EVENT_M20_07_09 in EoS's order to m20a0901's save at (22, 0); Continue is "
               "the demo's end")
def ch16_end(t):
    yield from t.wait_event("ch16_dungeon")
    r = yield from maps_in_order(t, [("m20a0701", "MAP_SKY_BRINE_CAVE_DEPTHS"),
                                     ("m20a0702", "MAP_SKY_WATERFALL_VISION_CH16"),
                                     ("m20a0703", "MAP_SKY_WATERFALL_VISION_2_CH16"),
                                     ("m16d0712", "MAP_SKY_TREASURE_TOWN_SQUARE_CH16"),
                                     ("m20a0707", "MAP_SKY_BRINE_VIEW"), ("m20a0801", "MAP_SKY_BLUFF_INSIDE"),
                                     ("m20a0901", "MAP_SKY_BEACH_CH16")],
                                 lambda f: t.events.get("ch16_saved") == f.n)
    sc, where = t.run.data["ch16_saved"]
    expect(sc == (22, 0), f"scenario {sc} at the save")
    yield from t.wait_event("ch16_after_demo")
    note = (t.run.data.get("ch16_demo_note") or "").replace("\n", " ")
    expect("continue to play the game" in note and "until an update is released" in note, f"the note {note!r}")
    sc2, where2 = t.run.data["ch16_after_demo"]
    expect(sc2 == (22, 0), f"scenario {sc2} in the free roam")
    return f"{r}; saved on {where} at {sc}; the demo's note, then the free roam on {where2}"


@check("ch16faint", "Fainted in Brine Cave: m20a0601 to the way in; \"Yes\" goes straight back in")
def ch16_faint(t):
    yield from t.wait_event("ch16_fainted")
    sc, where = t.run.data["ch16_fainted"]
    expect(sc == (21, 2), f"scenario {sc}")
    yield from t.wait_event("ch16_dungeon")
    sc, loc = t.run.data["ch16_dungeon"]
    expect(loc[0] == BRINE_CAVE, f"dungeon {loc} at {sc}")
    return f"the free roam on {where}, then Brine Cave at {sc}"
