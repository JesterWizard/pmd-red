"""Treasure Town's free roam at later scenarios (documentation/Features/SkyChapter3.md,
"Free roam"): the `town7` ROM boots at (7, 2), `town13` at (13, 1), both at the
crossroads (DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT), and walk into the square,
Kecleon Market and the green brother's shop (drivers.town)."""

from harness import check, expect

CHANSEY, XATU, ELECTIVIRE = 113, 178, 502


def _town(t):
    yield from t.wait_event("town_shop")
    return {k: t.run.data.get(k) for k in ("town_square", "town_west", "town_shop")}


@check("town7", "(7, 2): the Kecleon brothers open their shop (DEC-149: from (6, 0) on their talk "
                "fell through to nothing); Electivire is not in the square before (8, 0)")
def town_ch6(t):
    got = yield from _town(t)
    shop = (got["town_shop"] or "").replace("\n", " ")
    expect("Welcome" in shop, f"A at the green brother showed {shop!r}")
    sq = got["town_square"]
    expect(sq and ELECTIVIRE not in sq[2], f"the square at (7, 2) has Electivire: {sq}")
    return f"square {sq}; shop {shop[-60:]!r}"


@check("town13", "(13, 1): Electivire and Chansey in the square, Xatu in Kecleon Market (EoS's "
                 "NPC_EREKIBURU from (8, 0), NPC_RAKKII and NPC_NEITYIO from (12, 0)); the Kecleon shop opens")
def town_ch10b(t):
    got = yield from _town(t)
    sq, west = got["town_square"], got["town_west"]
    expect(sq and ELECTIVIRE in sq[2] and CHANSEY in sq[2], f"the square: {sq}")
    expect(west and XATU in west[2], f"Kecleon Market: {west}")
    shop = (got["town_shop"] or "").replace("\n", " ")
    expect("Welcome" in shop, f"A at the green brother showed {shop!r}")
    return f"square {sq[2]}; west {west[2]}; shop {shop[-60:]!r}"


@check("town17", "(17, 0), the free roam past the demo's end: Treasure Town's square and Kecleon Market keep "
                 "their shopkeepers and the Kecleon shop opens")
def town_after_demo(t):
    got = yield from _town(t)
    sq, west = got["town_square"], got["town_west"]
    expect(sq and ELECTIVIRE in sq[2] and CHANSEY in sq[2], f"the square: {sq}")
    expect(west and XATU in west[2], f"Kecleon Market: {west}")
    shop = (got["town_shop"] or "").replace("\n", " ")
    expect("Welcome" in shop, f"A at the green brother showed {shop!r}")
    return f"square {sq[2]}; west {west[2]}; shop {shop[-60:]!r}"


@check("town7", "(7, 2): Chimecho on guild B1F opens the Assembly (EoS MENU_TEAM_ASSEMBLY, from (6, 1); "
                "DEC-166), and Members shows the friend list")
def town_assembly(t):
    f = yield from t.wait_event("town_assembly_list")
    where, text, at = t.run.data.get("town_chimecho") or (None, "", None)
    text = text.replace("\n", " ")
    expect((where or "").startswith("MAP_SKY_GUILD_B1F"), f"Chimecho's talk on {where} (team at {at})")
    expect("Assembly!" in text, f"Chimecho said {text!r} (team at {at})")
    t.snap(f, "members")
    return f"{where}: {text[-60:]!r}"


@check("cafe12", "(12, 3) (chapter 10, as after a debug skip): the crossroads' stairs go down to Spinda's "
                 "Café (open from EoS's (7, 3); DEC-171), Spinda opens the Juice Bar, and back up")
def cafe_ch10(t):
    f = yield from t.wait_event("cafe_spinda")
    t.snap(f, "spinda")
    f = yield from t.wait_event("cafe_back")
    down, back = (t.run.data.get("cafe_free") or (None,))[0], t.run.data.get("cafe_back")
    expect(down == "MAP_SKY_SPINDA_CAFE", f"the stairs went to {down}")
    expect((back or "").startswith("MAP_SKY_CROSSROADS"), f"the café's way out went to {back}")
    said = (t.run.data.get("cafe_spinda") or "").replace("\n", " ")
    expect("Juice Bar" in said, f"Spinda said {said!r}, not the Juice Bar's welcome")
    return f"down: {down}, back: {back}; Spinda: {said[-40:]!r}"


@check("beachcave", "The beach's cave mouth (EoS D01P11A enter02) asks to go to Beach Cave from (4, 5) "
                    "(DEC-170), and Yes enters it (Red's Tiny Woods, as the crossroads' list)")
def beach_cave(t):
    f = yield from t.wait_event("beach_cave_entered")
    where = t.run.data.get("beach_free")
    ask = (t.run.data.get("beach_cave_ask") or "").replace("\n", " ")
    expect((where or "").startswith("MAP_SKY_BEACH_DAY"), f"the beach path's west exit went to {where}")
    expect("Beach Cave" in ask, f"the cave mouth showed {ask!r} (hero at {t.run.data.get('beach_cave_at')})")
    expect(t.run.data.get("beach_cave_entered"), "Yes did not enter a dungeon")
    t.snap(f, "dungeon")
    return f"{where}: {ask[-50:]!r}; in the dungeon"


@check("bluffbush", "Sharpedo Bluff's greenery over the cave's mouth (EoS H01P99A layer 10, there until EoS's "
                    "chapter 21) is solid and A at it does nothing (DEC-169)")
def bluff_bush(t):
    f = yield from t.wait_event("bush_a")
    t.snap(f, "bush")
    where, at = t.run.data.get("bush_free"), t.run.data.get("bush_walk")
    text, free = t.run.data.get("bush_a")
    expect(where == "MAP_SKY_SHARPEDO_BLUFF", f"town west's left exit went to {where}")
    expect(at and at[1] >= 20, f"the hero walked into the greenery, to {at}")
    expect(not text.strip() and free, f"A at the greenery: {text!r} (free roam: {free})")
    return f"stopped at {at}; A: nothing"


@check("farther", "After chapter 12 the crossroads' list has \"Farther places...\": the expedition's dungeons; "
                  "Mt. Horn is entered as a plain run (Red's Great Canyon slot)")
def farther_places(t):
    f = yield from t.wait_event("farther_list")
    t.snap(f, "farther_list")
    f = yield from t.wait_event("farther_dungeon")
    where = t.game.dungeon_location(f)
    expect(where == (7, 1), f"entered {where}, not Mt. Horn 1F")
    return "Mt. Horn 1F"
