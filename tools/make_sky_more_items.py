#!/usr/bin/env python3
"""Generates the rest of Explorers of Sky's items: every EoS item the demake did
not have (TMs, Unown stones, bows, the recruiting treasures, evolution items...).

    python3 -I tools/make_sky_more_items.py baserom.nds

Reads the DS ROM (needs skytemple-files) and writes, into the repository:
    include/constants/sky_more_items.h      ids
    src/data/sky_more_items.h               kinds, TM learnsets, used-TM codes
    data/item/item_data_sky_more.inc
    data/item/item_names_sky_more.s
    data/item/item_descriptions_sky_more.s

Names and prices are EoS's; descriptions are written for the GBA effects
(documentation/Features/EosItems.md). Icons and sort order are those of the
closest Red item.
"""
import json
import logging
import pathlib
import re
import sys
import textwrap
import warnings

warnings.filterwarnings("ignore")
logging.disable(logging.WARNING)

from ndspy.rom import NintendoDSRom
from skytemple_files.common.types.file_types import FileType
from skytemple_files.common.util import get_ppmdu_config_for_rom

ROOT = pathlib.Path(__file__).resolve().parent.parent
FIRST_ID = 505  # ITEM_SKY_GIFT + 1
TM_NAME = "[M:I0]"
WIDTH = 36  # characters a description line holds

# EoS item id -> (kind, the Red item whose icon it takes, description)
TREASURE = "Held by the leader: {type} Pokémon are easier to recruit."
ITEMS = {
    9: ("THROW_LINE", "ItemNameSilverSpike", "A thorn of solid gold. Hurled, it flies straight at its target."),
    10: ("THROW_ARC", "ItemNameGravelerock", "A prehistoric fossil. Thrown, it arcs over obstacles."),
    43: ("POWER", "ItemNameFriendBow", "Held: greatly boosts the power of moves."),
    66: ("EXP", "ItemNameFriendBow", "Held: earns extra Exp. Points."),
    67: ("EXP", "ItemNameFriendBow", "Held: earns bonus Exp. Points."),
    68: ("IQ", "ItemNameFriendBow", "Held: may raise IQ on a new floor."),
    92: ("HEAL", "ItemNameHealSeed", "Eaten: cures status problems. It slightly fills the belly."),
    93: ("LEVEL", "ItemNameLifeSeed", "Eaten: raises the level by 5. It slightly fills the belly."),
    97: ("VANISH", "ItemNameHealSeed", "Eaten: the Pokémon turns invisible."),
    103: ("NECTAR", "ItemNameLifeSeed", "A sweet nectar. It raises IQ and slightly fills the belly."),
    115: ("GOLDEN_APPLE", "ItemNameHugeApple", "Fills the belly completely and enlarges it greatly."),
    173: ("SELL", "ItemNameUpgrade", "A mysterious mechanical part of unknown purpose."),
    174: ("SELL", "ItemNameUpgrade", "An ancient slab said to hold an incredible secret."),
    178: ("SELL", "ItemNameMoonStone", "An Egg with colors never seen before. What could it be?"),
    179: ("SELL", "ItemNameMoonStone", "A beautiful flower that blooms on Sky Peak."),
    186: ("SELL", "ItemNameUpgrade", "An old box full of treasure. It is worth a great deal!"),
}
TREASURE_TYPES = {57: "", 58: "", 59: "Ice", 60: "Fire", 61: "Ground", 62: "Water", 63: "Rock", 64: "Grass",
                  65: "Flying"}
EVOLUTION = [140] + list(range(152, 166))


def clean(text):
    return re.sub(r"\[[^\]]*\]", "", text)


def ident(name):
    return re.sub(r"[^A-Z0-9]+", "_", name.upper().replace("É", "E")).strip("_")


def key(name):
    name = re.sub(r"\{[^}]*\}", "", name.replace("{TM}", "TM ").replace("{HM}", "HM "))
    return re.sub(r"[^a-z0-9]", "", name.lower().replace("é", "e").replace("♀", "f").replace("♂", "m"))


