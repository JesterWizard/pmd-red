"""EoS's treasure boxes and Eggs (documentation/Features/SkyTreasure.md): the
`treasure` ROM (make DEBUG_SKY_TREASURE=1, Treasure Town at (12, 5)) starts with a
Gorgeous Box, 1000 Poké and an Egg due to hatch in Chansey's care
(SkyTreasure_DebugSetup, src/sky_treasure.c). drivers.treasure checks the Egg at
Chansey Day Care (it hatches, the Pichu joins) and has Xatu Appraisal open the box."""

import re

from harness import check, expect

MONEY_OFF = 0x36C          # TeamInventory.teamMoney (include/structs/str_items.h)
ITEM_FIRST_BOX, ITEM_LAST_BOX = 260, 271
FEE = 150                  # SKY_APPRAISAL_FEE


def plain(text):
    return re.sub(r"#C.|#R|#c\{..\}|#r|#\+|#[A-Z]", "", text or "").replace("~27", "'").replace("\n", " ")


def bag_ids(f, syms):
    inv = f.u32(syms["gTeamInventoryRef"])
    out = []
    for i in range(48):
        flags, _qty, iid = f.u8(inv + 4 * i), f.u8(inv + 4 * i + 1), f.u16(inv + 4 * i + 2)
        if flags & 1:
            out.append(iid)
    return out


EXCL_FIRST = 272   # ITEM_EXCL_FIRST


@check("treasure", "Chansey Day Care hatches the Egg (EoS's text_e.str 913-920: the hatching, \"Accept ... into the "
                   "team?\", Yes: it joins) and Xatu Appraisal opens a Gorgeous Box for 150 Poké (982-994: the "
                   "fee, \"Your Gorgeous Box?\", the reveal); the box's item takes its place in the bag")
def treasure(t):
    yield from t.wait_event("treasure_appraisal")
    care = [plain(x) for x in t.run.data.get("treasure_daycare") or []]
    appr = [plain(x) for x in t.run.data.get("treasure_appraisal") or []]
    all_care = " | ".join(care)
    all_appr = " | ".join(appr)
    expect("Day Care welcomes" in all_care, f"Chansey's boxes {care}")
    expect("hatched" in all_care, f"no hatching at Chansey: {care}")
    expect("Accept Pichu into the team?" in all_care, f"no recruit prompt: {care}")
    accept = [x for x in care if "Accept Pichu" in x]
    expect(not any(x.lstrip().startswith("Chansey") for x in accept),
           f"the recruit prompt is narration (no speaker name): {accept}")
    expect("joined the team" in all_care, f"the Pichu did not join: {care}")
    expect("Appraisal" in all_appr and "150" in all_appr, f"Xatu's welcome and fee: {appr}")
    expect("Your Gorgeous Box?" in all_appr, f"no confirm for the box: {appr}")
    m = re.search(r"Within the box\.\.\. ?was this (.+?)!", all_appr)
    expect(m is not None, f"no reveal: {appr}")
    f = yield
    egg = t.game.script_var(f, "SKY_EGG_SPECIES")
    expect(egg == 0, f"SKY_EGG_SPECIES {egg} after the hatching (expected 0: no Egg)")
    bag = bag_ids(f, t.syms)
    expect(not any(ITEM_FIRST_BOX <= i <= ITEM_LAST_BOX for i in bag), f"a box is still in the bag: {bag}")
    money = f.s32(f.u32(t.syms["gTeamInventoryRef"]) + MONEY_OFF)
    expect(money == 1000 - FEE, f"money {money}, expected {1000 - FEE}")
    return f"Pichu hatched and joined; the box held {m.group(1)}; money {money}"


@check("jobtreasure", "Jobs can pay EoS's treasure boxes and Eggs: back from a job run whose rewards are a "
                      "Sinister Box (Magnezone's \"Take this item as your reward!\", the box in the bag) and an Egg "
                      "(text_e.str 657, 625: \"received an Egg!\", Chansey Day Care has it, three days to hatch)")
def job_treasure(t):
    f = yield from t.wait(lambda f: t.game.map_name(f) == "MAP_SKY_GUILD_B1F_CH3", "the guild's B1F")
    seen, last = [], None
    while True:
        f = yield
        if f is None:
            break
        if f.text and f.text != last:
            last = f.text
            seen.append(plain(f.text))
        if t.game.map_name(f) == "MAP_SKY_GUILD_MESS_HALL":
            break
    text = " | ".join(seen)
    expect("Sinister Box" in text, f"no Sinister Box among the rewards: {seen}")
    expect("please take this Egg" in text and "received an Egg" in text, f"no Egg reward: {seen}")
    egg = t.game.script_var(f, "SKY_EGG_SPECIES")
    days = t.game.script_var(f, "SKY_EGG_DAYS")
    expect(egg == 172, f"SKY_EGG_SPECIES {egg}, expected 172 (Pichu)")   # MONSTER_PICHU
    expect(days in (2, 3), f"SKY_EGG_DAYS {days}, expected 3 (2 once the day ended)")
    bag = bag_ids(f, t.syms)
    expect(271 in bag, f"no Sinister Box (271) in the bag: {bag}")
    return f"box and Egg paid (Egg days {days}); bag {bag}"


@check("swap", "The Croagunk Swap Shop (EoS's menu: Swap, View List, Info, Exit): the debug boot's two or three "
               "1-star Exclusive Items and 200 Poké become the rarer one")
def croagunk_swap(t):
    f = yield from t.wait_event("swap_opening")
    opening = " | ".join(plain(x) for x in t.run.data.get("swap_opening") or [])
    expect("back in business" in opening, f"the opening did not play: {opening!r}")
    f = yield from t.wait_event("swap_screen")
    t.snap(f, "swap_screen")
    f = yield from t.wait_event("swap_done")
    boxes = [plain(x) for x in t.run.data.get("swap_boxes") or []]
    text = " | ".join(boxes)
    expect("Swap Shop" in text, f"no greeting: {boxes} at {t.run.data.get('swap_at')}")
    expect("Anything else" in text, f"no swap: {boxes}")
    ids = bag_ids(f, t.syms)
    exclusive = [i for i in ids if i >= EXCL_FIRST]
    expect(len(exclusive) == 1, f"bag {ids}: expected the reward alone")
    money = f.u32(f.u32(t.syms["gTeamInventoryRef"]) + MONEY_OFF)
    expect(money == 800, f"money {money}")
    t.snap(f, "swap_done")
    return f"Exclusive Item {exclusive[0]} in the bag, 800 Poké left ({len(boxes)} boxes)"
