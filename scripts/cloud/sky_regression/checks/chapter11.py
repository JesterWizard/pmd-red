"""Chapter 11 (EoS's M11 scripts, "Dusknoir": documentation/Features/SkyChapter11.md):
`ch11` boots at (12, 0): EVENT_M11_01 (the card), the address and m11a0201;
`ch11night` (12, 1)'s end: EVENT_M11_03 to the morning and EVENT_M11_04;
`ch11town` the square's west exit at (12, 3): EVENT_M11_05 (Dusknoir in town);
`ch11dusk` (12, 4)'s end: EVENT_M11_06_07 to (13, 0), chapter 12's morning."""

from harness import check, expect

from .chapter2 import maps_in_order


@check("ch11", "(12, 0) plays EVENT_M11_01 (the card, m11a0101) to the crew room; leaving it, the address "
               "and m11a0201 (EVENT_M11_02) to B2F at (12, 1)")
def ch11_start(t):
    r = yield from maps_in_order(t, [("m11a0101", "MAP_SKY_GUILD_CREW_ROOM_CH11"), ("the crew room", "MAP_SKY_GUILD_CREW_ROOM_CH3"),
                                     ("c00a0101", "MAP_SKY_GUILD_B2F_CH3"), ("m11a0201", "MAP_SKY_GUILD_B2F_CH11")],
                                 lambda f: t.events.get("ch11_b2f") == f.n)
    sc, where = t.run.data["ch11_b2f"]
    expect(sc == (12, 1), f"scenario {sc}")
    return f"{r}; B2F at {sc}"


@check("ch11night", "(12, 1)'s end plays EVENT_M11_03 (dinner, m11a0301, the gate at night m11a0303, the "
                    "morning) to (12, 2); leaving the crew room, EVENT_M11_04 (m11a0401) to B2F at (12, 3)")
def ch11_night(t):
    r = yield from maps_in_order(t, [("c00a0601", "MAP_SKY_GUILD_MESS_HALL"),
                                     ("m11a0301", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH11"),
                                     ("m11a0303", "MAP_SKY_GUILD_ENTRANCE_NIGHT"),
                                     ("the morning", "MAP_SKY_GUILD_CREW_ROOM_CH3"), ("m11a0401", "MAP_SKY_GUILD_B2F_CH11")],
                                 lambda f: t.events.get("ch11_b2f3") == f.n)
    sc, _ = t.run.data["ch11_morning"]
    expect(sc == (12, 2), f"the morning at {sc}")
    sc, _ = t.run.data["ch11_b2f3"]
    expect(sc == (12, 3), f"B2F at {sc}")
    return f"{r}; B2F at {sc}"


@check("ch11town", "At (12, 3) the square's west exit plays EVENT_M11_05 (m11a0501: Dusknoir in Treasure Town, "
                   "m11a0502) to B2F at (12, 4)")
def ch11_town(t):
    r = yield from maps_in_order(t, [("m11a0501", "MAP_SKY_TREASURE_TOWN_WEST_CH11"), ("m11a0502", "MAP_SKY_GUILD_B2F_CH11")],
                                 lambda f: t.events.get("ch11_town") == f.n)
    sc, _ = t.run.data["ch11_town"]
    expect(sc == (12, 4), f"scenario {sc}")
    return f"{r}; B2F at {sc}"


@check("ch11dusk", "(12, 4)'s end plays EVENT_M11_06_07 in EoS's order (dinner with Dusknoir, the night, the "
                   "dream) to (13, 0): chapter 12's morning in the crew room")
def ch11_dusk(t):
    r = yield from maps_in_order(t, [("m11a0601", "MAP_SKY_GUILD_MESS_HALL_CH11"),
                                     ("m11a0702", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH11"),
                                     ("m11a0703", "MAP_SKY_TIME_FLOW_CH11"),
                                     ("m11a0704", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH11"),
                                     ("m11a0705", "MAP_SKY_STEAM_CAVE_PEAK_CH11"),
                                     ("m11a0706", "MAP_SKY_FOGBOUND_LAKE_CH11"),
                                     ("m11a0707", "MAP_SKY_GROVYLE_CLOSEUP_CH11")],
                                 lambda f: t.events.get("ch11_next_morning") == f.n)
    sc, where = t.run.data["ch11_next_morning"]
    expect(sc == (13, 0), f"scenario {sc}")
    return f"{r}; {where} at (13, 0)"