def cstring(path, prefix):
    out, label = {}, None
    for line in path.read_text().splitlines():
        m = re.match(r"(\w+):", line)
        if m:
            label = m.group(1)
            continue
        m = re.match(r'\s*\.(?:string|asciz) "(.*?)(?:\\0)?"', line)
        if m and label and label.startswith(prefix):
            out[label] = m.group(1)
    return out


def main():
    rom = NintendoDSRom.fromFile(sys.argv[1])
    cfg = get_ppmdu_config_for_rom(rom)
    strings = FileType.STR.deserialize(rom.getFileByName("MESSAGE/text_e.str")).strings
    blocks = {b.name: b.begin for b in cfg.string_index_data.string_blocks.values()}
    eos_items = FileType.ITEM_P.deserialize(rom.getFileByName("BALANCE/item_p.bin")).item_list
    md = FileType.MD.deserialize(rom.getFileByName("BALANCE/monster.md")).entries
    waza = FileType.WAZA_P.deserialize(rom.getFileByName("BALANCE/waza_p.bin"))

    def name_of(i):
        return clean(strings[blocks["Item Names"] + i].replace(TM_NAME, "TM ")).strip()

    red = {x["name"]: x for x in json.loads((ROOT / "data/item/item_data.json").read_text())}
    red_tms = [x for x in red.values() if x["category"] == "CATEGORY_TMS_HMS"]
    move_text = (ROOT / "include/constants/move_id.h").read_text() + (ROOT / "include/constants/sky_gen4.h").read_text()
    moves = set(re.findall(r"#define (MOVE_\w+)", move_text))

    items = []  # (eos id, name, kind, category, analog, description, move, parameter)
    for eos_id, (kind, analog, desc) in ITEMS.items():
        items.append((eos_id, name_of(eos_id), kind, analog, desc, None, 0))
    for eos_id, type_ in TREASURE_TYPES.items():
        desc = TREASURE.format(type=type_) if type_ else "Held by the leader: Pokémon are easier to recruit."
        items.append((eos_id, name_of(eos_id), "RECRUIT", "ItemNameFriendBow", desc, None, type_))
    for eos_id in EVOLUTION:
        items.append((eos_id, name_of(eos_id), "SELL", "ItemNameMoonStone",
                      "An item that lets certain Pokémon evolve.", None, 0))
    for n, eos_id in enumerate(range(400, 428)):
        letter = "ABCDEFGHIJKLMNOPQRSTUVWXYZ!?"[n]
        items.append((eos_id, "%s-Stone" % letter, "UNOWN", "ItemNameGeoPebble",
                      "Held by Unown %s: boosts Attack and Sp. Atk." % letter, None, n))
    for eos_id in range(428, 444):
        items.append((eos_id, name_of(eos_id), "BOW", "ItemNamePechaScarf",
                      "Held: boosts Attack, Defense, Sp. Atk and Sp. Def.", None, 0))
    have = {key(v) for f in (ROOT / "data/item").glob("item_names*.s")
            if f.name != "item_names_sky_more.s" for v in cstring(f, "ItemName").values()}
    for eos_id in range(188, 300):
        e = eos_items[eos_id]
        name = name_of(eos_id)
        if not name.startswith("TM ") or key(name) in have:
            continue
        move = "MOVE_" + ident(name[3:])
        move = {"MOVE_SOLARBEAM": "MOVE_SOLAR_BEAM"}.get(move, move) if move not in moves else move
        assert move in moves, (name, move)
        items.append((eos_id, name, "TM", None, "Teaches the move %s." % name[3:], move, e.move_id))
    items.sort(key=lambda x: (x[2] == "TM", x[0]))
    ids = [FIRST_ID + i for i in range(len(items))]
    tms = [(i, it) for i, it in zip(ids, items) if it[2] == "TM"]

    # A used TM keeps which TM it was in its 7-bit quantity: Red's are id - 125
    # (0..84); the new ones take the values no Red TM uses.
    constants = (ROOT / "include/constants/item.h").read_text()
    by_id = {int(v): k for k, v in re.findall(r"#define ITEM_(\w+) (\d+)\b", constants)}
    taken = {v - 125 for v, k in by_id.items() if (k.startswith("TM_") or k.startswith("HM_")) and v >= 125}
    free = [q for q in range(127, 0, -1) if q not in taken]
    assert len(free) >= len(tms), (len(free), len(tms))
    used_codes = free[:len(tms)]

    names = ["@ The rest of Explorers of Sky's items (tools/make_sky_more_items.py)", ""]
    descs = list(names)
    data = ["/* The rest of Explorers of Sky's items (tools/make_sky_more_items.py) */", ""]
    consts = []
    kinds = []
    seen = {}
    for item_id, (eos_id, name, kind, analog, desc, move, param) in zip(ids, items):
        e = eos_items[eos_id]
        label = "More%03d" % (item_id - FIRST_ID)
        const = "ITEM_" + ident(name.replace("!", "EMARK").replace("?", "QMARK"))
        assert const not in seen and not re.search(r"#define %s\b" % const, constants), const
        seen[const] = item_id
        consts.append("#define %s %d" % (const, item_id))
        if kind == "TM":
            move_type = next(t for t in red_tms if t["moveID"])  # any TM: overridden below
            same = [t for t in red_tms if t["moveID"] == move]
            base = same[0] if same else move_type
            category = "CATEGORY_TMS_HMS"
            sprite, palette, order, action = base.get("spriteID", 8), base.get("paletteID", 5), base["order"], \
                "ITEM_ACTION_TYPE_TM"
        else:
            base = red[analog]
            sprite, palette, order = base.get("spriteID", 0), base.get("paletteID", 0), base["order"]
            category, action = {
                "THROW_LINE": ("CATEGORY_THROWN_LINE", "ITEM_ACTION_TYPE_THROWABLE"),
                "THROW_ARC": ("CATEGORY_THROWN_ARC", "ITEM_ACTION_TYPE_ROCKS"),
                "HEAL": ("CATEGORY_BERRIES_SEEDS_VITAMINS", "ITEM_ACTION_TYPE_FOOD"),
                "LEVEL": ("CATEGORY_BERRIES_SEEDS_VITAMINS", "ITEM_ACTION_TYPE_FOOD"),
                "VANISH": ("CATEGORY_BERRIES_SEEDS_VITAMINS", "ITEM_ACTION_TYPE_FOOD"),
                "NECTAR": ("CATEGORY_BERRIES_SEEDS_VITAMINS", "ITEM_ACTION_TYPE_FOOD"),
                "GOLDEN_APPLE": ("CATEGORY_FOOD_GUMMIES", "ITEM_ACTION_TYPE_FOOD"),
                "SELL": ("CATEGORY_OTHER", "ITEM_ACTION_TYPE_MISC"),
            }.get(kind, ("CATEGORY_HELD_ITEMS", base["actionType"]))
        lines = textwrap.wrap(desc, WIDTH)
        assert len(lines) <= 3, (name, lines)
        names += [".global ItemName%s" % label, "ItemName%s:" % label, '.string "%s\\0"' % name.replace("TM ", "{TM}"), ".align 2,0", ""]
        descs += [".global ItemDescription%s" % label, "ItemDescription%s:" % label,
                  '.string "%s\\n\\0"' % "{NEW_LINE}".join(lines), ".align 2,0", ""]
        data += [".4byte ItemName%s" % label, ".4byte %d" % e.buy_price, ".4byte %d" % e.sell_price,
                 ".byte %s" % category, ".byte %d" % sprite, ".2byte 0", ".4byte ItemDescription%s" % label,
                 ".byte 0, 0, %d" % (kind.startswith("THROW")), ".byte 0", ".2byte %s" % (move or 0),
                 ".byte %d" % order, ".byte %s" % ("1, 1" if kind.startswith("THROW") else "0, 0"),
                 ".byte %d" % palette, ".byte %s" % action, ".byte 0", ""]
        kinds.append((const, kind, param))

    # TM compatibility of Red's species (the Gen 4 ones carry EoS's learnsets)
    mon_names = [strings[blocks["Pokemon Names"] + i] for i in range(600)]
    eos_by_name = {}
    for i, n in enumerate(mon_names):
        if i < len(md) and md[i].national_pokedex_number:
            eos_by_name.setdefault(key(n), i)
    red_names = cstring(ROOT / "data/monster/monster_names.s", "MonsterName")
    red_mons = json.loads((ROOT / "data/monster/monster_data.json").read_text())
    size = (len(tms) + 7) // 8
    species = [red_names.get(mon["name"], "") for mon in red_mons]
    gen4 = (ROOT / "include/constants/sky_gen4.h").read_text()
    for name, sid in re.findall(r"#define MONSTER_(\w+) (\d+)", gen4):
        species += [""] * (int(sid) + 1 - len(species))
        species[int(sid)] = name.replace("_", " ")
    learn = []
    for sid, name in enumerate(species):
        index = eos_by_name.get(key(name))
        bits = [0] * size
        if sid and index is not None and index < len(waza.learnsets):
            have_moves = set(waza.learnsets[index].tm_hm_moves)
            for k, (_, it) in enumerate(tms):
                if it[6] in have_moves:
                    bits[k // 8] |= 1 << (k % 8)
        learn.append("    {%s}," % ", ".join("0x%02x" % b for b in bits))

    head = "/* Generated by tools/make_sky_more_items.py; do not edit. */"
    consts_h = [head, "#ifndef GUARD_CONSTANTS_SKY_MORE_ITEMS_H", "#define GUARD_CONSTANTS_SKY_MORE_ITEMS_H", ""]
    consts_h += consts
    consts_h += ["", "#define ITEM_MORE_FIRST %d" % FIRST_ID, "#define ITEM_MORE_LAST %d" % ids[-1],
                 "#define ITEM_MORE_TM_FIRST %d" % tms[0][0], "#define NUM_MORE_TMS %d" % len(tms), "",
                 "/* what an item does (#defines: assembly includes this header) */"]
    order = ["SELL", "THROW_LINE", "THROW_ARC", "POWER", "EXP", "IQ", "HEAL", "LEVEL", "VANISH", "NECTAR",
             "GOLDEN_APPLE", "RECRUIT", "UNOWN", "BOW", "TM"]
    consts_h += ["#define MORE_%s %d" % (k, n) for n, k in enumerate(order)] + ["", "#endif", ""]

    c = [head, "", "/* {kind, parameter: recruit type or Unown letter} */",
         "static const u8 sMoreItems[ITEM_MORE_LAST - ITEM_MORE_FIRST + 1][2] = {"]
    for const, kind, param in kinds:
        p = 0
        if kind == "RECRUIT":
            p = "TYPE_" + param.upper() if param else "TYPE_NONE"
        elif kind == "UNOWN":
            p = param
        c.append("    [%s - ITEM_MORE_FIRST] = {MORE_%s, %s}," % (const, kind, p))
    c += ["};", "", "static const u16 sMoreTmMoves[NUM_MORE_TMS] = {"]
    c += ["    %s," % it[5] for _, it in tms]
    c += ["};", "", "/* a used TM's quantity (Red's are id - 125) */",
          "static const u8 sMoreUsedTmCodes[NUM_MORE_TMS] = {",
          "    " + ", ".join(map(str, used_codes)) + ",", "};", "",
          "/* by species, a bit per new TM (EoS's TM compatibility) */",
          "static const u8 sMoreTmLearnsets[%d][%d] = {" % (len(species), size)]
    c += learn + ["};", ""]

    (ROOT / "include/constants/sky_more_items.h").write_text("\n".join(consts_h))
    (ROOT / "src/data/sky_more_items.h").write_text("\n".join(c))
    (ROOT / "data/item/item_data_sky_more.inc").write_text("\n".join(data))
    (ROOT / "data/item/item_names_sky_more.s").write_text("\n".join(names))
    (ROOT / "data/item/item_descriptions_sky_more.s").write_text("\n".join(descs))
    print(len(items), "items,", len(tms), "TMs, ids", ids[0], "to", ids[-1])


if __name__ == "__main__":
    main()
