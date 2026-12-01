"""Chapter 12 (EoS's M12 scripts, the second half of its chapter 10:
documentation/Features/SkyChapter12.md): `ch12` boots at (13, 0)
(DEBUG_BOOT_EVENT=SKY_CH12_START): EVENT_M12_01 (the address, the gate), the
crossroads' Amp Plains, EVENT_M12_02 into the dungeon; `ch12rest` Far Amp
Plains' rest stop at (13, 2): the way on, EVENT_M12_06 (Treasure Town) into Far
Amp Plains; `ch12clearing` Far Amp Plains cleared at (13, 3): EVENT_M12_08, the
Manectric fight, m12a1001's save, Continue: Treasure Town, the beach, (14, 0)
and chapter 13's start."""

from harness import check, expect

from .chapter2 import maps_in_order

# Red's dungeon ids the EoS dungeons are on (src/sky_story.c)
AMP_PLAINS, FAR_AMP_PLAINS, AMP_CLEARING = 13, 14, 17


@check("ch12", "Out of the crew room at (13, 0): EVENT_M12_01 (the address m12a0101, the gate m12a0102) to the "
               "gate's free roam at (13, 1)")
def ch12_address(t):
    r = yield from maps_in_order(t, [("m12a0101", "MAP_SKY_GUILD_B2F_CH12"),
                                     ("m12a0102", "MAP_SKY_GUILD_ENTRANCE_DAY_CH12")],
                                 lambda f: t.events.get("ch12_gate") == f.n)
    sc, where = t.run.data["ch12_gate"]
    expect(sc == (13, 1), f"scenario {sc}")
    expect(t.run.data["ch12_crew"][0] == (13, 0), f"the morning at {t.run.data['ch12_crew'][0]}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch12", "The crossroads' \"Amp Plains\" at (13, 1) plays EVENT_M12_02 (m12a0201) into Amp Plains at (13, 2)")
def ch12_amp_plains(t):
    r = yield from maps_in_order(t, [("m12a0201", "MAP_SKY_AMP_PLAINS")],
                                 lambda f: t.events.get("ch12_dungeon") == f.n)
    sc, loc = t.run.data["ch12_dungeon"]
    expect(sc == (13, 2), f"scenario {sc}")
    expect(loc[0] == AMP_PLAINS, f"dungeon {loc} (expected {AMP_PLAINS}: Mt. Freeze plays Amp Plains)")
    return f"{r}; into Amp Plains at {sc}"


@check("ch12rest", "Far Amp Plains' rest stop (a one-layer EoS map) draws; its way on (m12a0501) plays EVENT_M12_06 "
                   "(m12a0601 at the rest stop and in Treasure Town) into Far Amp Plains at (13, 3)")
def ch12_rest_stop(t):
    yield from t.wait_event("ch12_rest_free")
    sc, where, colours = t.run.data["ch12_rest_free"]
    expect(where == "MAP_SKY_FAR_AMP_PLAINS_CH3", f"free roam on {where}")
    expect(colours >= 8, f"the map drew {colours} colours (a broken map draws a few)")
    r = yield from maps_in_order(t, [("m12a0601", "MAP_SKY_FAR_AMP_PLAINS"),
                                     ("m12a0601", "MAP_SKY_TREASURE_TOWN_WEST_CH12")],
                                 lambda f: t.events.get("ch12_rest_dungeon") == f.n)
    sc2, loc = t.run.data["ch12_rest_dungeon"]
    expect(sc2 == (13, 3), f"scenario {sc2}")
    expect(loc[0] == FAR_AMP_PLAINS, f"dungeon {loc} (expected {FAR_AMP_PLAINS}: Mt. Freeze Peak plays Far Amp Plains)")
    return f"{where} at {sc} ({colours} colours); {r}; into Far Amp Plains at {sc2}"


@check("ch12clearing", "Far Amp Plains cleared at (13, 3) plays EVENT_M12_08 (m12a0801: Manectric) into Amp "
                       "Clearing at (13, 4)")
def ch12_clearing(t):
    r = yield from maps_in_order(t, [("m12a0801", "MAP_SKY_AMP_CLEARING")],
                                 lambda f: t.events.get("ch12_clearing") == f.n)
    sc, loc = t.run.data["ch12_clearing"]
    expect(sc == (13, 4), f"scenario {sc}")
    expect(loc[0] == AMP_CLEARING, f"dungeon {loc} (expected {AMP_CLEARING}: Sky Tower plays Amp Clearing)")
    return f"{r}; Amp Clearing {loc} at {sc}"


@check("ch12clearing", "The Manectric fight is won (Manectric and eight Electrike); EVENT_M12_10_12: m12a1001 to "
                       "its save")
def ch12_manectric(t):
    yield from t.wait_event("ch12_clearing_left")
    expect("ch12clearing_fight" in t.events, "no fight on the clearing's floor")
    yield from t.wait_event("ch12_saved")
    sc, where = t.run.data["ch12_saved"]
    expect(where == "MAP_SKY_AMP_CLEARING", f"saved on {where}")
    return f"saved on {where} at {sc}"


@check("ch12clearing", "Continue from m12a1001's save plays Treasure Town (m12a1101) and the beach (m12a1201), "
                       "then chapter 13: the card and the news (m13a0101), Treasure Town (m13a0104)")
def ch12_after_save(t):
    yield from t.wait_event("ch12_continued")
    r = yield from maps_in_order(t, [("m12a1101", "MAP_SKY_TREASURE_TOWN_WEST_CH12"),
                                     ("m12a1201", "MAP_SKY_BEACH_DAY_CH12"),
                                     ("m13a0101", "MAP_SKY_GUILD_B1F_CH13"),
                                     ("m13a0104", "MAP_SKY_TREASURE_TOWN_SQUARE_CH13")],
                                 lambda f: t.events.get("ch12_next_chapter") == f.n)
    sc, where = t.run.data["ch12_next_chapter"]
    expect(sc == (14, 1), f"scenario {sc}")
    return f"{r}; chapter 13's free roam on {where} at {sc}"
