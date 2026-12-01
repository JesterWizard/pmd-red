"""Chapter 11 (EoS's M13 scripts, its chapter 11, "Grovyle the Thief":
documentation/Features/SkyChapter11.md): `ch11gate` at (14, 1) walks into the
guild (EVENT_M13_03); `ch11desert` at (14, 2) takes the crossroads' Northern
Desert (EVENT_M13_04); `ch11end` plays Northern Desert's clearing
(EVENT_M13_07) and the next morning's EVENT_M13_09 to the demo's end.
`ch10b_clearing` plays EVENT_M13_01 (the card, the news)."""

from harness import check, expect

from .chapter2 import maps_in_order

# Red's dungeon id Northern Desert is on (src/sky_story.c)
NORTHERN_DESERT = 15


@check("ch11gate", "At (14, 1) the gate's way into the guild plays EVENT_M13_03 (the meeting m13a0301, Chatot's "
                   "map m13a0302, the teams m13a0303) to the free roam on B1F at (14, 2)")
def ch11_guild(t):
    r = yield from maps_in_order(t, [("m13a0301", "MAP_SKY_GUILD_B1F_CH11"), ("m13a0302", "MAP_SKY_WORLD_MAP_2"),
                                     ("m13a0303", "MAP_SKY_GUILD_B1F_CH11")],
                                 lambda f: t.events.get("ch11_b1f") == f.n)
    sc, where = t.run.data["ch11_b1f"]
    expect(t.run.data["ch11_gate"][0] == (14, 1), f"the gate at {t.run.data['ch11_gate'][0]}")
    expect(sc == (14, 2), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


@check("ch11desert", "The crossroads' \"Northern Desert\" at (14, 2) plays EVENT_M13_04 (m13a0401) into Northern "
                     "Desert at (14, 4)")
def ch11_desert(t):
    r = yield from maps_in_order(t, [("m13a0401", "MAP_SKY_NORTHERN_DESERT")],
                                 lambda f: t.events.get("ch11_dungeon") == f.n)
    sc, loc = t.run.data["ch11_dungeon"]
    expect(sc == (14, 4), f"scenario {sc}")
    expect(loc[0] == NORTHERN_DESERT, f"dungeon {loc} (expected {NORTHERN_DESERT}: Magma Cavern plays Northern Desert)")
    return f"{r}; into Northern Desert at {sc}"


@check("ch11end", "Northern Desert cleared plays EVENT_M13_07 in EoS's order (the desert's end, the world map's "
                  "clouds parting, the report, dinner, the night) to the morning at (14, 5); out of the crew room EVENT_M13_09 (the plan, the vision, "
                  "the hero's idea) to the demo's end at (14, 6)")
def ch11_end(t):
    r = yield from maps_in_order(t, [("m13a0701", "MAP_SKY_QUICKSAND_CAVE_WAY_IN"),
                                     ("m13a0701's world map", "MAP_SKY_WORLD_MAP_2"),
                                     ("the clouds part", "MAP_SKY_WORLD_MAP_3"),
                                     ("m13a0801", "MAP_SKY_GUILD_B1F_CH11"),
                                     ("c00a0601", "MAP_SKY_GUILD_MESS_HALL"),
                                     ("c00a0301", "MAP_SKY_GUILD_CREW_ROOM_NIGHT"),
                                     ("the morning", "MAP_SKY_GUILD_CREW_ROOM_CH3"),
                                     ("m13a0901", "MAP_SKY_GUILD_B2F_CH11"),
                                     ("m13d0712", "MAP_SKY_QUICKSAND_CAVE_WAY_IN"),
                                     ("m13a0903", "MAP_SKY_GUILD_B2F_CH11")],
                                 lambda f: t.events.get("ch11_demo_end") == f.n)
    expect(t.run.data["ch11_morning"][0] == (14, 5), f"the morning at {t.run.data['ch11_morning'][0]}")
    sc = t.run.data["ch11_demo_end"]
    expect(sc == (14, 6), f"scenario {sc}")
    return f"{r}; the demo's end at {sc}"
