"""Chapter 6b (EoS's M07 scripts, documentation/Features/SkyChapter6b.md): the
`ch6b` ROM boots at (8, 0) (DEBUG_BOOT_EVENT=SKY_CH6B_START) and plays
EVENT_M07_01_02 (dinner with Team Skull, the night, the morning and its
save), Continue, EVENT_M07_03 to the guild's gate at (8, 1), then the
crossroads' Apple Woods (EVENT_M07_04) into the dungeon at (8, 2); the
`ch6b_cleared` ROM walks Apple Woods and plays EVENT_M07_07_12 to (8, 3)'s
morning and EVENT_M07_13 to (8, 4)."""

from harness import check, expect
from drivers import CROSSROADS

import re

import numpy as np

from .chapter2 import maps_in_order

ASSEMBLY_SIGN = 121   # SKY_OBJ_ASSEMBLY_SIGN (include/sky_story.h)

EVENING_MAPS = [("m07a0101", "MAP_SKY_GUILD_MESS_HALL_CH6B"), ("c00a0301", "MAP_SKY_GUILD_CREW_ROOM_NIGHT"),
                ("m07a0201", "MAP_SKY_GUILD_CREW_ROOM_CH6B")]
CLEARED_MAPS = [("m07a0701", "MAP_SKY_APPLE_WOODS_DEPTHS"), ("m07a0801", "MAP_SKY_GUILD_B1F_CH6B"),
                ("m07a0901", "MAP_SKY_GUILD_MESS_HALL_CH6B"), ("m07a1001", "MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH6B"),
                ("m07a1101", "MAP_SKY_GUILD_CREW_ROOM_CH6B"), ("m07a1201", "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH6B")]


@check("ch6b", "(8, 0) plays EVENT_M07_01_02's scenes in EoS's order (dinner with Team Skull, the good night, "
              "Team Skull in the dark) to the morning's free roam in the crew room")
def ch6b_evening(t):
    r = yield from maps_in_order(t, EVENING_MAPS, lambda f: t.events.get("ch6b_morning_free") == f.n)
    sc, where = t.run.data["ch6b_morning_free"]
    expect(sc == (8, 0), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"the morning on {where}")
    return f"{r}; the morning at {sc}"


@check("ch6b", "Continue from the (8, 0) morning's save comes back to the crew room's free roam")
def ch6b_morning_continue(t):
    yield from t.wait_event("ch6b_morning_continued")
    where = t.run.data.get("ch6b_morning_continued")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"Continue went to {where}")
    return f"Continue: {where}"


@check("ch6b", "Leaving the crew room at (8, 0) plays EVENT_M07_03 (c00a0801, m07a0301: the Perfect Apples) "
              "to free roam at the guild's gate at (8, 1)")
