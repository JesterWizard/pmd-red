"""EoS's items (ids 245-259, sky build: documentation/Features/EosItems.md).
`items` is Drenched Bluff with the self-test of src/sky_eos_items.c
(DEBUG_EOS_ITEMS=1), which applies the effects to the leader at B1F's start
and counts B2F's Poke after the Dough Seed; the check reads its results
(gEosItemsTest). The static checks read the sky build's item table."""

import re

from game import ROOT
from harness import check, expect

# struct EosItemsTest's fields, in order (src/sky_eos_items.c)
FIELDS = ["floors", "slotRoundTrip", "heldRoundTrip", "violentAtk", "violentSpAtk", "slip", "slipTerrain",
          "floorWater", "dropeye", "dropeyeCamera", "xEye", "orenDamage", "allMachSpeed", "pureStairsDist",
          "doughPiles", "categoryOk", "floorPoke", "viaStairsDist", "vileDef", "lookalikeBits"]
STATUS_SLIP = STATUS_DROPEYE = 4
STATUS_CROSS_EYED = 2
LOOKALIKES = ["Vile Seed", "Gravelyrock", "No-Slip Cap", "Gone Pebble", "Wander Gummi", "Gaggle Specs",
              "Y-Ray Specs", "Sky Gift"]   # ids 497-504
MAX_STAT_STAGE = 20
CROSSABLE_TERRAIN_LIQUID = 1
EOS_ITEMS = ["X-Eye Seed", "Pure Seed", "Violent Seed", "Dropeye Seed", "Reviser Seed", "Slip Seed", "Via Seed",
             "Dough Seed", "Mix Elixir", "Oren Berry", "Spurn Orb", "All-Mach Orb", "Foe-Fear Orb", "All-Hit Orb",
             "Foe-Seal Orb"]
# 260-271: EoS's treasure boxes (documentation/Features/SkyTreasure.md)
EOS_BOXES = [f"{k} Box" for k in ("Gorgeous", "Heavy", "Shiny", "Nifty", "Dainty", "Glittery", "Pretty", "Deluxe",
                                   "Light", "Cute", "Hard", "Sinister")]


def results(t, f):
    raw = f.read(t.syms["gEosItemsTest"], len(FIELDS))
    return dict(zip(FIELDS, raw))


@check("items", "The EoS items' effects on the leader (Drenched Bluff B1F): Violent Seed both offensive stages "
                "to 20, Slip (water crossable), Dropeye (dark even in rooms), X-Eye (cross-eyed), Oren Berry 10 "
                "damage, All-Mach Orb speed, Pure Seed to the stairs, Via Seed a warp; ids past 255 survive the save format")
def items_effects(t):
    f = yield from t.wait_event("floor_1")
    # the self-test runs before the leader's first turn
    r = results(t, f)
    errs = []
    want = dict(floors=1, slotRoundTrip=1, heldRoundTrip=1, categoryOk=1, violentAtk=MAX_STAT_STAGE,
                violentSpAtk=MAX_STAT_STAGE, slip=STATUS_SLIP, dropeye=STATUS_DROPEYE, dropeyeCamera=1,
                xEye=STATUS_CROSS_EYED, orenDamage=10,
                vileDef=0, lookalikeBits=7)
    for k, v in want.items():
        if r[k] != v:
            errs.append(f"{k} {r[k]}, expected {v}")
    if r["floorWater"] == CROSSABLE_TERRAIN_LIQUID and r["slipTerrain"] < CROSSABLE_TERRAIN_LIQUID:
        errs.append(f"Slip: crossable terrain {r['slipTerrain']} on a water floor")
    if r["allMachSpeed"] < 2:
        errs.append(f"All-Mach Orb: speed stage {r['allMachSpeed']}")
    if r["pureStairsDist"] > 1:
        errs.append(f"Pure Seed: {r['pureStairsDist']} tiles from the stairs")
    if r["viaStairsDist"] in (0, 0xFF):
        errs.append(f"Via Seed: the leader stayed on the stairs ({r['viaStairsDist']})")
    expect(not errs, "; ".join(errs))
    return ", ".join(f"{k}={v}" for k, v in r.items())


