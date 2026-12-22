"""Chapter 13 (EoS's M16 scripts, its chapter 13, "Dusknoir's Secret":
documentation/Features/SkyChapter13.md): `ch13` plays EVENT_M16_01 to the free
roam at (17, 1); `ch13cave` takes the crossroads' Crystal Cave (EVENT_M16_02);
`ch13night` is (17, 1)'s day end (EVENT_M16_03, _04); `ch13capture` is (17, 3)'s
(EVENT_M16_05 .. _07) to the demo's end at (18, 0)."""

from harness import check, expect

from .chapter2 import maps_in_order


@check("ch13", "EVENT_M16_01 in EoS's order (m16a0101 .. m16a0105) to the free roam on B2F at (17, 1)")
def ch13_start(t):
    r = yield from maps_in_order(t, [("m16a0101", "MAP_SKY_CROSSROADS_CH13"),
                                     ("m16a0102", "MAP_SKY_TREASURE_TOWN_SQUARE_CH13"),
                                     ("m16a0103", "MAP_SKY_FUTURE_VIEW"),
                                     ("m16a0104", "MAP_SKY_TREASURE_TOWN_SQUARE_CH13"),
                                     ("m16a0105", "MAP_SKY_GUILD_B2F_CH13")],
                                 lambda f: t.events.get("ch13_b2f") == f.n)
    sc, where = t.run.data["ch13_b2f"]
    expect(sc == (17, 1), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch13cave", "The crossroads' \"Crystal Cave\" at (17, 1) plays EVENT_M16_02 (m16a0201) and comes back")
def ch13_cave(t):
    r = yield from maps_in_order(t, [("m16a0201", "MAP_SKY_CRYSTAL_CAVE_CH13")],
                                 lambda f: t.events.get("ch13_cave_back") == f.n)
    sc, where = t.run.data["ch13_cave_back"]
    expect(sc == (17, 1), f"scenario {sc}")
    return f"{r}, then the free roam on {where} at {sc}"


@check("ch13night", "(17, 1)'s day end: dinner, m16a0302, the morning, m16a0401, the free roam on B2F at (17, 3)")
def ch13_night(t):
    r = yield from maps_in_order(t, [("c00a0601", "MAP_SKY_GUILD_MESS_HALL"),
                                     ("m16a0302", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13"),
                                     ("m16a0401", "MAP_SKY_GUILD_B2F_CH13")],
                                 lambda f: t.events.get("ch13_b2f") == f.n)
    sc, where = t.run.data["ch13_b2f"]
    expect(sc == (17, 3), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch13capture", "(17, 3)'s day end: m16a0502, the morning, m16a0601, Grovyle's capture (m16a0701, m16a0702) "
                      "to the demo's end at (18, 0)")
def ch13_capture(t):
    r = yield from maps_in_order(t, [("m16a0502", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13"),
                                     ("m16a0601", "MAP_SKY_GUILD_B2F_CH13"),
                                     ("m16a0701", "MAP_SKY_TREASURE_TOWN_SQUARE_CH13"),
                                     ("m16a0702", "MAP_SKY_CAPTURE_VIEW")],
                                 lambda f: t.events.get("ch13_demo_end") == f.n)
    sc = t.run.data["ch13_demo_end"]
    expect(sc == (18, 0), f"scenario {sc}")
    return f"{r}; the demo's end at {sc}"


@check("ch13capture", "After the demo's end: its note, then the free roam at the crossroads at (18, 0)")
def ch13_after_demo(t):
    yield from t.wait_event("ch13_after_demo")
    note = (t.run.data.get("ch13_demo_note") or "").replace("\n", " ")
    expect("continue to play the game" in note and "until an update is released" in note, f"the note {note!r}")
    sc, where = t.run.data["ch13_after_demo"]
    expect(sc == (18, 0), f"scenario {sc} in the free roam")
    return f"the note, then the free roam on {where} at {sc}"
