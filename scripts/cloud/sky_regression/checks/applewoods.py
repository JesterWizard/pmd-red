"""Apple Woods (chapter 6b, Red's Silent Chasm slot).

The `applewoods` ROM boots into Apple Woods (SKY_APPLE_WOODS_DEBUG_EVENT)
at scenario (8, 2) and walks 1F to 12F's stairs. The expected floors come
from src/data/sky_apple_woods_floors.h (tools/make_sky_dungeon_floors.py,
EoS's mappa_s.bin dungeon 7)."""

from game import ROOT
from harness import check, expect, fail
from checks.bristle import eos_floors, tiles_match, props_in_dungeon, result_after

FLOORS_H = ROOT / "src/data/sky_apple_woods_floors.h"
TILESET_H = ROOT / "src/data/sky_apple_woods_tileset.h"
DUNGEON_ID = 4                 # DUNGEON_SILENT_CHASM plays Apple Woods
SCRIPT_SILENT_CHASM = 6        # SCRIPT_DUNGEON_SILENT_CHASM
TILESET = 0x1D                 # SKY_APPLE_WOODS_TILESET (include/sky_story.h)
MUS_APPLE_WOODS = 960          # MUS_SKY_APPLE_WOODS
END_WAIT = 900


@check("applewoods", "Debug boot (SKY_APPLE_WOODS_DEBUG_EVENT) enters Apple Woods 1F at (8, 2)")
def applewoods_boots(t):
    f = yield from t.wait_event("floor_1")
    loc = t.game.dungeon_location(f)
    expect(loc == (DUNGEON_ID, 1), f"dungeon/floor {loc}, expected ({DUNGEON_ID}, 1)")
    expect(t.game.script_var(f, "DUNGEON_ENTER") == SCRIPT_SILENT_CHASM,
           f"DUNGEON_ENTER {t.game.script_var(f, 'DUNGEON_ENTER')}, expected SCRIPT_DUNGEON_SILENT_CHASM")
    expect(t.game.scenario(f) == (8, 2), f"scenario {t.game.scenario(f)}, expected (8, 2)")
    return f"Apple Woods 1F at frame {f.n}"


@check("applewoods", "Every floor's tiles in VRAM are EoS's Apple Woods tileset (dungeon.bin #5); EoS floor layout")
def applewoods_tileset(t):
    eos = eos_floors(FLOORS_H)
    for n in range(1, len(eos) + 1):
        f = yield from t.wait_event(f"floor_{n}")
        bad, size = tiles_match(t, f, "sAppleWoodsTiles", TILESET_H)
        if bad:
            t.snap(f, f"b{n}f")
            fail(f"{n}F: {bad} of {size} bytes of the BG tiles at 0x06008000 differ from sAppleWoodsTiles")
        props = list(eos[n - 1]["props"])
        props[2] = TILESET
        props[0x17] = (props[0x17] * 5 + 39) // 40
        expect(props_in_dungeon(f, t, props), f"{n}F: EoS's floor properties not found in gDungeon")
    return f"1F-{len(eos)}F: EoS tiles and floor properties"


@check("applewoods", "Wild Pokémon on each floor are EoS's (mappa_s.bin species)")
def applewoods_enemies(t):
    eos = eos_floors(FLOORS_H)
    total = 0
    for n in range(1, len(eos) + 1):
        f = yield from t.wait_event(f"floor_{n}")
        spawns = eos[n - 1]["spawns"]
        for m in t.game.pokemon(f):
            if m["species"] not in spawns:
                fail(f"{n}F: species {m['species']} is not in EoS's list {sorted(spawns)}")
            total += 1
    expect(total > 0, "no wild Pokémon seen")
    return f"{total} wild Pokémon, all from EoS's lists"


@check("applewoods", "Apple Woods' music (EoS BGM_APPLE_WOODS, song 960) on every floor")
def applewoods_music(t):
    eos = eos_floors(FLOORS_H)
    for n in range(1, len(eos) + 1):
        f = yield from t.wait_event(f"floor_{n}")
        expect(t.game.playing(f, "bgm", MUS_APPLE_WOODS), f"{n}F: {t.game.songs_desc(f)}")
    return f"song {MUS_APPLE_WOODS} on 1F-{len(eos)}F"


@check("applewoods", "12F's stairs end Apple Woods (cleared, DUNGEON_ENTER 6, scenario 8)")
def applewoods_end(t):
    last = len(eos_floors(FLOORS_H))
    f = yield from t.wait_event(f"stairs_{last}")
    expect(f"floor_{last + 1}" not in t.events, f"a floor {last + 1}F was reached")
    start = f.n
    mode, enter, main, f, modes = yield from result_after(t, f, "Apple Woods's result in START_MODE")
    expect(f.n - start < END_WAIT, f"Apple Woods ended {f.n - start} frames after {last}F's stairs")
    expect(mode == modes["STARTMODE_DUNGEON_WON"], f"START_MODE {mode}, expected STARTMODE_DUNGEON_WON")
    expect(enter == SCRIPT_SILENT_CHASM, f"DUNGEON_ENTER {enter}, expected {SCRIPT_SILENT_CHASM}")
    expect(main == 8, f"SCENARIO_MAIN {main}, expected 8 (chapter 6b)")
    return f"cleared at frame {f.n}"
