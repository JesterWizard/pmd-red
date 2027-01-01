"""Chapter 10b (EoS's M12 scripts, the second half of its chapter 10:
documentation/Features/SkyChapter10b.md): `ch10b` boots at (13, 0)
(DEBUG_BOOT_EVENT=SKY_CH10B_START): EVENT_M12_01 (the address, the gate), the
crossroads' Amp Plains, EVENT_M12_02 into the dungeon; `ch10b_rest` Far Amp
Plains' rest stop at (13, 2): the way on, EVENT_M12_06 (Treasure Town) into Far
Amp Plains; `ch10b_clearing` Far Amp Plains cleared at (13, 3): EVENT_M12_08, the
Manectric fight, m12a1001's save, Continue: Treasure Town, the beach, (14, 0)
and chapter 11's start."""

from harness import check, expect

from .chapter2 import maps_in_order

# Red's dungeon ids the EoS dungeons are on (src/sky_story.c)
AMP_PLAINS, FAR_AMP_PLAINS, AMP_CLEARING = 13, 14, 17


@check("ch10b", "Out of the crew room at (13, 0): EVENT_M12_01 (the address m12a0101, the gate m12a0102) to the "
               "gate's free roam at (13, 1)")
def ch10b_address(t):
    r = yield from maps_in_order(t, [("m12a0101", "MAP_SKY_GUILD_B2F_CH10B"),
                                     ("m12a0102", "MAP_SKY_GUILD_ENTRANCE_DAY_CH10B")],
                                 lambda f: t.events.get("ch10b_gate") == f.n)
    sc, where = t.run.data["ch10b_gate"]
    expect(sc == (13, 1), f"scenario {sc}")
    expect(t.run.data["ch10b_crew"][0] == (13, 0), f"the morning at {t.run.data['ch10b_crew'][0]}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch10b", "The crossroads' \"Amp Plains\" at (13, 1) plays EVENT_M12_02 (m12a0201) into Amp Plains at (13, 2)")
def ch10b_amp_plains(t):
    r = yield from maps_in_order(t, [("m12a0201", "MAP_SKY_AMP_PLAINS")],
                                 lambda f: t.events.get("ch10b_dungeon") == f.n)
    sc, loc = t.run.data["ch10b_dungeon"]
    expect(sc == (13, 2), f"scenario {sc}")
    expect(loc[0] == AMP_PLAINS, f"dungeon {loc} (expected {AMP_PLAINS}: Mt. Freeze plays Amp Plains)")
    return f"{r}; into Amp Plains at {sc}"


@check("ch10b_rest", "Far Amp Plains' rest stop (a one-layer EoS map) draws; its way on (m12a0501) plays EVENT_M12_06 "
                   "(m12a0601 at the rest stop and in Treasure Town) into Far Amp Plains at (13, 3)")
def ch10b_rest_stop(t):
    yield from t.wait_event("ch10b_rest_free")
    sc, where, colours = t.run.data["ch10b_rest_free"]
    expect(where == "MAP_SKY_FAR_AMP_PLAINS_CH3", f"free roam on {where}")
    expect(colours >= 8, f"the map drew {colours} colours (a broken map draws a few)")
    r = yield from maps_in_order(t, [("m12a0601", "MAP_SKY_FAR_AMP_PLAINS"),
                                     ("m12a0601", "MAP_SKY_TREASURE_TOWN_WEST_CH10B")],
                                 lambda f: t.events.get("ch10b_rest_dungeon") == f.n)
    sc2, loc = t.run.data["ch10b_rest_dungeon"]
    expect(sc2 == (13, 3), f"scenario {sc2}")
    expect(loc[0] == FAR_AMP_PLAINS, f"dungeon {loc} (expected {FAR_AMP_PLAINS}: Mt. Freeze Peak plays Far Amp Plains)")
    return f"{where} at {sc} ({colours} colours); {r}; into Far Amp Plains at {sc2}"


@check("ch10b_clearing", "Far Amp Plains cleared at (13, 3) plays EVENT_M12_08 (m12a0801: Manectric) into Amp "
                       "Clearing at (13, 4)")
def ch10b_clearing(t):
    r = yield from maps_in_order(t, [("m12a0801", "MAP_SKY_AMP_CLEARING")],
                                 lambda f: t.events.get("ch10b_clearing") == f.n)
    sc, loc = t.run.data["ch10b_clearing"]
    expect(sc == (13, 4), f"scenario {sc}")
    expect(loc[0] == AMP_CLEARING, f"dungeon {loc} (expected {AMP_CLEARING}: Sky Tower plays Amp Clearing)")
    return f"{r}; Amp Clearing {loc} at {sc}"


@check("ch10b_clearing", "The Manectric fight is won (Manectric and eight Electrike); EVENT_M12_10_12: m12a1001 to "
                       "its save")
def ch10b_manectric(t):
    yield from t.wait_event("ch10b_clearing_left")
    expect("ch10b_clearing_fight" in t.events, "no fight on the clearing's floor")
    yield from t.wait_event("ch10b_saved")
    sc, where = t.run.data["ch10b_saved"]
    expect(where == "MAP_SKY_AMP_CLEARING", f"saved on {where}")
    return f"saved on {where} at {sc}"


@check("ch10b_clearing", "Continue from m12a1001's save plays Treasure Town (m12a1101) and the beach (m12a1201), "
                       "then chapter 11: the card and the news (m13a0101), Treasure Town (m13a0104)")
def ch10b_after_save(t):
    yield from t.wait_event("ch10b_continued")
    r = yield from maps_in_order(t, [("m12a1101", "MAP_SKY_TREASURE_TOWN_WEST_CH10B"),
                                     ("m12a1201", "MAP_SKY_BEACH_DAY_CH10B"),
                                     ("m13a0101", "MAP_SKY_GUILD_B1F_CH11"),
                                     ("m13a0104", "MAP_SKY_TREASURE_TOWN_SQUARE_CH11")],
                                 lambda f: t.events.get("ch10b_next_chapter") == f.n)
    sc, where = t.run.data["ch10b_next_chapter"]
    expect(sc == (14, 1), f"scenario {sc}")
    return f"{r}; chapter 11's free roam on {where} at {sc}"


@check("ch10b", "recruiting is on in Amp Plains (Red's fugitive-arc lock is off)")
def ch10b_recruiting(t):
    f = yield from t.wait_event("ch10b_dungeon")
    gd = f.u32(t.syms["gDungeon"])
    locked = f.u8(gd + 0x644 + 0x19)     # unk644.unk19: "There are no potential recruits."
    expect(locked == 0, "the dungeon says there are no potential recruits (QUEST_UNK5 is on)")
    return "recruiting allowed"
