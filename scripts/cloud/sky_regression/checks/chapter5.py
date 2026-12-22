"""Chapter 5 (documentation/Features/SkyChapter5.md): the `ch5` ROM boots at
chapter 5's start (DEBUG_BOOT_EVENT=SKY_CH5_START, scenario (6, 0)) and plays
the card, the morning and its save, Continue, EVENT_M05_01_02 (the address,
the vision, the world map, "Understood?") to free roam at (6, 2); the
`ch5cave` ROM starts at the crossroads' "Waterfall Cave"
(SKY_WATERFALL_CAVE_ENTER_EVENT) and plays EVENT_M05_03 into the dungeon,
B1F-B8F, EVENT_M05_06_09 to the Hot Spring's save, the night, Wigglytuff
(7, 0) and chapter 6's morning (SkyChapter6.md)."""

import os

import numpy as np
from PIL import Image

from game import ROOT
from harness import check, expect, fail

from .chapter2 import maps_in_order

BRIEFING_MAPS = [
    ("m05a0101", "MAP_SKY_GUILD_B2F_CH5"), ("m05a0102", "MAP_SKY_WATERFALL_VISION"),
    ("m05a0103", "MAP_SKY_WATERFALL_VISION_2"), ("m05a0104", "MAP_SKY_GUILD_B2F_CH5"),
    ("m05a0202", "MAP_SKY_WORLD_MAP"), ("m05a0203", "MAP_SKY_GUILD_B2F_CH5"),
]
ENTER_MAPS = [
    ("m05a0301", "MAP_SKY_WATERFALL"), ("m05d0314", "MAP_SKY_WATERFALL"),
    ("m05a0302", "MAP_SKY_WATERFALL_CAVE"), ("m05a0303", "MAP_SKY_WATERFALL"),
    ("m05a0304", "MAP_SKY_WATERFALL_CAVE"),
]
CLEARED_MAPS = [
    ("m05a0601", "MAP_SKY_WATERFALL_CAVE_DEPTHS"), ("m05a0602", "MAP_SKY_HOT_SPRING_SKY"),
    ("m05a0603", "MAP_SKY_HOT_SPRING"), ("m05a0604", "MAP_SKY_WORLD_MAP"), ("m05a0606", "MAP_SKY_HOT_SPRING"),
    ("m05a0701", "MAP_SKY_GUILD_B2F_CH5"), ("m05a0704", "MAP_SKY_THAT_SHAPE"),
    ("m05a0705", "MAP_SKY_GUILD_B2F_CH5"), ("c00a0601", "MAP_SKY_GUILD_MESS_HALL"),
    ("m05a0802", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5"), ("m03d0312", "MAP_SKY_TREASURE_TOWN_WEST_CH5"),
    ("m03d0412", "MAP_SKY_TREASURE_TOWN_SQUARE_CH5"), ("m05a0911", "MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH5"),
]


@check("ch5", "Chapter 5's card ('The First Official Exploration', over the waterfall) shows at its start, "
              "before the save prompt")
def ch5_chapter_card(t):
    card = np.asarray(Image.open(ROOT / "graphics/custom/chapter_cards/chapter5.png").convert("RGB")).astype(int)
    best = (1e9, 0)
    while True:
        f = yield from t.next("chapter 5's card")
        if "save your adventure" in f.text:
            break
        if f.n % 4 == 0:
            best = min(best, (float(np.abs(f.fb.astype(int) - card).mean()), f.n))
    expect(best[0] < 14, f"no frame like chapter5.png before the save prompt (closest: {best[0]:.1f} at {best[1]})")
    return f"on screen at {best[1]} (mean difference {best[0]:.1f})"


@check("ch5", "The morning at (6, 0) saves; Continue from that save comes back to the crew room's free roam")
def ch5_morning_continue(t):
    yield from t.wait_event("ch5_morning_continued")
    where = t.run.data.get("ch5_morning_continued")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"Continue went to {where}")
    return f"Continue: {where}"


@check("ch5", "Leaving the crew room at (6, 0) plays EVENT_M05_01_02's scenes in EoS's order (the vision, "
              "the world map), to free roam at (6, 2)")
def ch5_briefing(t):
    yield from t.wait_event("ch5_briefing_start")
    r = yield from maps_in_order(t, BRIEFING_MAPS, lambda f: t.events.get("ch5_briefing_free") == f.n)
    sc, where = t.run.data["ch5_briefing_free"]
    expect(sc == (6, 2), f"scenario {sc}")
    return f"{r}; free roam at {sc} on {where}"


@check("ch5cave", "The crossroads' Waterfall Cave plays EVENT_M05_03's scenes in order, then enters the "
                  "dungeon at (6, 5)")
