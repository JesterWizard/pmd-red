"""Chapter 6 (documentation/Features/SkyChapter6.md): the `ch6` ROM boots at
chapter 6's start (DEBUG_BOOT_EVENT=SKY_CH6_START, scenario (7, 0)) and plays
the card, the morning and its save, Continue, EVENT_M06_01 (the expedition)
to free roam on B2F at (7, 1), then up the ladder EVENT_M06_02 (the Beach Cave
pit remembered, Team Skull and Skuntank's gas) to free roam on B1F at (7, 2);
the `ch6sentry` ROM starts at the third morning (SKY_CH6_SENTRY_START) and
plays EVENT_M06_04 (the sentry duty), the day's end, the morning at (7, 5) and
EVENT_M06_05 (Team Skull joins the guild) to free roam at (7, 6)."""

from types import SimpleNamespace

import numpy as np
from PIL import Image

from game import ROOT
from harness import check, expect

from .chapter2 import maps_in_order

B1F_MAPS = [("m06a0201", "MAP_SKY_GUILD_B1F_CH6"), ("m01d0712", "MAP_SKY_BEACH_CAVE_PIT_CH6"),
            ("m06a0203", "MAP_SKY_GUILD_B1F_CH6")]
SENTRY_MAPS = [("c00a0101", "MAP_SKY_GUILD_B2F_CH4"), ("m06a0401", "MAP_SKY_GUILD_B2F_CH6"),
               ("c00a1701", "MAP_SKY_GUILD_B2F_CH4"), ("c00a0601", "MAP_SKY_GUILD_MESS_HALL")]
# src/sky_gas.c's three purples (GBA 5-bit colours as the emulator's frames show them)
# the cloud, blended over the grass (GAS_EVA/EVB in src/sky_gas.c)
GAS = np.array([(143, 132, 84), (153, 146, 89), (162, 160, 98), (134, 123, 79)])


@check("ch6", "Chapter 6's card ('Team Skull', over Apple Woods) shows at its start, before the save prompt")
def ch6_chapter_card(t):
    card = np.asarray(Image.open(ROOT / "graphics/custom/chapter_cards/chapter6.png").convert("RGB")).astype(int)
    best = (1e9, 0)
    while True:
        f = yield from t.next("chapter 6's card")
        if "save your adventure" in f.text:
            break
        if f.n % 4 == 0:
            best = min(best, (float(np.abs(f.fb.astype(int) - card).mean()), f.n))
    expect(best[0] < 14, f"no frame like chapter6.png before the save prompt (closest: {best[0]:.1f} at {best[1]})")
    return f"on screen at {best[1]} (mean difference {best[0]:.1f})"


@check("ch6", "The morning at (7, 0) saves; Continue from that save comes back to the crew room's free roam")
def ch6_morning_continue(t):
    yield from t.wait_event("ch6_morning_continued")
    where = t.run.data.get("ch6_morning_continued")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"Continue went to {where}")
    return f"Continue: {where}"


@check("ch6", "Leaving the crew room at (7, 0) plays EVENT_M06_01 (m06a0101 on B2F) to free roam at (7, 1)")
def ch6_address(t):
    yield from t.wait_event("ch6_address_start")
    r = yield from maps_in_order(t, [("m06a0101", "MAP_SKY_GUILD_B2F_CH6")],
                                 lambda f: t.events.get("ch6_b2f_free") == f.n)
    sc, where = t.run.data["ch6_b2f_free"]
    expect(sc == (7, 1), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_B2F_CH3", f"free roam on {where}")
    return f"{r}; free roam at {sc} on {where}"


@check("ch6", "The way up to B1F at (7, 1) plays EVENT_M06_02's scenes in EoS's order (the Beach Cave pit "
              "remembered, Team Skull), to free roam on B1F at (7, 2)")
def ch6_b1f(t):
    yield from t.wait_event("ch6_b1f_start")
    r = yield from maps_in_order(t, B1F_MAPS, lambda f: t.events.get("ch6_b1f_free") == f.n)
    sc, where = t.run.data["ch6_b1f_free"]
    expect(sc == (7, 2), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_B1F_CH3", f"free roam on {where}")
    return f"{r}; free roam at {sc} on {where}"


@check("ch6", "Skuntank's gas (EoS effect 639, src/sky_gas.c) billows over B1F in m06a0203")
def ch6_gas(t):
    yield from t.wait_event("ch6_b1f_start")
    best, shot = (0, 0), None
    while True:
        f = yield from t.next("the gas")
        if t.events.get("ch6_b1f_free") is not None:
            break
        if f.n % 8 or t.game.map_name(f) != "MAP_SKY_GUILD_B1F_CH6":
            continue
        px = f.fb.reshape(-1, 3).astype(int)
        near = np.zeros(len(px), bool)
        for c in GAS:
            near |= np.abs(px - c).max(axis=1) <= 8
        if (int(near.sum()), f.n) > best:
            best, shot = (int(near.sum()), f.n), SimpleNamespace(fb=f.fb.copy(), n=f.n)
    if shot is not None:
        t.snap(shot, "gas")   # the cloud at its thickest
    expect(best[0] >= 150, f"at most {best[0]} gas-coloured pixels on B1F")
    return f"{best[0]} gas-coloured pixels at frame {best[1]}"


@check("ch6sentry", "The third morning (7, 2) plays EVENT_M06_04 (the address, Loudred's sentry duty, the "
                    "mini-game, the results) and the day's end, to the crew room at (7, 5)")
def ch6_sentry(t):
    r = yield from maps_in_order(t, SENTRY_MAPS, lambda f: t.events.get("ch6s_morning_free") == f.n)
    sc, where = t.run.data["ch6s_morning_free"]
    expect(sc == (7, 5), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"the morning on {where}")
    return f"{r}; the morning at {sc} on {where}"


@check("ch6sentry", "Leaving the crew room at (7, 5) plays EVENT_M06_05 (m06a0501: Team Skull joins, "
                    "Wigglytuff's YOOM) to free roam at (7, 6)")
def ch6_skull(t):
    yield from t.wait_event("ch6_skull_start")
    r = yield from maps_in_order(t, [("m06a0501", "MAP_SKY_GUILD_B2F_CH6")],
                                 lambda f: t.events.get("ch6_skull_free") == f.n)
    sc, where = t.run.data["ch6_skull_free"]
    expect(sc == (7, 6), f"scenario {sc}")
    return f"{r}; free roam at {sc} on {where}"
