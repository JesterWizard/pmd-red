"""Chapter 17 (EoS's M21 scripts, its chapter 17, "The Guild's Crew":
documentation/Features/SkyChapter17.md): `ch17` plays the start to the free
roam, `ch17night` the second morning, `ch17spring` Torkoal's news to the demo's
end."""

from harness import check, expect

from .chapter2 import maps_in_order


@check("ch17", "The card (22, 1), the news, dinner, the night and the morning in EoS's order to the free roam on "
               "B2F at (22, 2)")
def ch17_start(t):
    r = yield from maps_in_order(t, [("m21a0101", "MAP_SKY_GUILD_ENTRANCE_CH17"), ("m21a0201", "MAP_SKY_GUILD_B2F_CH17"),
                                     ("m16d0714", "MAP_SKY_TREASURE_TOWN_SQUARE_CH17"),
                                     ("m05a0606", "MAP_SKY_HOT_SPRING_CH17"),
                                     ("m21a0302", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH17"),
                                     ("m21a0410", "MAP_SKY_GUILD_B2F_CH17")],
                                 lambda f: t.events.get("ch17_free") == f.n)
    sc, where = t.run.data["ch17_free"]
    expect(sc == (22, 2), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch17night", "The day's end at (22, 2) goes on to m21a0520 and the free roam at (22, 3)")
def ch17_night(t):
    r = yield from maps_in_order(t, [("m21a0520", "MAP_SKY_GUILD_B2F_CH17")],
                                 lambda f: t.events.get("ch17_morning") == f.n)
    sc, where = t.run.data["ch17_morning"]
    expect(sc == (22, 3), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch17spring", "Torkoal at the Hot Spring runs EVENT_M21_06 (23, 0) and the next morning to the free roam "
                     "on B2F at (23, 1)")
def ch17_spring(t):
    yield from t.wait_event("ch17_spring")
    r = yield from maps_in_order(t, [("m21a0601", "MAP_SKY_HOT_SPRING_CH17"), ("m21a0701", "MAP_SKY_GUILD_B2F_CH17"),
                                     ("m21a0802", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH17"),
                                     ("m22a0101", "MAP_SKY_GUILD_B2F_CH18")],
                                 lambda f: t.events.get("ch17_next") == f.n)
    sc, where = t.run.data["ch17_next"]
    expect(sc == (23, 1), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch17b", "The morning (23, 1); leaving the guild plays m22a0302 (23, 2); the town's west end leads to "
                "Sharpedo Bluff and Grovyle's letter (23, 3)")
def ch17_second_half(t):
    r = yield from maps_in_order(t, [("m22a0101", "MAP_SKY_GUILD_B2F_CH18"), ("m01d0722", "MAP_SKY_BEACH_DUSK_CH18"),
                                     ("m22a0204", "MAP_SKY_GUILD_B2F_CH18"),
                                     ("m22a0302", "MAP_SKY_CROSSROADS_CAFE_CH18"),
                                     ("m22a0601", "MAP_SKY_SHARPEDO_BLUFF_CH18"),
                                     ("m22a0602", "MAP_SKY_BLUFF_INSIDE_CH18")],
                                 lambda f: t.events.get("ch17b_bluff") == f.n)
    for name, want in (("ch17b_free", (23, 1)), ("ch17b_left", (23, 2)), ("ch17b_bluff", (23, 3))):
        sc, where = t.run.data[name]
        expect(sc == want, f"{name}: scenario {sc}")
    return f"{r}; then the free roam on the bluff"


@check("ch17beach", "The path to the beach at (23, 3) starts chapter 18: the beach, the night, the crossing, to "
                    "the demo's end (23, 4); Continue shows the note, then the free roam")
def ch17_beach(t):
    yield from maps_in_order(t, [("m22a0901", "MAP_SKY_BEACH_DUSK_CH18B"), ("c00a0601", "MAP_SKY_GUILD_MESS_HALL"),
                                 ("m22a1002", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH18B"),
                                 ("m22a1003", "MAP_SKY_MOONLIT_SEA"), ("m22a1004", "MAP_SKY_SHORE_NIGHT")],
                             lambda f: t.events.get("ch17_saved") == f.n)
    sc, where = t.run.data["ch17_saved"]
    expect(sc == (23, 4), f"scenario {sc} at the save")
    yield from t.wait_event("ch17_after_demo")
    note = (t.run.data.get("ch17_demo_note") or "").replace("\n", " ")
    expect("continue to play the game" in note and "until an update is released" in note, f"the note {note!r}")
    sc2, where2 = t.run.data["ch17_after_demo"]
    expect(sc2 == (23, 4), f"scenario {sc2} in the free roam")
    return f"saved at {sc}; the demo's note, then the free roam on {where2}"