def ch5_enter(t):
    r = yield from maps_in_order(t, ENTER_MAPS, lambda f: "ch5_cave_start" in t.events and t.events["ch5_cave_start"] <= f.n)
    sc, loc = t.run.data["ch5_cave_start"]
    expect(sc == (6, 5), f"scenario {sc}")
    expect(loc[0] == 3, f"dungeon {loc}")
    return r


@check("ch5cave", "Waterfall Cave cleared: EVENT_M05_06_09's scenes in order (the depths, the Hot Spring, "
                  "the save, 'That shape...', the night, Wigglytuff); chapter 6's morning at (7, 0)")
def ch5_cleared(t):
    yield from t.wait_event("ch5_left_cave")
    r = yield from maps_in_order(t, CLEARED_MAPS, lambda f: t.events.get("ch5_next_chapter") == f.n)
    sc, where = t.run.data["ch5_next_chapter"]
    expect(sc == (7, 0), f"scenario {sc}")
    expect("ch5_saved" in t.events, "no save at the Hot Spring")
    return r



@check("dojo", "Marowak Dojo's first visit (EoS EVENT_M00_05, m00p0501) ends in the hall's free roam")
def dojo_first_visit(t):
    yield from t.wait_event("dojo_free")
    return f"free roam on {t.run.data['dojo_free']}"


@check("dojo", "Marowak Dojo's first visit is marked seen in its own flag (SKY_DOJO_FLAG_SEEN, bit 15), "
               "not in bit 12 (SKY_DEMO_FLAG_DONE: Continue would replay a chapter's start)")
def dojo_seen_flag(t):
    f = yield from t.wait_event("dojo_free")
    seen, done = (t.game.array_bit(f, "EVENT_T01P01", i) for i in (15, 12))
    expect(seen == 1, "bit 15 (the first visit seen) is not set")
    expect(done == 0, "bit 12 (the demo done) is set: Continue goes back to a chapter's start")
    return "bit 15 set, bit 12 clear"


@check("dojo", "The Normal Maze's B1F is EoS's Normal/Fly Maze (mappa_s.bin 0x35): its species at level 1, "
               "only Oran Berries, Poké and Escape Orbs on the floor")
def dojo_maze_floor(t):
    import re
    from game import load_defines
    f = yield from t.wait_event("dojo_maze")
    loc = t.run.data["dojo_maze"]
    expect(loc == (75, 1), f"dungeon/floor {loc}, expected the Normal Maze's (75) B1F")
    mons = load_defines("include/constants/monster.h", "MONSTER_")
    mons.update(load_defines("include/constants/sky_gen4.h", "MONSTER_"))
    body = re.search(r"sNormalFlyMazeSpawns1\[\] = \{(.*?)\};",
                     (ROOT / "src/data/sky_dojo_maze_floors.h").read_text(), re.S).group(1)
    spawns = {mons[m] for m, _lv, w in re.findall(r"\{ (MONSTER_\w+), (\d+), (\d+) \}", body) if w != "0"}
    wild = t.game.pokemon(f)
    for m in wild:
        if m["species"] not in spawns or m["level"] != 1:
            fail(f"species {m['species']} L{m['level']}: not in EoS's B1F list {sorted(spawns)} at L1")
    items = load_defines("include/constants/item.h", "ITEM_")
    allowed = {items["ITEM_ORAN_BERRY"], items["ITEM_POKE"], items["ITEM_ESCAPE_ORB"]}
    have = t.game.floor_items(f)
    expect(have and set(have) <= allowed, f"floor items {have}")
    expect(wild, "no wild Pokémon")
    return f"{len(wild)} wild Pokémon from EoS's list, items {sorted(have)}"


@check("dojo", "Fainted in a maze: back in the hall, Marowak's \"You couldn't get through...\" (EoS m00p0901)")
def dojo_maze_lost(t):
    yield from t.wait_event("dojo_back")
    lines = t.run.data["dojo_back"]
    expect(any("You couldn~27t get through" in s for s in lines), f"Marowak's lines {lines[:3]}")
    expect(any("We~27ll all try harder" in s for s in lines), "the last line is missing")
    return f"{len(lines)} lines"


def _oam(f):
    """[(tile, palette)] of the shown OBJs (OBJ-window and hidden entries left out)."""
    import struct
    d = f.read(0x07000000, 1024)
    out = []
    for i in range(128):
        a0, _a1, a2 = struct.unpack_from("<HHH", d, i * 8)
        if (a0 & 0xFF) == 160 or (a0 >> 8) & 3 == 2:
            continue
        out.append((a2 & 0x3FF, a2 >> 12))
    return out


