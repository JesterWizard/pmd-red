"""Chapter 11 (EoS's M13 scripts, its chapter 11, "Grovyle the Thief":
documentation/Features/SkyChapter11.md): `ch11gate` at (14, 1) walks into the
guild (EVENT_M13_03); `ch11desert` at (14, 2) takes the crossroads' Northern
Desert (EVENT_M13_04); `ch11end` plays Northern Desert's clearing
(EVENT_M13_07) and the next morning's EVENT_M13_09 to B2F at (14, 6). The M14
part: `ch11quick`, `ch11rest`, `ch11lake` (to chapter 11's save; Continue goes on
with chapter 12: checks/chapter12.py).
`ch10b_clearing` plays EVENT_M13_01 (the card, the news)."""

import numpy as np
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
                  "the hero's idea) to the free roam on B2F at (14, 6)")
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
                                 lambda f: t.events.get("ch11_b2f") == f.n)
    expect(t.run.data["ch11_morning"][0] == (14, 5), f"the morning at {t.run.data['ch11_morning'][0]}")
    sc, where = t.run.data["ch11_b2f"]
    expect(sc == (14, 6), f"scenario {sc}")
    return f"{r}; the free roam on {where} at {sc}"


# Red's dungeon ids the Quicksand dungeons are on (src/sky_story.c)
QUICKSAND_CAVE, QUICKSAND_PIT, UNDERGROUND_LAKE = 18, 42, 53


@check("ch11desert", "The debug menu's R+B clear of Northern Desert at (14, 4) goes on as a real clear: "
                     "EVENT_M13_07 (m13a0701 at the desert's end, where the quicksand is: (14, 5)) to the morning")
def ch11_desert_rb(t):
    yield from t.wait_event("ch11_desert_rb")
    sc, where = t.run.data["ch11_desert_rb"]
    maps = t.run.data.get("ch11_desert_rb_maps", [])
    expect("MAP_SKY_QUICKSAND_CAVE_WAY_IN" in maps, f"m13a0701's map never loaded (maps {maps})")
    expect(sc == (14, 5), f"scenario {sc}")
    return f"{' > '.join(m[8:] for m in maps)}; free roam on {where} at {sc}"


@check("ch11quick", "The crossroads' \"Quicksand Cave\" at (14, 6) plays EVENT_M14_01 in EoS's order (m14a0101, "
                    "the waterfall's vision m05d0334, m14a0112, m14a0103) into Quicksand Cave at (15, 1)")
def ch11_quicksand(t):
    f = yield from t.wait(lambda f: "Where would you like to go?" in (f.text or "") and t.run.game.print_state(f) == 4,
                          "the crossroads' list")
    n = f.n
    f = yield from t.wait(lambda f: f.n >= n + 15, "the list drawn")
    t.snap(f, "list")   # the list: oldest first, the cursor on Quicksand Cave, the one-row question box
    r = yield from maps_in_order(t, [("m14a0101", "MAP_SKY_QUICKSAND_CAVE_WAY_IN"), ("m05d0334", "MAP_SKY_WATERFALL_CH11"),
                                     ("m14a0112", "MAP_SKY_QUICKSAND_CAVE_WAY_IN"), ("m14a0103", "MAP_SKY_QUICKSAND_CAVE")],
                                 lambda f: t.events.get("ch11_quick_dungeon") == f.n)
    sc, loc = t.run.data["ch11_quick_dungeon"]
    expect(sc == (15, 1), f"scenario {sc}")
    expect(loc[0] == QUICKSAND_CAVE, f"dungeon {loc} (expected {QUICKSAND_CAVE}: Sky Tower Summit plays Quicksand Cave)")
    return f"{r}; into Quicksand Cave at {sc}"


@check("ch11quick", "The debug menu's R+B clear of Quicksand Cave goes on as a real clear: the rest stop's free "
                    "roam at (15, 1) (SKY_CH11_GETOUT_EVENT), not the day's end")
def ch11_quicksand_rb(t):
    yield from t.wait_event("ch11_quick_rb")
    sc, where = t.run.data["ch11_quick_rb"]
    expect(where == "MAP_SKY_QUICKSAND_REST_STOP_CH3", f"free roam on {where} (expected the rest stop)")
    expect(sc == (15, 1), f"scenario {sc}")
    return f"{where} at {sc}"


@check("ch11rest", "Quicksand Pit's rest stop (D10P21A's files) draws; its way on (m14a0501, \"Yes\") enters "
                   "Quicksand Pit at (15, 2)")
def ch11_rest_stop(t):
    yield from t.wait_event("ch11_rest_free")
    sc, where, colours = t.run.data["ch11_rest_free"]
    expect(where == "MAP_SKY_QUICKSAND_REST_STOP_CH3", f"free roam on {where}")
    expect(colours >= 8, f"the map drew {colours} colours (a broken map draws a few)")
    yield from t.wait_event("ch11_rest_dungeon")
    sc2, loc = t.run.data["ch11_rest_dungeon"]
    expect(sc2 == (15, 2), f"scenario {sc2}")
    expect(loc[0] == QUICKSAND_PIT, f"dungeon {loc} (expected {QUICKSAND_PIT}: Uproar Forest plays Quicksand Pit)")
    return f"{where} at {sc} ({colours} colours); into Quicksand Pit at {sc2}"


@check("ch11rest", "The debug menu's R+B clear of Quicksand Pit at (15, 2) goes on as a real clear: EVENT_M14_06 "
                   "(m14a0601: Mesprit, (15, 3)) into Underground Lake")