@check("items", "The Dough Seed eaten on B1F brings 4 more Poké piles on B2F")
def items_dough(t):
    f = yield from t.wait_event("floor_2")
    r = results(t, f)
    expect(r["floors"] == 2, f"the self-test ran on {r['floors']} floors")
    expect(r["doughPiles"] == 4, f"the Dough Seed added {r['doughPiles']} Poké piles on B2F")
    expect(r["floorPoke"] >= r["doughPiles"], f"{r['floorPoke']} Poké piles on B2F in all")
    return f"the Dough Seed's {r['doughPiles']} Poké piles on B2F ({r['floorPoke']} in all)"


@check("tools", "The sky build's item table has EoS's 15 items at ids 245-259 and its 12 treasure boxes at 260-271, with their names")
def items_table(t):
    inc = (ROOT / "data/item/item_data_sky.inc").read_text()
    names = (ROOT / "data/item/item_names_sky.s").read_text()
    labels = re.findall(r"^\.4byte (ItemName\w+)", inc, re.M)
    strings = dict(re.findall(r"^(ItemName\w+):\n\.string \"([^\"\\]+)", names, re.M))
    got = [strings.get(l) for l in labels]
    expect(got == EOS_ITEMS + EOS_BOXES, f"item_data_sky.inc names {got}")
    consts = (ROOT / "include/constants/item.h").read_text()
    ids = [int(m) for m in re.findall(r"#define ITEM_(?:X_EYE_SEED|FOE_SEAL_ORB|GORGEOUS_BOX|SINISTER_BOX) (\d+)", consts)]
    expect(ids == [245, 259, 260, 271], f"ITEM_X_EYE_SEED / FOE_SEAL_ORB / GORGEOUS_BOX / SINISTER_BOX {ids}")
    return f"{len(got)} items: {got[0]} .. {got[-1]}"


@check("tools", "EoS's lookalike items and the Sky Gift are ids 497-504, and the EoS floors carry them")
def lookalike_table(t):
    names = (ROOT / "data/item/item_names_sky_lookalike.s").read_text()
    got = re.findall(r"^\.string \"([^\"\\]+)", names, re.M)
    expect(got == LOOKALIKES, f"names {got}")
    consts = (ROOT / "include/constants/item.h").read_text()
    ids = [int(m) for m in re.findall(r"#define ITEM_(?:VILE_SEED|SKY_GIFT) (\d+)", consts)]
    expect(ids == [497, 504], f"ITEM_VILE_SEED / ITEM_SKY_GIFT {ids}")
    floors = "".join(p.read_text() for p in (ROOT / "src/data").glob("sky_*_floors.h"))
    left = sorted({n for n in LOOKALIKES if f"left out: {n}" in floors})
    expect(not left, f"floors still leave out {left}")
    missing = [c for c in ("VILE_SEED", "GRAVELYROCK", "NOSLIP_CAP", "GONE_PEBBLE", "WANDER_GUMMI",
                           "GAGGLE_SPECS", "YRAY_SPECS", "SKY_GIFT") if f"ITEM_{c}," not in floors]
    expect(not missing, f"no floor spawns {missing}")
    return f"{len(got)} items on the EoS floors"


@check("tools", "the rest of EoS's items are ids 505-632 (with 44 new TMs), and the floors spawn them")
def more_items_table(t):
    consts = (ROOT / "include/constants/sky_more_items.h").read_text()
    ids = dict((n, int(v)) for n, v in re.findall(r"#define (ITEM_\w+) (\d+)\b", consts))
    expect(ids["ITEM_MORE_FIRST"] == 505 and ids["ITEM_MORE_LAST"] == 632, "ITEM_MORE_FIRST / LAST")
    names = (ROOT / "data/item/item_names_sky_more.s").read_text().count(".string ")
    expect(names == 128, f"{names} names")
    floors = "".join(p.read_text() for p in (ROOT / "src/data").glob("sky_*_floors.h"))
    expect("left out: TM" not in floors, "floors still leave TMs out")
    spawned = [c for c in ids if f"{{ {c}," in floors and ids[c] >= 505]
    expect("ITEM_TM_ROOST" in spawned, "no floor spawns TM Roost")
    return f"{names} items; the floors spawn {len(spawned)} of them"
