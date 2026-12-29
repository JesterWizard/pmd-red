"""Chapter 3 (documentation/Features/SkyChapter3.md): the `ch3` ROM boots at
chapter 3's start (DEBUG_BOOT_EVENT=SKY_CH3_START) and plays the morning,
Continue, EVENT_M03_01B to Treasure Town and the free roam's story triggers
(the detour, the Kecleon brothers, the square's vision, Bidoof) into Mt.
Bristle; the `bristle` ROM wins the peak and plays EVENT_M03_10_13 (the
reward, dinner, the storm, the dream's visions) to the demo end; the `peak`
ROM faints at the peak and plays the faint path (EVENT_M03_07A / 07B)."""

import numpy as np
from PIL import Image

from game import GROUND_LIVES, ROOT
from harness import check, expect, fail
from probes import dialogue_ready

from .bristle import DUNGEON_ID
from .chapter2 import maps_in_order

CREW = "MAP_SKY_GUILD_CREW_ROOM_CH3"
# EoS EVENT_HA_CHO + EVENT_M03_01B: the address, then the scenes to Treasure Town
TOWN_MAPS = [
    ("c00a0101 / m03a0101", "MAP_SKY_GUILD_B2F_CH3"), ("m03a0102", "MAP_SKY_GUILD_B1F_CH3"),
    ("m03a0105", "MAP_SKY_GUILD_B2F_CH3"), ("m03a0106", "MAP_SKY_GUILD_ENTRANCE_DAY"),
    ("m00p1101", "MAP_SKY_CROSSROADS"), ("m03a0107", "MAP_SKY_TREASURE_TOWN_SQUARE"),
    ("m03a0108", "MAP_SKY_TREASURE_TOWN_WEST"), ("m03a0109", "MAP_SKY_TREASURE_TOWN_SQUARE"),
]
# EoS EVENT_M03_05_06 after Bidoof's "Yes"
OUTLAW_MAPS = [
    ("m03a0505", "MAP_SKY_DUGTRIO_TUNNEL"), ("m03a0506", "MAP_SKY_GUILD_B1F_CH3"),
    ("m03a0511", "MAP_SKY_CROSSROADS"), ("m03a0601", "MAP_SKY_MT_BRISTLE_ENTRANCE"),
]
# EoS EVENT_M03_10_13 after the peak (c00a0501 plays nothing at (4, 7), as in EoS)
AFTER_MAPS = [
    ("m03a1001", "MAP_SKY_MT_BRISTLE_PEAK"), ("m03a1002", "MAP_SKY_MT_BRISTLE_ENTRANCE"),
    ("m03a1201", "MAP_SKY_GUILD_B1F_CH3"), ("m03d0812", "MAP_SKY_MT_BRISTLE_PEAK"),
    ("m03a1203", "MAP_SKY_GUILD_B1F_CH3"), ("c00a0601", "MAP_SKY_GUILD_MESS_HALL"),
    ("m03a1301", "MAP_SKY_STORM_CLOUDS"), ("m03a1302", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3"),
    ("m03a1303", "MAP_SKY_STORM_CLOUDS"), ("m03a1304", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3"),
    ("m03a1305", "MAP_SKY_TIME_GEAR_FOREST"), ("m03a1306", "MAP_SKY_TIME_GEAR_LAKE"),
    ("m03a1307", "MAP_SKY_TIME_GEAR_VOLCANO"), ("m03a1308", "MAP_SKY_TIME_FLOW"),
    ("m03a1309", "MAP_SKY_STORM_CLOUDS"), ("m03a1310", "MAP_SKY_GROVYLE_RUN"),
    ("m03a1311", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3"), ("m03a1312", "MAP_SKY_GROVYLE_RUN"),
    ("m03a1313", "MAP_SKY_TIME_GEAR_FOREST"), ("m03a1314", "MAP_SKY_GROVYLE_CLOSEUP"),
]
SKY_LIVES_GROVYLE = 174
BLDCNT = 0x50
DISPCNT = 0x00


def demo_end(t, f):
    return dialogue_ready(t.game, f) and "demo ends here" in f.text


def on_map(t, f, name):
    return t.game.map_id(f) is not None and t.game.map_name(f) == name


def card_shown(t, stop):
    """The closest frame to chapter 3's card before stop(f): (mean difference, frame).
    SKY_CHAPTER_CARD queues the card right before a SELECT_MAP, which shows it."""
    card = np.asarray(Image.open(ROOT / "graphics/custom/chapter_cards/chapter3.png").convert("RGB")).astype(int)
    best = (1e9, 0)
    while True:
        f = yield from t.next("chapter 3's card")
        if stop(f):
            return best, f
        if f.n % 4 == 0:
            best = min(best, (float(np.abs(f.fb.astype(int) - card).mean()), f.n))


@check("ch3", "Chapter 3's card ('The Scream') shows at its start, before the first scene")
def ch3_chapter_card(t):
    best, f = yield from card_shown(t, lambda f: "save your adventure" in f.text)
    expect(best[0] < 14, f"no frame like graphics/custom/chapter_cards/chapter3.png before the save prompt "
                         f"(closest: mean difference {best[0]:.1f} at frame {best[1]})")
    return f"on screen at {best[1]} (mean difference {best[0]:.1f})"


@check("ch3", "c00a0201: the morning (scenario (4, 0)) asks to save, then free roam in the crew room; "
              "Continue from that save comes back to the crew room's free roam")
def ch3_morning_continue(t):
    f = yield from t.wait(lambda f: "save your adventure" in f.text, "the morning's save prompt")
    expect(t.game.scenario(f) == (4, 0), f"scenario {t.game.scenario(f)} at the save, expected (4, 0)")
    f = yield from t.wait_event("morning_free")
    expect(on_map(t, f, CREW), f"free roam on {t.game.map_name(f)}, expected the crew room")
    f = yield from t.wait_event("morning_continued")
    where = t.run.data.get("morning_continued")
    expect(where == CREW, f"Continue went to {where}, expected the crew room")
    return f"saved; Continue: free roam on {where} at frame {f.n}"


@check("ch3", "Out of the crew room: the address, then EVENT_M03_01B's scenes in order to Treasure Town's free roam")
def ch3_town_scenes(t):
    yield from t.wait_event("morning_continued")
    msg = yield from maps_in_order(t, TOWN_MAPS, lambda f: "square_free" in t.events)
    f = yield from t.next("free roam in the square")
    expect(t.game.scenario(f) == (4, 1), f"scenario {t.game.scenario(f)}, expected (4, 1)")
    expect(on_map(t, f, "MAP_SKY_TREASURE_TOWN_SQUARE"), f"free roam on {t.game.map_name(f)}")
    return msg


@check("ch3", "Free roam: the townsfolk play their idle animation from the start (EoS), "
              "not only once spoken to")
def ch3_npc_idle(t):
    import struct
    f = yield from t.wait_event("square_idle")
    base = f.u32(t.game.syms["gGroundLives"])
    still, idle = [], 0
    for i in range(GROUND_LIVES):
        e = f.read(base + i * 0x1F4, 0x1F4)
        idn, kind, _, _, species = struct.unpack_from("<hhhhh", e, 0)
        if idn == -1 or kind < 150:   # the team and Red's kinds; the sky townsfolk are 150+
            continue
        anim = struct.unpack_from("<h", e, 0x168)[0]   # the animation playing (low byte the group)
        if anim & 0xF00 == 0x800:
            idle += 1
        else:
            still.append(f"kind {kind} (species {species}) {anim:#x}")
    expect(idle and not still, f"townsfolk on a still frame: {still}")
    return f"{idle} townsfolk in their idle loop"


SHARPEDO_BOULDER = 93   # SKY_OBJ_SHARPEDO_BOULDER (include/sky_story.h)


@check("ch3", "Sharpedo Bluff (EoS H01P99A): town west's left exit leads there (the greenery covers the cave's "
              "mouth, as EoS's until its chapter 21), and its right exit back")
def ch3_sharpedo(t):
    f = yield from t.wait_event("sharpedo")
    where = t.run.data.get("sharpedo")
    expect(where == "MAP_SKY_SHARPEDO_BLUFF", f"walked to {where}, expected Sharpedo Bluff")
    for _ in range(20):
        f = yield from t.next("Sharpedo Bluff")
    t.snap(f, "bluff")
    kinds = t.game.ground_object_kinds(f)
    expect(SHARPEDO_BOULDER in kinds, f"no greenery over the cave's mouth (object kind {SHARPEDO_BOULDER}) among {kinds}")
    cx, cy = t.game.camera_view(f)
    team = [(k, x * 8 - cx, y * 8 - cy) for k, _, (x, y) in t.game.lives_positions(f) if k in (1, 7)]
    expect(len(team) == 2 and all(0 <= x < 240 and 0 <= y < 160 for _, x, y in team),
           f"the team at Sharpedo Bluff: {team}")
    f = yield from t.wait_event("sharpedo_back")
    back = t.run.data.get("sharpedo_back")
    expect(back == "MAP_SKY_TREASURE_TOWN_WEST", f"came back to {back}")
    return f"there and back; team on screen {team}"


@check("ch3", "Free roam: the square's east edge turns the team back (m03a0201: the Kecleon Market first)")
def ch3_detour(t):
    yield from t.wait_event("square_free")
    f = yield from t.wait(lambda f: dialogue_ready(t.game, f) and "over\nthis way" in f.text
                          or "detour_done" in t.events, "m03a0201's line")
    expect("over\nthis way" in f.text, "no 'The Kecleon Market isn't over this way.' before free roam again")
    f = yield from t.wait_event("detour_done")
    expect(t.game.scenario(f) == (4, 1), f"scenario {t.game.scenario(f)}, expected (4, 1)")
    return f"m03a0201, then free roam at frame {f.n}"


def scream_frame(fb):
    """(the line alone on black, all white) for a picture of the scream: EoS's
    2 px line across the middle (src/sky_scream.c: rows 79-80), the burst's
    white"""
    fb = fb.astype(int)
    m = float(fb.mean())
    line = m < 40 and float(fb[79:81].mean()) > 200 and float(fb[:60].mean()) < 5
    return line, m > 250


@check("ch3", "The Kecleon brothers: their shop (Red's shop menu), then EVENT_M03_03: Marill and Azurill, "
              "the dimensional scream (the line, the burst to white), 'HELP!' on black, scenario (4, 2)")
def ch3_kecleon(t):
    f = yield from t.wait_event("kecleon_shop")
    f = yield from t.wait(lambda f: t.game.print_state(f) in (4, 7, 8, 9) and "Kecleon" in f.text
                          or "kecleon_done" in t.events, "the shop's greeting")
    expect("Kecleon" in f.text, "no shop text with 'Kecleon' after talking to the green brother")
    shop = f.text.replace("\n", " ")[:40]
    t.snap(f, "shop")   # the green brother's face and greeting
    line = white = helped = False
    help_bright = None
    while "kecleon_done" not in t.events:
        f = yield from t.next("EVENT_M03_03")
        if on_map(t, f, "MAP_SKY_MT_BRISTLE_PEAK"):
            fb = np.array(f.fb)
            l, w = scream_frame(fb)
            line |= l
            white |= w and line
            if dialogue_ready(t.game, f) and "HELP" in f.text and help_bright is None:
                help_bright = float(fb[:60].astype(int).mean())   # above the text box
        if dialogue_ready(t.game, f) and "HELP" in f.text:
            helped = True
    expect(line, "no white line across the black screen (EoS's scream)")
    expect(white, "the scream never went white after its line")
    expect(helped, "no 'H-h-h...HELP!'")
    expect(help_bright is not None and help_bright < 10,
           f"'HELP!' over brightness {help_bright} (EoS: on black)")
    expect(t.game.scenario(f) == (4, 2), f"scenario {t.game.scenario(f)}, expected (4, 2)")
    return f"shop {shop!r}; the scream (line, white); HELP! on black; scenario (4, 2)"


@check("ch3", "The square at (4, 2): EVENT_M03_04 (Drowzee bumps the hero, the scream, the vision at Mt. Bristle "
              "tinted violet as EoS's, the scream back to black), scenario (4, 3)")
def ch3_vision(t):
    yield from t.wait_event("kecleon_done")
    seen = set()
    line = white = False
    tint = None
    while "vision_done" not in t.events:
        f = yield from t.next("EVENT_M03_04")
        if t.game.map_id(f) is not None:
            seen.add(t.game.map_name(f))
        if on_map(t, f, "MAP_SKY_MT_BRISTLE_PEAK"):
            fb = np.array(f.fb)
            l, w = scream_frame(fb)
            line |= l
            white |= w and line
            if dialogue_ready(t.game, f) and "Drowzee" in (f.text or "") and tint is None:
                # EoS's flush: (colour + (16, 0, 112)) / 2; the peak's rock is
                # beige (blue under green), tinted it is violet
                top = fb[:24].astype(int)
                tint = float(top[..., 2].mean() - top[..., 1].mean())
        if dialogue_ready(t.game, f) and "Drowzee" in (f.text or ""):
            seen.add("Drowzee")
    expect("MAP_SKY_MT_BRISTLE_PEAK" in seen, "the vision's map (Mt. Bristle's peak) never selected")
    expect("Drowzee" in seen, "Drowzee never named")
    expect(line and white, f"the scream: line {line}, white {white}")
    expect(tint is not None and tint > 25, f"the vision's blue - green {tint} (EoS's violet: about 50)")
    expect(t.game.scenario(f) == (4, 3), f"scenario {t.game.scenario(f)}, expected (4, 3)")
    return f"the scream, Drowzee, the vision (blue - green {tint:.0f}); scenario (4, 3)"


@check("ch3", "To the guild by the crossroads; Bidoof on B1F: EVENT_M03_05_06's scenes in order, into Mt. Bristle 1F (4, 5)")
def ch3_outlaw(t):
    f = yield from t.wait_event("guild_b1f")
    where = t.run.data.get("guild_b1f")
    expect(where == "MAP_SKY_GUILD_B1F_CH3", f"walked to {where}, expected the guild's B1F")
    f = yield from t.wait_event("bidoof_talk")
    # his free-roam talk shows his face (a talk script runs for the player:
    # ACTOR_SELF showed the hero's); the picture is the evidence
    f = yield from t.wait(lambda f: "exploring" in f.text or "Huh?" in f.text, "Bidoof's question")
    t.snap(f, "bidoof")
    msg = yield from maps_in_order(t, OUTLAW_MAPS, lambda f: t.game.in_dungeon(f))
    f = yield from t.wait(lambda f: t.game.in_dungeon(f) and t.game.dungeon_location(f) == (DUNGEON_ID, 1),
                          "Mt. Bristle 1F")
    expect(t.game.dungeon_location(f) == (DUNGEON_ID, 1), f"in {t.game.dungeon_location(f)}, expected Mt. Bristle 1F")
    expect(t.game.scenario(f) == (4, 5), f"scenario {t.game.scenario(f)}, expected (4, 5)")
    return msg + f"; Mt. Bristle 1F at frame {f.n}"


@check("bristle", "The peak won: EVENT_M03_10_13's scenes in order (Azurill saved, Magnezone, the reward, "
                  "dinner, the storm, the Time Gears, the dream) to the next morning's crew room")
def ch3_after_scenes(t):
    yield from t.wait_event("left_peak")
    table = AFTER_MAPS + [("the next morning (c00a0201)", "MAP_SKY_GUILD_CREW_ROOM_CH3")]
    return (yield from maps_in_order(t, table, lambda f: t.events.get("next_morning_free") == f.n))


@check("bristle", "The vision told again (m03d0812 sector 0, after Azurill is saved): the peak in EoS's warm "
                  "flashback tint (SKY_VISION_TINT_WARM, screen_FlushOut(.., 8, ..)), not black; off by m03a1203")
def ch3_vision_retold(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_MT_BRISTLE_PEAK") and dialogue_ready(t.game, f)
                          and "difficult" in (f.text or ""), "Drowzee's line in the vision told again")
    tint = f.u8(t.syms["sSkyVisionTint"])
    fb = np.array(f.fb)[:96].astype(int)
    mean, red_blue = float(fb[..., :3].mean()), float(fb[..., 0].mean() - fb[..., 2].mean())
    t.snap(f, "vision_retold")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_GUILD_B1F_CH3"), "m03a1203 (guild B1F)")
    after = f.u8(t.syms["sSkyVisionTint"])
    expect(tint == 2, f"tint {tint} at Drowzee's line (2: SKY_VISION_TINT_WARM)")
    expect(mean > 40, f"mean brightness {mean:.0f} at Drowzee's line (a black screen?)")
    expect(after == 0, f"tint {after} left on in m03a1203")
    return f"tint {tint}, mean {mean:.0f}, red - blue {red_blue:.0f}; off afterwards"


@check("bristle", "The storm (m03a1302, SKY_BACK_EFFECT 3 / 1): the crew room's palettes flash, then are restored")
def ch3_lightning(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3"), "the crew room at night")
    arrived = f.n
    seen, first, last = set(), None, None
    while on_map(t, f, "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3"):
        pal = tuple(f.bg_palette(p)[1] for p in range(12))
        if f.n == arrived + 45:   # faded in, before the thunder (WAIT 30)
            first = pal
        if dialogue_ready(t.game, f):
            last = pal
            break
        seen.add(pal)
        f = yield from t.next("the storm")
    expect(len(seen) >= 4, f"{len(seen)} palette states on the crew room (expected the lightning's frames)")
    expect(last == first, "the palettes at the first box are not the map's own (SKY_BACK_EFFECT 1)")
    return f"{len(seen)} palette states before the first box, then the map's own palettes"


@check("bristle", "The Time Gears (m03a1308, SKY_BACK_EFFECT 2): only the glow (BG3) is shown, its grey swirl (BG2) hidden, as in EoS")
def ch3_time_flow_blend(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_TIME_FLOW"), "v03p09a")
    upper_only = 0
    while on_map(t, f, "MAP_SKY_TIME_FLOW"):
        cnt = f.io(DISPCNT)
        if cnt & 0x800 and not cnt & 0x400:   # BG3 (the glow) on, BG2 (the grey swirl) off
            upper_only += 1
        f = yield from t.next("the time flow")
    expect(upper_only >= 120, f"BG3 alone on {upper_only} frames")
    return f"BG3 alone on {upper_only} frames"


@check("bristle", "The Time Gear in the forest (m03a1305): the gear's and the glow's extend palettes (OBJ 13, 14) "
                  "cycle through EoS's four palette rows (a 72-frame pulse), not one held frame")
def ch3_time_gear_pulse(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_TIME_GEAR_FOREST"), "v03p06a")
    import re
    src = (ROOT / "src/data/sky_eos_effects.h").read_text()
    body = src[src.index("sSkyTimeGearPals"):src.index("sSkyTimeGearLoop")]
    rows = [tuple(int(v) for v in r.split(",")[1:4]) for r in re.findall(r"\{ ([0-9, ]+) \}", body)]
    want = {"gear": set(rows[0:4]), "glow": set(rows[4:8])}   # colours 1-3 of each WAN row
    seen = {"gear": set(), "glow": set()}
    n = 0
    while on_map(t, f, "MAP_SKY_TIME_GEAR_FOREST") and n < 600:
        for p in (13, 14):
            c = tuple(f.obj_palette(p)[1:4])
            for k in want:
                if c in want[k]:
                    seen[k].add(c)
        f = yield from t.next("the forest's Time Gear")
        n += 1
    counts = {k: len(v) for k, v in seen.items()}
    expect(all(c == 4 for c in counts.values()), f"EoS palette rows shown (of 4): {counts}")
    return f"all four palette rows of the gear and the glow shown in {n} frames"


@check("bristle", "The dream (m03a1310, SKY_BACK_SCROLL): the forest scrolls; Grovyle runs across the screen")
def ch3_grovyle_run(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_GROVYLE_RUN"), "v03p11a")
    offs, xs, shown = set(), [], 0
    while on_map(t, f, "MAP_SKY_GROVYLE_RUN"):
        offs.add(t.game.map_scroll(f))
        cam = t.game.camera_view(f)
        for kind, _, (x, y) in t.game.lives_positions(f):
            if kind == SKY_LIVES_GROVYLE:
                xs.append(x)
                shown += 0 <= x * 8 - cam[0] < 240
        f = yield from t.next("the dream")
    expect(len(offs) >= 30, f"{len(offs)} scroll offsets of the lower layer (expected the scrolling forest)")
    expect(xs and max(xs) - min(xs) >= 20, f"Grovyle moved {max(xs) - min(xs) if xs else 0:.0f} tiles")
    expect(shown >= 10, f"Grovyle on screen on {shown} frames")
    return f"{len(offs)} scroll offsets; Grovyle ran {max(xs) - min(xs):.0f} tiles, on screen {shown} frames"


@check("bristle", "After m03a1314 the next morning (4, 7) asks to save (EoS EVENT_HA_KI: chapter 4's days); "
                  "Continue comes back to the crew room's free roam; the bag's level is 1 (EoS "
                  "$SCENARIO_BALANCE_FLAG: 24 items, DEC-140)")
def ch3_next_morning(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_GROVYLE_CLOSEUP"), "m03a1314")
    f = yield from t.wait(lambda f: "save your adventure" in f.text, "the next morning's save prompt")
    expect(t.game.scenario(f) == (4, 7), f"scenario {t.game.scenario(f)}")
    # SKY_SCENARIO_BALANCE_FLAG (include/sky_story.h): m03a1314 sets 1, the bag holds 24
    bag = t.game.script_var(f, "EVENT_ORNAMENT_04")
    expect(bag == 1, f"bag level (SKY_SCENARIO_BALANCE_FLAG) {bag}, expected 1")
    f = yield from t.wait_event("next_morning_continued")
    where = t.run.data.get("next_morning_continued")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"Continue went to {where}")
    bag2 = t.game.script_var(f, "EVENT_ORNAMENT_04")
    expect(bag2 == 1, f"bag level after Continue {bag2}, expected 1 (kept in the save)")
    return f"the morning (4, 7), its save, bag level {bag}; Continue: {where}, bag level {bag2}"


@check("peak", "Fainting at the peak: EVENT_M03_07A (m03a0701, the morning's save) to the crew room; "
               "Continue there; out of it: the address and m03a0702, free roam on B2F")
def ch3_faint_path(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: dialogue_ready(t.game, f) and "end well" in f.text, "m03a0701")
    f = yield from t.wait(lambda f: "save your adventure" in f.text, "the morning's save prompt (c00a0201)")
    f = yield from t.wait_event("faint_free")
    expect(t.run.data.get("faint_free") == CREW, f"free roam on {t.run.data.get('faint_free')}")
    f = yield from t.wait_event("faint_continued")
    expect(t.run.data.get("faint_continued") == CREW, f"Continue went to {t.run.data.get('faint_continued')}")
    f = yield from t.wait(lambda f: dialogue_ready(t.game, f) and "rescue\nAzurill" in f.text
                          or "faint_b2f_free" in t.events, "m03a0702")
    if "rescue\nAzurill" not in f.text:
        fail("no m03a0702 ('Hurry! We have to rescue Azurill!') after the crew room")
    f = yield from t.wait_event("faint_b2f_free")
    expect(t.run.data.get("faint_b2f_free") == "MAP_SKY_GUILD_B2F_CH3", f"free roam on {t.run.data.get('faint_b2f_free')}")
    return f"m03a0701, save, Continue to the crew room, m03a0702, free roam on B2F at frame {f.n}"


@check("peak", "The crew quarters (EoS G01P08A-G01P10A): back east from B2F's main hall, the corridor, "
               "Sunflora's and Bidoof's rooms and back")
def ch3_crew_quarters(t):
    def where():
        return t.run.data.get("crew_tour")
    f = yield from t.wait(lambda f: "sunflora_room" in t.events or len(where() or []) > 6, f"Sunflora's room (tour {where()})")
    t.snap(f, "sunflora_room")
    f = yield from t.wait_event("bidoof_room")
    t.snap(f, "bidoof_room")
    yield from t.wait_event("crew_quarters_done")
    tour = [m[8:] if m else m for m in t.run.data["crew_quarters_done"]]
    want = ["SKY_GUILD_CREW_HALL", "SKY_GUILD_SUNFLORA_ROOM", "SKY_GUILD_CREW_HALL",
            "SKY_GUILD_BIDOOF_ROOM", "SKY_GUILD_CREW_HALL", "SKY_GUILD_B2F_CH3"]
    want = [w[4:] for w in want]
    expect(tour == want, f"walked {tour}, expected {want} (legs {where()})")
    return " -> ".join(tour)


@check("peak", "The field menu (B in free roam): EoS's entries (Items, Team, Others, Exit) and its panel "
               "(rank, points to the next rank, play time, money)")
def ch3_field_menu(t):
    f = yield from t.wait_event("field_menu")
    for _ in range(10):
        f = yield from t.next("the field menu")
    t.snap(f, "menu")
    return "picture of the field menu"


@check("peak", "Guild B1F's boards (EoS G01P03A enter11 / enter12) show their job lists when the hero faces them "
               "(their 5x5 EoS hitboxes keep their bottom row: Red talks to what is just ahead)")
def ch3_job_boards(t):
    lists = []
    for name in ("job_board", "outlaw_board"):
        f = yield from t.wait(lambda f: name in t.events or "boards_done" in t.events,
                              f"the {name} (legs {t.run.data.get('board_legs')})")
        expect(name in t.events, f"no {name} (legs {t.run.data.get('board_legs')})")
        shown = None
        for _ in range(90):
            f = yield from t.next(name)
            # the board's job list: a dark window over the top of the screen
            # (B1F is bright there)
            top = np.array(f.fb)[4:40, 16:224].astype(int)
            if float((top.max(axis=2) < 56).mean()) > 0.4:   # the window's dark fill
                shown = f
                break
        t.snap(f, name)
        expect(shown is not None, f"{name}: no job list (legs {t.run.data.get('board_legs')})")
        lists.append(name)
    # (4, 7): jobs only where the story has been (Beach Cave, Drenched Bluff, Mt. Bristle), ranked as EoS
    base = f.u32(t.syms["gUnknown_203B490"])
    jobs = [f.read(base + 0x50 + i * 0x14, 8) for i in range(8)]
    places = sorted({(j[4], j[5]) for j in jobs if j[0]})
    expect(places and all(d in (0, 1, 2) for d, _ in places), f"board jobs in {places}")
    return f"both boards show their job lists; jobs on {places}"


@check("bristle", "Pictures of the night (m03a1302 to m03a1314) every 20 frames, for comparing with EoS")
def ch3_night_pictures(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3"), "m03a1302")
    n = 0
    while not demo_end(t, f) and "save your adventure" not in f.text:
        if f.n % 20 == 0:
            t.snap(f, f"{n:04d}_{(t.game.map_name(f) or '')[8:]}")
            n += 1
        f = yield from t.next("the night")
    return f"{n} pictures"


@check("bristle", "Pictures of the dream's forest run (m03a1310), every frame, for comparing with EoS")
def ch3_forest_frames(t):
    yield from t.wait_event("left_peak")
    f = yield from t.wait(lambda f: on_map(t, f, "MAP_SKY_GROVYLE_RUN"), "v03p11a")
    for _ in range(40):
        f = yield from t.next("the forest")
    for k in range(90):
        t.snap(f, f"{k:03d}")
        f = yield from t.next("the forest")
    return "90 frames"


@check("ch3", "Pictures of the dimensional screams (EVENT_M03_03's and EVENT_M03_04's visions) every 2 frames, "
              "for comparing with EoS")
def ch3_scream_pictures(t):
    yield from t.wait_event("kecleon_shop")
    n = 0
    while "vision_done" not in t.events:
        f = yield from t.next("the screams")
        if on_map(t, f, "MAP_SKY_MT_BRISTLE_PEAK") and f.n % 2 == 0:
            t.snap(f, f"{n:04d}")
            n += 1
    expect(n > 0, "the visions' map never shown")
    return f"{n} pictures"


@check("scenes", "The debug menu's Scenes (Start, Scenes): picking an EoS scene plays it, and the story goes on "
                 "from there (m02a0111 from chapter 3, m06a0501 and m08a1101 (chapters 6 and 7), then m03a1308)")
def debug_scene_jumps(t):
    from drivers import SCENE_JUMPS
    done = []
    for name, scene_map, next_map in SCENE_JUMPS:
        f = yield from t.wait(lambda f: f"jump_{name}" in t.events, f"the menu's cursor on {name}")
        t.snap(f, f"list_{name}")   # the Scenes list, the cursor on the scene
        if name == SCENE_JUMPS[-1][0]:
            f = yield from t.wait(lambda f: f"info_{name}" in t.events, f"{name}'s details (R)")
            t.snap(f, f"info_{name}")
        f = yield from t.wait(lambda f: f"jump_{name}_done" in t.events or "ch3_stuck" in t.events,
                              f"the jump to {name}")
        maps = t.run.data.get(f"jump_{name}", [])
        expect(scene_map in maps, f"{name}: its map {scene_map} never loaded (maps {maps})")
        expect(next_map in maps and maps.index(next_map) > maps.index(scene_map),
               f"{name}: the story did not go on to {next_map} (maps {maps})")
        done.append(f"{name}: {' > '.join(m[8:] for m in maps)}")
    return "; ".join(done)


@check("ch3", "Quicksave on Mt. Bristle 1F (Rest > Quicksave), reset, resume: the same floor, team, "
              "wild Pokémon and items; the save buffer is not held in play; a second quicksave works")
def ch3_quicksave(t):
    f = yield from t.wait_event("quicksave_start")
    before = t.run.data["quicksave_start"]
    f = yield from t.wait_event("quicksaved")
    t.snap(f, "saved")
    f = yield from t.wait_event("quicksave_resumed")
    t.snap(f, "resumed")
    after = t.run.data["quicksave_resumed"]
    for key in ("place", "team", "wild", "items"):
        expect(after[key] == before[key], f"{key} after resuming: {after[key]}, saved {before[key]}")
    # Dungeon and the 18 KB (0x4800) save buffer would be this much together
    for when, snap in (("before the save", before), ("after resuming", after)):
        expect(snap["heap"] < 119436 + 0x4800, f"{when}: {snap['heap']} bytes of heap in use: "
                                               "is the quick save buffer held through the floor?")
    yield from t.wait_event("quicksaved_again")
    return (f"saved and resumed floor {before['place']}: {len(before['team'])} team, "
            f"{len(before['wild'])} wild, {len(before['items'])} items; heap in play {after['heap']} B")