def ch6b_address(t):
    yield from t.wait_event("ch6b_address_start")
    r = yield from maps_in_order(t, [("c00a0801 / m07a0301", "MAP_SKY_GUILD_B2F_CH6B")],
                                 lambda f: t.events.get("ch6b_gate_free") == f.n)
    sc, where = t.run.data["ch6b_gate_free"]
    expect(sc == (8, 1), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_ENTRANCE_DAY", f"free roam on {where}")
    return f"{r}; free roam at {sc} on {where}"


@check("ch6b", "The crossroads' Apple Woods at (8, 1) plays EVENT_M07_04 (m07a0401) and enters the dungeon at (8, 2)")
def ch6b_enter(t):
    yield from t.wait_event("ch6b_cross")
    r = yield from maps_in_order(t, [("m07a0401", "MAP_SKY_APPLE_WOODS")],
                                 lambda f: t.events.get("ch6b_dungeon") == f.n)
    sc, loc = t.run.data["ch6b_dungeon"]
    expect(sc == (8, 2), f"scenario {sc}")
    expect(loc[0] == 4, f"dungeon {loc} (expected 4: Silent Chasm plays Apple Woods)")
    return f"{r}; into Apple Woods at {sc}"


@check("ch6b_cleared", "Apple Woods cleared: EVENT_M07_07_12's scenes in EoS's order (the Perfect Apples, the "
                     "guild, Wigglytuff's outburst, the night) to the morning at (8, 3)")
def ch6b_cleared(t):
    yield from t.wait_event("ch6b_left_woods")
    r = yield from maps_in_order(t, CLEARED_MAPS, lambda f: t.events.get("ch6b_cleared_morning") == f.n)
    sc, where = t.run.data["ch6b_cleared_morning"]
    expect(sc == (8, 3), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_CREW_ROOM_CH3", f"the morning on {where}")
    return f"{r}; the morning at {sc}"


@check("ch6b_cleared", "Leaving the crew room at (8, 3) plays EVENT_M07_13 (m07a1301, m07a1302: the crew's "
                     "apples) to free roam at (8, 4)")
def ch6b_apples(t):
    yield from t.wait_event("ch6b_apples_start")
    r = yield from maps_in_order(t, [("m07a1301", "MAP_SKY_GUILD_B2F_CH6B"), ("m07a1302", "MAP_SKY_GUILD_CREW_ROOM_CH6B")],
                                 lambda f: t.events.get("ch6b_apples_free") == f.n)
    sc, where = t.run.data["ch6b_apples_free"]
    expect(sc == (8, 4), f"scenario {sc}")
    expect(where == "MAP_SKY_GUILD_B2F_CH3", f"free roam on {where}")
    return f"{r}; free roam at {sc} on {where}"


@check("ch6b_cleared", "m07a0701 ends with EoS's compulsory save; Continue from it goes on with the return to the "
                     "guild (m07a0801 on B1F)")
def ch6b_save_continue(t):
    yield from t.wait_event("ch6b_saved_continued")
    where = t.run.data.get("ch6b_saved_continued")
    expect(where == "MAP_SKY_GUILD_B1F_CH6B", f"Continue went to {where}")
    return f"Continue: {where}"


@check("cafe", "The crossroads' stairs at (8, 7) go down to Spinda's Café (EoS P01P04A), Spinda's counter opens the Juice Bar, and back up; the "
               "crossroads' list takes the team to the Hot Spring")
def cafe_spring(t):
    yield from t.wait_event("spring_free")
    got = {k: t.run.data.get(k) for k in ("cafe_free", "cafe_talk", "cafe_back", "spring_free")}
    got["cafe_free"] = got["cafe_free"][0]
    juice = t.run.data.get("cafe_juice") or ""
    expect("Juice Bar" in juice, f"A at Spinda's counter showed {juice!r}, not the Juice Bar")
    expect(got["cafe_free"] == "MAP_SKY_SPINDA_CAFE", f"the stairs went to {got['cafe_free']}")
    expect(got["cafe_back"] in CROSSROADS, f"the café's way out went to {got['cafe_back']}")
    expect(got["spring_free"] == "MAP_SKY_HOT_SPRING_CH3", f"the list went to {got['spring_free']}")
    return ", ".join(f"{k}: {v}" for k, v in got.items())


@check("crossave", "The Assembly Post's sign stands in front of the crossroads' watering hole "
                   "(EoS P01P01A enter.sse layer 7, from scenario (6, 3))")
def crossroads_sign(t):
    def at_watering_hole(f):
        if t.game.map_name(f) not in CROSSROADS or not t.game.ground_free(f):
            return False
        p = t.game.hero_tile(f)
        return p is not None and p[0] >= 37 and p[1] <= 21

    f = yield from t.wait(at_watering_hole, "the watering hole")
    for _ in range(30):          # the camera catches up and the scene's fades finish
        f = yield from t.next("the watering hole to settle")
    kinds = t.game.ground_object_kinds(f)
    t.snap(f, "wateringhole")
    expect(ASSEMBLY_SIGN in kinds, f"object kinds {kinds}; no Assembly Post sign ({ASSEMBLY_SIGN})")
    return f"object kind {ASSEMBLY_SIGN} beside the save point"


@check("crossave", "The Assembly Post is solid, and A at it reads the sign, rings the bell and opens Chimecho's "
                   "Assembly (EoS P01P01A enter27, m00p1001)")
def crossroads_assembly(t):
    f = yield from t.wait(lambda f: t.events.get("post_notice") == f.n, "the Assembly Post's notice")
    t.snap(f, "assemblypost")
    yield from t.wait(lambda f: t.events.get("post_question") == f.n, "the Assembly Post's question")
    f = yield from t.wait(lambda f: not (f.text or "") or t.events.get("post_assembly") == f.n,
                          "the question to close")
    rest = f.fb.copy()
    sign_region = (slice(50, 85), slice(108, 140))
    animated = False
    for _ in range(80):
        f = yield from t.next("the bell's ring animation")
        diff = np.abs(f.fb[sign_region].astype(np.int16) - rest[sign_region].astype(np.int16)).max(axis=2)
        if (diff > 24).sum() > 30:
            t.snap(f, "bellring")
            animated = True
            break
        if t.events.get("post_assembly") == f.n:
            break
    expect(animated, "the bell did not animate (the sign's pixels did not change)")
    f = yield from t.wait(lambda f: t.events.get("post_chimecho") == f.n, "Chimecho's line")
    t.snap(f, "chimecho")
    chimecho_text, chimecho_lives = t.run.data.get("post_chimecho") or ("", [])
    norm = " ".join((chimecho_text or "").replace("~2c", ",").split())
    named = re.search(r"Did you call me, (.+?) and (.+?)\?$", norm)
    expect(named and "NAME_" not in norm, f"Chimecho's line did not name the party: {chimecho_text!r}")
    expect(any(k == 157 for k, _, _ in chimecho_lives),
           f"Chimecho was not at the post for her line: {chimecho_lives}")
    hero = chimecho_lives[0][2] if chimecho_lives else None
    partner = next((p for k, _, p in chimecho_lives if k in (6, 7, 8)), None)
    expect(hero and partner and partner[0] < hero[0] and abs(partner[1] - hero[1]) < 1.5
           and hero[0] - partner[0] < 4,
           f"the partner did not move to the post with the hero: hero {hero}, partner {partner}")
    yield from t.wait(lambda f: t.events.get("post_assembly") == f.n, "the Assembly to open")
    p0, p1 = t.run.data.get("post_bump", (None, None))
    notice = t.run.data.get("post_notice")
    question = t.run.data.get("post_question")
    assembly = t.run.data.get("post_assembly")
    menu_lives = t.run.data.get("post_assembly_lives") or []
    expect(any(k == 157 for k, _, _ in menu_lives),
           f"Chimecho disappeared when the Assembly opened: {menu_lives}")
    expect(p0 is not None and p1 is not None and p1[1] >= 20.4 and p1[1] < p0[1],
           f"the sign is not solid: the hero went from {p0} to {p1} walking up into it")
    expect("Assembly Post" in (notice or ""), f"the sign showed {notice!r}")
    expect("Ring the bell" in (question or ""), f"the question showed {question!r}")
    expect("Chimecho Assembly" in (assembly or ""), f"the bell did not open the Assembly: {assembly!r}")
    f = yield from t.wait(lambda f: t.events.get("post_back") == f.n, "the party back at the post")
    t.snap(f, "assemblyback")
    back = t.run.data.get("post_back")
    expect(t.run.data.get("post_free"), "the player is still frozen after leaving the Assembly")
    free_lives = t.run.data.get("post_free_lives") or []
    expect(not any(k == 157 for k, _, _ in free_lives),
           f"Chimecho did not leave the post after the Assembly: {free_lives}")
    expect(back is not None and abs(back[0] - 28.5) < 0.6 and abs(back[1] - 20.5) < 0.6,
           f"the party did not stay at the post after the Assembly: {back}")
    cam = t.run.data.get("post_camera")
    want = (back[0] * 8 - 120, back[1] * 8 - 80) if back else (None, None)
    expect(cam is not None and abs(cam[0] - want[0]) <= 12 and abs(cam[1] - want[1]) <= 12,
           f"the camera did not centre back on the player: camera {cam}, expected near {want}")
    return f"solid at {p1}; named {named.group(1)!r}/{named.group(2)!r}; {notice!r}; {question!r}; " \
           f"the Assembly; back at {back}"


@check("crossave", "The crossroads' watering hole across from Spinda's Café (EoS P01P01A enter42) saves; "
                   "Continue comes back to the crossroads by it (EoS layer 25)")
def crossroads_save(t):
    yield from t.wait_event("cross_continued_at")
    asked, saved = t.run.data.get("cross_asked"), t.run.data.get("cross_saved")
    expect("save your adventure" in (asked or ""), f"A at the watering hole showed {asked!r}")
    expect(saved in CROSSROADS, f"saved on {saved}")
    where, at = t.run.data.get("cross_continued"), t.run.data.get("cross_continued_at")
    expect(where in CROSSROADS, f"Continue went to {where}")
    expect(at == (36.0, 21.5), f"Continue put the hero at {at}, not by the watering hole (36, 21.5)")
    return f"saved; Continue: {where} at {at}"
