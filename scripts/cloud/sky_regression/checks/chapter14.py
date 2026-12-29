"""Chapter 14 (EoS's M17 scripts, its chapter 14, "Into the Future":
documentation/Features/SkyChapter14.md): `ch14` plays EVENT_M17_01 to the
jail's free roam, its doors, the stockade and its save, then Continue;
`ch14way` the way out to Chasm Cave's way in at (18, 3), the Kangaskhan Rock's
save and the way into Chasm Cave; `ch14cave` the rest
of the chapter's dungeons and Spiritomb, into chapter 15."""

from harness import check, expect

from .chapter2 import maps_in_order


@check("ch14", "EVENT_M17_01 in EoS's order (m17a0101 .. m17a0104) to the free roam in the jail at (18, 1)")
def ch14_start(t):
    r = yield from maps_in_order(t, [("m17a0101", "MAP_SKY_FUTURE_VIEW_CH14"), ("m17a0102", "MAP_SKY_FUTURE_CLIFFS"),
                                     ("m17a0103", "MAP_SKY_FUTURE_THRONE"), ("m17a0104", "MAP_SKY_FUTURE_JAIL")],
                                 lambda f: t.events.get("ch14_jail") == f.n)
    sc, where = t.run.data["ch14_jail"]
    expect(sc == (18, 1), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch14", "The jail's doors (m17a0201), the Sableye (m17a0301) and the stockade (m17a0302) to its save at "
               "(18, 2); Continue goes on with the way out (m17a0401)")
def ch14_stockade(t):
    yield from t.wait_event("ch14_jail")
    r = yield from maps_in_order(t, [("m17a0302", "MAP_SKY_STOCKADE")], lambda f: t.events.get("ch14_saved") == f.n)
    sc, where = t.run.data["ch14_saved"]
    expect(sc == (18, 2), f"scenario {sc} at the save")
    yield from t.wait_event("ch14_continued")
    return f"{r}; saved on {where} at {sc}; Continue plays MAP_SKY_STOCKADE_EXIT"


@check("ch14way", "EVENT_M17_03_05 after its save in EoS's order (m17a0401 .. m17a0504) to the free roam at Chasm "
                  "Cave's way in at (18, 3)")
def ch14_way_out(t):
    r = yield from maps_in_order(t, [("m17a0401", "MAP_SKY_STOCKADE_EXIT"), ("m17a0402", "MAP_SKY_FUTURE_VIEW_CH14"),
                                     ("m17a0403", "MAP_SKY_STOCKADE_EXIT"), ("m17a0501", "MAP_SKY_CHASM_CAVE_WAY_IN"),
                                     ("m16d0122", "MAP_SKY_TREASURE_TOWN_SQUARE_CH14"),
                                     ("m16a0103", "MAP_SKY_FUTURE_VIEW"), ("m17a0504", "MAP_SKY_CHASM_CAVE_WAY_IN")],
                                 lambda f: t.events.get("ch14_way_in") == f.n)
    sc, where = t.run.data["ch14_way_in"]
    expect(sc == (18, 3), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch14way", "Chasm Cave's way in: the Kangaskhan Rock's save and Continue; \"Not yet...\" gives control back; "
                  "\"All set!\" enters Chasm Cave")
def ch14_into_cave(t):
    yield from t.wait_event("ch14_rock_continued")
    yield from t.wait_event("ch14_not_yet")
    yield from t.wait_event("ch14_cave")
    expect(t.run.data["ch14_rock_saved"] == (18, 3), f"scenario {t.run.data['ch14_rock_saved']} at the rock")
    sc, loc = t.run.data["ch14_cave"]
    expect(loc[0] == CHASM_CAVE, f"dungeon {loc}")
    return f"saved and continued at the rock; into Chasm Cave at {sc}"


# Red's dungeon ids chapter 14's dungeons are on (src/sky_story.c)
CHASM_CAVE, DARK_HILL, SEALED_RUIN, RUIN_PIT, SPIRITOMB_ROOM = 34, 35, 36, 37, 38


def _ch14_place(t, name, dungeon):
    yield from t.wait_event(name)
    sc, loc = t.run.data[name]
    expect(loc[0] == dungeon, f"dungeon {loc} (expected {dungeon})")
    return sc


@check("ch14cave", "Fainted in Chasm Cave: m17a0701 to its way in (18, 4); the way on into Chasm Cave")
def ch14_chasm(t):
    yield from t.wait_event("ch14c_fainted")
    sc, where = t.run.data["ch14c_fainted"]
    expect(sc == (18, 4), f"scenario {sc}")
    yield from _ch14_place(t, "ch14c_chasm", CHASM_CAVE)
    return f"the free roam on {where}, then Chasm Cave"


@check("ch14cave", "Chasm Cave cleared: m18a0101 to the way up to Dark Hill (19, 1); Dark Hill cleared: m18a0401, "
                   "m18b0501 to the Sealed Ruin's way in (19, 2); cleared: its hall")
def ch14_dark_hill(t):
    yield from t.wait_event("ch14c_dark_way")
    sc, _ = t.run.data["ch14c_dark_way"]
    expect(sc == (19, 1), f"scenario {sc}")
    yield from _ch14_place(t, "ch14c_dark", DARK_HILL)
    yield from t.wait_event("ch14c_ruin_way")
    sc, _ = t.run.data["ch14c_ruin_way"]
    expect(sc == (19, 2), f"scenario {sc}")
    yield from _ch14_place(t, "ch14c_ruin", SEALED_RUIN)
    yield from t.wait_event("ch14c_hall")
    return f"the hall at {t.run.data['ch14c_hall'][0]}"


@check("ch14cave", "The hall's way on: m18b0901, m18b0902 into the pit (19, 3); cleared: m18b1101 to Spiritomb (19, 4)")
def ch14_pit(t):
    sc = yield from _ch14_place(t, "ch14c_pit", RUIN_PIT)
    expect(sc == (19, 3), f"scenario {sc}")
    sc = yield from _ch14_place(t, "ch14c_spiritomb", SPIRITOMB_ROOM)
    expect(sc == (19, 4), f"scenario {sc}")
    return "the pit, then Spiritomb's floor"


@check("ch14cave", "Spiritomb beaten: m18b1301 to its save; Continue: chapter 15 starts")
def ch14_spiritomb(t):
    yield from t.wait_event("ch14c_saved")
    yield from t.wait_event("ch14c_chapter15")
    sc, where = t.run.data["ch14c_chapter15"]
    return f"saved; chapter 15 on {where} at {sc}"


@check("ch14way", "Storage of EoS's later items (ids 497-632) survives a save and Continue")
def ch14_storage(t):
    yield from t.wait_event("ch14_storage")
    got = [tuple(x) for x in t.run.data["ch14_storage"]]
    expect(got == [(497, 9), (504, 3), (505, 4), (632, 15)], f"after Continue: {got}")
    return "kept"
