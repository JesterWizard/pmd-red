"""Waterfall Cave (chapter 5, Red's Sinister Woods slot).

The `waterfall` ROM boots into Waterfall Cave (SKY_WATERFALL_CAVE_DEBUG_EVENT)
at scenario (6, 4) and walks B1F to B8F's stairs. The expected floors come
from src/data/sky_waterfall_cave_floors.h (tools/make_sky_dungeon_floors.py,
EoS's mappa_s.bin dungeon 6)."""

from game import ROOT
from harness import check, expect, fail
from checks.bristle import eos_floors, tiles_match, props_in_dungeon, result_after

FLOORS_H = ROOT / "src/data/sky_waterfall_cave_floors.h"
TILESET_H = ROOT / "src/data/sky_waterfall_cave_tileset.h"
DUNGEON_ID = 3                 # DUNGEON_SINISTER_WOODS plays Waterfall Cave
SCRIPT_SINISTER_WOODS = 4      # SCRIPT_DUNGEON_SINISTER_WOODS
TILESET = 0x09                 # SKY_WATERFALL_CAVE_TILESET (include/sky_story.h)
MUS_WATERFALL_CAVE = 955       # MUS_SKY_WATERFALL_CAVE
END_WAIT = 900


@check("waterfall", "Debug boot (SKY_WATERFALL_CAVE_DEBUG_EVENT) enters Waterfall Cave B1F at (6, 4)")
def waterfall_boots(t):
    f = yield from t.wait_event("floor_1")
    loc = t.game.dungeon_location(f)
    expect(loc == (DUNGEON_ID, 1), f"dungeon/floor {loc}, expected ({DUNGEON_ID}, 1)")
    expect(t.game.script_var(f, "DUNGEON_ENTER") == SCRIPT_SINISTER_WOODS,
           f"DUNGEON_ENTER {t.game.script_var(f, 'DUNGEON_ENTER')}, expected SCRIPT_DUNGEON_SINISTER_WOODS")
    expect(t.game.scenario(f) == (6, 4), f"scenario {t.game.scenario(f)}, expected (6, 4)")
    return f"Waterfall Cave B1F at frame {f.n}"


@check("waterfall", "Every floor's tiles in VRAM are EoS's Waterfall Cave tileset (dungeon.bin #4); EoS floor layout")
def waterfall_tileset(t):
    eos = eos_floors(FLOORS_H)
    for n in range(1, len(eos) + 1):
        f = yield from t.wait_event(f"floor_{n}")
        bad, size = tiles_match(t, f, "sWaterfallCaveTiles", TILESET_H)
        if bad:
            t.snap(f, f"b{n}f")
            fail(f"B{n}F: {bad} of {size} bytes of the BG tiles at 0x06008000 differ from sWaterfallCaveTiles")
        props = list(eos[n - 1]["props"])
        props[2] = TILESET
        props[0x17] = (props[0x17] * 5 + 39) // 40
        expect(props_in_dungeon(f, t, props), f"B{n}F: EoS's floor properties not found in gDungeon")
    return f"B1F-B{len(eos)}F: EoS tiles and floor properties"


@check("waterfall", "Wild Pokémon on each floor are EoS's (mappa_s.bin species)")
def waterfall_enemies(t):
    eos = eos_floors(FLOORS_H)
    total = 0
    for n in range(1, len(eos) + 1):
        f = yield from t.wait_event(f"floor_{n}")
        spawns = eos[n - 1]["spawns"]
        for m in t.game.pokemon(f):
            if m["species"] not in spawns:
                fail(f"B{n}F: species {m['species']} is not in EoS's list {sorted(spawns)}")
            total += 1
    expect(total > 0, "no wild Pokémon seen")
    return f"{total} wild Pokémon, all from EoS's lists"


@check("waterfall", "Waterfall Cave's music (EoS BGM_WATERFALL_CAVE, song 955) on every floor")
def waterfall_music(t):
    eos = eos_floors(FLOORS_H)
    for n in range(1, len(eos) + 1):
        f = yield from t.wait_event(f"floor_{n}")
        expect(t.game.playing(f, "bgm", MUS_WATERFALL_CAVE), f"B{n}F: {t.game.songs_desc(f)}")
    return f"song {MUS_WATERFALL_CAVE} on B1F-B{len(eos)}F"


@check("waterfall", "B8F's stairs end Waterfall Cave (cleared, DUNGEON_ENTER 4, scenario 6)")
def waterfall_end(t):
    last = len(eos_floors(FLOORS_H))
    f = yield from t.wait_event(f"stairs_{last}")
    expect(f"floor_{last + 1}" not in t.events, f"a floor B{last + 1}F was reached")
    start = f.n
    mode, enter, main, f, modes = yield from result_after(t, f, "Waterfall Cave's result in START_MODE")
    expect(f.n - start < END_WAIT, f"Waterfall Cave ended {f.n - start} frames after B{last}F's stairs")
    expect(mode == modes["STARTMODE_DUNGEON_WON"], f"START_MODE {mode}, expected STARTMODE_DUNGEON_WON")
    expect(enter == SCRIPT_SINISTER_WOODS, f"DUNGEON_ENTER {enter}, expected {SCRIPT_SINISTER_WOODS}")
    expect(main == 6, f"SCENARIO_MAIN {main}, expected 6 (chapter 5)")
    return f"cleared at frame {f.n}"