def _on_map(t, name, test, what, every=10):
    """test(OAM) on some frame while `name` is the map (sampled every `every` frames)."""
    seen = best = 0
    while True:
        f = yield
        if f is None:
            break
        if f.n % every or t.game.map_id(f) is None or t.game.map_name(f) != name:
            continue
        seen += 1
        n = test(_oam(f))
        best = max(best, n)
        if n:
            return f"{what}: {n} OBJs at frame {f.n}"
    fail(f"{what}: never on {name} ({seen} frames sampled there)" if seen == 0 else
         f"{what}: not drawn on {name} ({seen} frames sampled)")


@check("ch5", "The world map (m05a0202) shows EoS's mark and arrow (src/sky_world_map.c: OBJ tiles 0x380 / 0x384, "
              "palette 14)")
def ch5_world_map_marks(t):
    return (yield from _on_map(t, "MAP_SKY_WORLD_MAP",
                               lambda o: 2 if (0x380, 14) in o and (0x384, 14) in o else 0, "the mark and the arrow"))


@check("ch5cave", "The flood in the depths (m05d0615 / m05d0616, EoS SpecialActing(7)): src/sky_flood.c's band "
                  "(OBJ tiles 0x380-0x3EF, palette 14)")
def ch5_flood(t):
    return (yield from _on_map(t, "MAP_SKY_WATERFALL_CAVE_DEPTHS",
                               lambda o: (lambda n: n if n >= 4 else 0)(sum(1 for tl, pl in o if 0x380 <= tl < 0x3F0 and pl == 14)),
                               "the flood's OBJs", every=4))


@check("ch5cave", "The flood (m05d0616) is in front of the fleeing team (lower OAM indices than the actors: "
                  "AddSpriteOnTop), as EoS's foam covers them")
def ch5_flood_in_front(t):
    import struct

    while True:
        f = yield
        if f is None:
            break
        if f.n % 4 or t.game.map_id(f) is None or t.game.map_name(f) != "MAP_SKY_WATERFALL_CAVE_DEPTHS":
            continue
        d = f.read(0x07000000, 1024)
        flood, actors = [], []
        for i in range(128):
            a0, _a1, a2 = struct.unpack_from("<HHH", d, i * 8)
            if (a0 & 0xFF) == 160 or (a0 >> 8) & 3 == 2:
                continue
            tile, pal = a2 & 0x3FF, a2 >> 12
            if 0x380 <= tile < 0x3F0 and pal == 14:
                flood.append(i)
            elif tile < 22 * 16:   # the ground sprites' VRAM slots (sub_80A62F0): the actors
                actors.append(i)
        if len(flood) < 4 or not actors:
            continue
        expect(max(flood) < min(actors), f"frame {f.n}: a flood OBJ (OAM {max(flood)}) behind an actor (OAM {min(actors)})")
        return f"{len(flood)} flood OBJs before {len(actors)} actor OBJs at frame {f.n}"
    fail("no frame on MAP_SKY_WATERFALL_CAVE_DEPTHS with the flood and the actors")


@check("ch5cave", "The Hot Spring's bathers (m05a0603): EoS's water effect (EFFECT_STUCK_IN_YELLOW_WATER*) and a water "
                  "patch over each body (OBJ tile 0x3E8, palette 14); no shadows (ResetOutputAttribute(256))")
def ch5_bathers(t):
    def test(o):
        patches = sum(1 for tl, pl in o if tl == 0x3E8 and pl == 14)
        shadows = sum(1 for tl, _ in o if 0x1F0 <= tl < 0x1F7)
        return patches if patches >= 5 and shadows <= 1 else 0
    return (yield from _on_map(t, "MAP_SKY_HOT_SPRING", test, "bathers' patches (and at most one shadow)"))


@check("ch5cave", "The Hot Spring's bathers (m05a0603): water patches and rings are sorted by depth with the "
                  "actors (some rings behind all of them, a patch behind a nearer actor), at OBJ priority 2")