def ch11_quicksand_pit_rb(t):
    yield from t.wait_event("ch11_rest_rb")
    sc, loc = t.run.data["ch11_rest_rb"]
    maps = t.run.data.get("ch11_rest_rb_maps", [])
    expect("MAP_SKY_UNDERGROUND_LAKE" in maps, f"m14a0601's map never loaded (maps {maps})")
    expect(sc == (15, 3), f"scenario {sc}")
    expect(loc[0] == UNDERGROUND_LAKE, f"dungeon {loc} (expected Underground Lake)")
    return f"{' > '.join(m[8:] for m in maps)}; Underground Lake at {sc}"


@check("ch11lake", "Quicksand Pit cleared at (15, 2) plays EVENT_M14_06 (m14a0601: Mesprit, (15, 3)) into "
                   "Underground Lake")
def ch11_lake(t):
    r = yield from maps_in_order(t, [("m14a0601", "MAP_SKY_UNDERGROUND_LAKE")],
                                 lambda f: t.events.get("ch11_lake") == f.n)
    sc, loc = t.run.data["ch11_lake"]
    expect(sc == (15, 3), f"scenario {sc}")
    expect(loc[0] == UNDERGROUND_LAKE, f"dungeon {loc} (expected {UNDERGROUND_LAKE}: Howling Forest plays Underground Lake)")
    return f"{r}; Underground Lake {loc} at {sc}"


@check("ch11lake", "The Mesprit fight is won; EVENT_M14_08_09 in EoS's order (m14a0801, m14a0802, m14a0803, "
                   "m14a0804, the world map's clouds lifting over Quicksand Cave) to its save at (15, 3): chapter "
                   "11's end; Continue goes on with chapter 12's card")
def ch11_mesprit(t):
    yield from t.wait_event("ch11_lake_left")
    expect("ch11lake_fight" in t.events, "no fight on the lake's floor")
    r = yield from maps_in_order(t, [("m14a0801", "MAP_SKY_UNDERGROUND_LAKE"),
                                     ("m14a0802", "MAP_SKY_UNDERGROUND_LAKE_VIEW"),
                                     ("m14a0803", "MAP_SKY_UNDERGROUND_LAKE_VIEW_2"),
                                     ("m14a0804", "MAP_SKY_UNDERGROUND_LAKE"),
                                     ("the world map", "MAP_SKY_WORLD_MAP_3"),
                                     ("the clouds lift", "MAP_SKY_WORLD_MAP_4")],
                                 lambda f: t.events.get("ch11_saved") == f.n)
    sc, _ = t.run.data["ch11_saved"]
    expect(sc == (15, 3), f"saved at {sc}")
    yield from t.wait_event("ch11_continued")
    return f"{r}; saved at {sc}; Continue: {t.run.data['ch11_continued']}"


@check("ch11lake", "m14a0804's world map: the clouds dissolve (src/sky_world_map.c's OBJ window over BG2) to "
                   "level 4 and the new edges form, the window off afterwards; no frame changes much at once (the panel swap "
                   "leaves no blank or half-loaded frame)")
def ch11_clouds_part(t):
    frames = {"MAP_SKY_WORLD_MAP_3": 0, "MAP_SKY_WORLD_MAP_4": 0}
    last = 0
    before, jump = None, 0.0
    while True:
        f = yield
        if f is None or t.events.get("ch11_saved") == f.n:
            break
        name = t.game.map_name(f) if t.game.map_id(f) is not None else None
        last = f.u8(t.syms["gSkyCloudWindow"])
        if name in frames and last:
            frames[name] += 1
            now = np.asarray(f.fb, dtype=np.int16)[..., :3].copy()
            if before is not None:
                jump = max(jump, float((np.abs(now - before).max(axis=2) > 30).mean()))
            before = now
    expect(min(frames.values()) >= 30, f"frames with the window on, by panel: {frames}")
    expect(last == 0, "the window was left on")
    expect(jump < 0.1, f"{jump:.0%} of the screen changed between two frames")
    return f"window on for {frames}; at most {jump:.1%} of the screen changed in a frame"


@check("ch11lake", "m14a0802 / m14a0803 (Grovyle takes the Time Gear): EoS's time stop, the lightning bolt "
                   "sweeping leftwards then rightwards (src/sky_scream.c modes 3 / 4) and the picture greying "
                   "behind it to full stone (SKY_TINT_STONE + 16), both gone by the world map")
def ch11_time_stop(t):
    seen = {}
    while True:
        f = yield
        if f is None or t.events.get("ch11_saved") == f.n:
            break
        name = t.game.map_name(f) if t.game.map_id(f) is not None else None
        mode, tint = f.u8(t.syms["sScreamMode"]), f.u8(t.syms["sSkyVisionTint"])
        if name in ("MAP_SKY_UNDERGROUND_LAKE_VIEW", "MAP_SKY_UNDERGROUND_LAKE_VIEW_2"):
            s = seen.setdefault(name, {"modes": set(), "tint": 0})
            s["modes"].add(mode)
            s["tint"] = max(s["tint"], tint)
        elif name == "MAP_SKY_WORLD_MAP_3":
            expect(mode == 0 and tint == 0, f"on the world map: scream mode {mode}, tint {tint} left on")
    for name, mode in (("MAP_SKY_UNDERGROUND_LAKE_VIEW", 3), ("MAP_SKY_UNDERGROUND_LAKE_VIEW_2", 4)):
        s = seen.get(name)
        expect(s is not None, f"{name} never shown")
        expect(mode in s["modes"], f"{name}: no time stop (modes {sorted(s['modes'])})")
        expect(s["tint"] == 32, f"{name}: the grey reached tint {s['tint']}, not 32 (full stone)")
    return "bolt leftwards (m14a0802), rightwards (m14a0803); both to full stone, off by the world map"
