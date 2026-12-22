"""Chapter 4 (documentation/Features/SkyChapter4.md): the `ch4` ROM boots at
chapter 4's start (DEBUG_BOOT_EVENT=SKY_CH4_START, scenario (5, 0)) and plays
the card, the morning and its save, Continue, EVENT_M04_01 (Loudred, the
gate's flashback, the tunnel, the sentry post), the sentry-duty mini-game,
Chatot's results and the night, to the next morning (5, 5); the `sentry` ROM
plays the mini-game alone (Loudred's offer) through its results."""

import struct

import numpy as np
from PIL import Image

from game import ROOT
from harness import check, expect, fail

from .chapter2 import maps_in_order

# EoS EVENT_M04_01 / EVENT_M04_02_03 in play order
SENTRY_MAPS = [
    ("c00a0101 / m04a0101", "MAP_SKY_GUILD_B2F_CH4"), ("m02d0112 / m04a0103", "MAP_SKY_GUILD_DUSK_CH4"),
    ("m04a0104", "MAP_SKY_GUILD_B2F_CH4"), ("m04a0105", "MAP_SKY_GUILD_CROSS_SECTION"),
    ("m04a0106 / m04a0201", "MAP_SKY_GUILD_B2F_CH4"), ("the next morning", "MAP_SKY_GUILD_CREW_ROOM_CH3"),
]
# struct SentryState (src/sky_sentry_duty.c): round at 6, lives at 7, score at 24
ROUND_OFF, SCORE_OFF = 6, 24


@check("ch4", "Chapter 4's card ('The Gatekeepers', over the grate) shows at its start, before the save prompt")
def ch4_chapter_card(t):
    card = np.asarray(Image.open(ROOT / "graphics/custom/chapter_cards/chapter4.png").convert("RGB")).astype(int)
    best = (1e9, 0)
    while True:
        f = yield from t.next("chapter 4's card")
        if "save your adventure" in f.text:
            break
        if f.n % 4 == 0:
            best = min(best, (float(np.abs(f.fb.astype(int) - card).mean()), f.n))
    expect(best[0] < 14, f"no frame like chapter4.png before the save prompt (closest: {best[0]:.1f} at {best[1]})")
    return f"on screen at {best[1]} (mean difference {best[0]:.1f})"


@check("ch4", "The morning at (5, 0) saves; Continue from that save comes back to the crew room's free roam")
def ch4_morning_continue(t):
    yield from t.wait_event("ch4_morning_continued")
    where = t.run.data.get("ch4_morning_continued")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"Continue went to {where}")
    return f"Continue: {where}"


@check("ch4", "Leaving the crew room at (5, 0) plays EVENT_M04_01 and EVENT_M04_02_03's scenes in EoS's order, "
              "to the next morning's crew room")
def ch4_sentry_maps(t):
    yield from t.wait_event("ch4_sentry_start")
    return (yield from maps_in_order(t, SENTRY_MAPS, lambda f: t.events.get("ch4_day5_free") == f.n))


@check("ch4", "The sentry-duty mini-game plays its six rounds and scores; Chatot then reviews it "
              "(m04a0201: 'Your results were...') and the scenario is (5, 3) or (5, 4)")
def ch4_sentry_game(t):
    yield from t.wait_event("ch4_sentry_start")
    addr = t.game.syms.get("gSkySentry")
    expect(addr is not None, "no gSkySentry symbol")
    top_round, score, reviewed, scn = -1, 0, False, None
    while True:
        f = yield
        if f is None or t.events.get("ch4_day5_free") == f.n:
            break
        raw = f.read(addr, 28)
        top_round = max(top_round, raw[ROUND_OFF])
        score = max(score, struct.unpack_from("<i", raw, SCORE_OFF)[0])
        if "Your results were" in f.text:
            reviewed = True
            scn = t.game.scenario(f)
    expect(top_round == 5, f"rounds reached {top_round + 1} of 6")
    expect(reviewed, "Chatot's review never came")
    expect(scn in ((5, 3), (5, 4)), f"scenario at the review: {scn}")
    return f"six rounds, best score {score}, reviewed at {scn}"


@check("ch4", "After the sentry duty and the night, the next morning is (5, 5) in the crew room's free roam")
def ch4_day5(t):
    f = yield from t.wait_event("ch4_day5_free")
    expect(t.game.scenario(f) == (5, 5), f"scenario {t.game.scenario(f)}")
    expect(t.game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"map {t.game.map_name(f)}")
    return "(5, 5), the crew room"


@check("ch4", "Woken on the crew room's bed, the hero steps off without the save prompt, and stepping "
              "back onto the bed asks to save (EoS G01P07A enter04)")
def ch4_bed_save(t):
    yield from t.wait_event("ch4_bed_on")
    (off_at, asked_off), (on_at, asked_on) = t.run.data["ch4_bed_off"], t.run.data["ch4_bed_on"]
    expect(not asked_off, f"asked to save while stepping off the bed (at {off_at})")
    expect(off_at[0] < 22, f"the hero did not get off the bed: {off_at}")
    expect(asked_on, f"no save prompt back on the bed (at {on_at})")
    return f"off at {off_at}, asked back on at {on_at}"


@check("sentry", "Loudred's sentry duty (SKY_SENTRY_DUTY_EVENT): the mini-game's screen (the grate band, "
                 "the panels, the message box), six rounds, then the results scene (c00a1701)")
def sentry_game(t):
    addr = t.game.syms.get("gSkySentry")
    expect(addr is not None, "no gSkySentry symbol")
    top_round, saw_screen = -1, False
    while True:
        f = yield
        if f is None:
            break
        raw = f.read(addr, 8)
        top_round = max(top_round, raw[ROUND_OFF])
        # the panels' EoS green and the message box's frame blue
        if not saw_screen and f.n % 10 == 0:
            px = f.pixel(60, 80)
            saw_screen = px[1] > 150 and px[0] < 100
        if "Your results were" in f.text or "results were" in f.text:
            expect(saw_screen, "the mini-game's panels were never on screen")
            expect(top_round == 5, f"rounds reached {top_round + 1} of 6")
            return "the panels shown, six rounds, then the results"
    fail("the results scene never came")


@check("perfect", "Every answer right: the results scene (c00a1701) is the perfect one ('The reward will be "
                  "special') and EoS's confetti falls (src/sky_confetti.c: OBJ tiles 0x388-0x38D, palette 14)")
def sentry_perfect(t):
    import struct
    said = confetti = None
    while True:
        f = yield
        if f is None:
            break
        if said is None and ("completely perfect" in f.text or "will be special" in f.text):
            said = f.n
        if confetti is None and f.n % 4 == 0:
            d = f.read(0x07000000, 1024)
            n = 0
            for i in range(128):
                a0, _a1, a2 = struct.unpack_from("<HHH", d, i * 8)
                if (a0 & 0xFF) != 160 and 0x388 <= (a2 & 0x3FF) < 0x38E and a2 >> 12 == 14:
                    n += 1
            if n >= 8:
                confetti = (f.n, n)
                t.snap(f, "confetti")
        if said is not None and confetti is not None:
            return f"the perfect result at {said}; {confetti[1]} pieces of confetti at {confetti[0]}"
    fail("no perfect result" if said is None else "no confetti in the perfect result")