def ch5_bathers_depth(t):
    import struct

    seen = 0
    rings_behind = patch_behind = False
    while True:
        f = yield
        if f is None:
            break
        if f.n % 10 or t.game.map_id(f) is None or t.game.map_name(f) != "MAP_SKY_HOT_SPRING":
            continue
        d = f.read(0x07000000, 1024)
        patches, rings, actors = [], [], []
        for i in range(128):
            a0, _a1, a2 = struct.unpack_from("<HHH", d, i * 8)
            if (a0 & 0xFF) == 160 or (a0 >> 8) & 3 == 2:
                continue
            tile, prio, pal = a2 & 0x3FF, (a2 >> 10) & 3, a2 >> 12
            if tile == 0x3E8 and pal == 14:
                patches.append((i, prio))
            elif 0x300 <= tile < 0x380 and pal == 15:
                rings.append((i, prio))
            elif tile < 22 * 16:   # the ground sprites' VRAM slots (sub_80A62F0): the actors
                actors.append(i)
        if len(patches) < 5 or not rings or not actors:
            continue
        seen += 1
        expect(all(p == 2 for _, p in patches + rings), f"frame {f.n}: a patch or ring not at priority 2")
        rings_behind |= max(i for i, _ in rings) > max(actors)
        patch_behind |= max(i for i, _ in patches) > min(actors)
        if rings_behind and patch_behind:
            return f"rings behind the actors and patches sorted among them by frame {f.n}"
    fail(f"not sorted by depth: rings behind {rings_behind}, patch behind a nearer actor {patch_behind} "
         f"({seen} frames sampled)")


# Debugging (not a regression check): SKY_CH5_SNAPS=1 ... -k snaps writes a
# frame 150 frames into each new map to build/sky_tests/shots/ (SKY_CH5_SNAP_MAPS=MAP_A,MAP_B:
# also one a second on those maps).
_EVERY = set(filter(None, os.environ.get("SKY_CH5_SNAP_MAPS", "").split(",")))
if os.environ.get("SKY_CH5_SNAPS"):
    def _snaps(t):
        last, seen, pending = None, {}, None
        while True:
            f = yield
            if f is None:
                return f"{sum(seen.values())} maps"
            name = t.game.map_name(f) if t.game.map_id(f) is not None else None
            if name and name != last:
                seen[name] = seen.get(name, 0) + 1
                pending, last = (f.n + 150, f"{name}_{seen[name]}"), name
            elif pending and f.n == pending[0]:
                t.snap(f, pending[1])
                pending = None
            if (name in _EVERY or "ALL" in _EVERY) and f.n % int(os.environ.get("SKY_SNAP_EVERY", "60")) == 0:      # SKY_CH5_SNAP_MAPS: every second there
                t.snap(f, f"{name}_every")
            if os.environ.get("SKY_OAM_DUMP") and str(f.n) in os.environ["SKY_OAM_DUMP"].split(","):
                open(os.path.join(t.run.out if hasattr(t.run, "out") else "build", f"oam_{f.n}.bin"), "wb").write(f.read(0x07000000, 1024) + f.read(0x06010000 + 0x3F0 * 32, 16 * 32) + f.read(0x05000200, 512))

    for _rom in os.environ.get("SKY_SNAP_ROMS", "ch5,ch5cave").split(","):
        check(_rom, "snaps: a frame into each new map", name=f"{_rom}_snaps")(_snaps)


# Debugging (not a regression check): SKY_EMOTE_SNAPS=rom1,rom2 ... -k emote
# writes every 4th frame showing an emote (Red's emotion effects: OBJ tiles
# 0x260-0x2FF) to build/sky_tests/shots/.
if os.environ.get("SKY_EMOTE_SNAPS"):
    def _emote_snaps(t):
        n = 0
        while True:
            f = yield
            if f is None:
                return f"{n} frames"
            if f.n % 4:
                continue
            import struct
            d = f.read(0x07000000, 1024)
            for i in range(128):
                a0, a1, a2 = struct.unpack_from("<HHH", d, i * 8)
                if (a0 & 0xFF) == 160 or (a0 >> 8) & 3 == 2 or not 0x260 <= (a2 & 0x3FF) < 0x300:
                    continue
                name = t.game.map_name(f) if t.game.map_id(f) is not None else "none"
                if "SENTRY" in name or "KIT" in name:
                    break
                x, y = a1 & 0x1FF, a0 & 0xFF
                x = x - 512 if x > 255 else x
                y = y - 256 if y > 159 else y
                box = (max(0, x - 24), max(0, y - 16), min(240, x + 40), min(160, y + 48))
                if box[2] <= box[0] or box[3] <= box[1]:
                    continue
                os.makedirs(t.out_dir, exist_ok=True)
                Image.fromarray(f.fb).crop(box).resize(((box[2] - box[0]) * 4, (box[3] - box[1]) * 4), Image.NEAREST).save(
                    os.path.join(t.out_dir, f"{t.run.name}_emotecrop_{name}_f{f.n}.png"))
                n += 1
                break

    for _rom in os.environ["SKY_EMOTE_SNAPS"].split(","):
        check(_rom, "emote snaps", name=f"{_rom}_emote")(_emote_snaps)
