"""Chapter 14 (EoS's M17 scripts, its chapter 14, "Into the Future":
documentation/Features/SkyChapter14.md): `ch14` plays EVENT_M17_01 to the
jail's free roam, its doors, the stockade and its save, then Continue;
`ch14way` the way out to Chasm Cave's way in at (18, 3), the Kangaskhan Rock's
save and the demo's end."""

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
                  "\"All set!\" is the demo's end: its note, then the free roam at the crossroads")
def ch14_after_demo(t):
    yield from t.wait_event("ch14_rock_continued")
    yield from t.wait_event("ch14_not_yet")
    yield from t.wait_event("ch14_after_demo")
    expect(t.run.data["ch14_rock_saved"] == (18, 3), f"scenario {t.run.data['ch14_rock_saved']} at the rock")
    note = (t.run.data.get("ch14_demo_note") or "").replace("\n", " ")
    expect("continue to play the game" in note and "until an update is released" in note, f"the note {note!r}")
    sc, where = t.run.data["ch14_after_demo"]
    expect(sc == (18, 3), f"scenario {sc} in the free roam")
    return f"saved and continued at the rock; the note, then the free roam on {where} at {sc}"
