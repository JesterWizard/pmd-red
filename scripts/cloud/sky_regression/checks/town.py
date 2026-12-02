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
