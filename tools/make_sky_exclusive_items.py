#!/usr/bin/env python3
"""Generates Explorers of Sky's Exclusive Items for the starter Pokemon.

    python3 -I tools/make_sky_exclusive_items.py baserom.nds

Reads the DS ROM (needs skytemple-files) and writes, into the repository:
    include/constants/sky_exclusive_items.h    id range
    src/data/sky_exclusive_items.h             family, effect and swap tables
    data/item/item_data_sky_excl.inc           item data entries
    data/item/item_names_sky_excl.s
    data/item/item_descriptions_sky_excl.s
"""
import collections
import logging
import pathlib
import re
import sys
import warnings

warnings.filterwarnings("ignore")
logging.disable(logging.WARNING)

from ndspy.rom import NintendoDSRom
from skytemple_files.common.types.file_types import FileType
from skytemple_files.common.util import get_ppmdu_config_for_rom

ROOT = pathlib.Path(__file__).resolve().parent.parent
FIRST_ID = 272  # ITEM_SINISTER_BOX + 1
FIRST_EXCLUSIVE = 444  # EoS id of the Prism Ruff
# Every species the sky build lets you start with, hero or partner.
TEAM = ["Bulbasaur", "Charmander", "Squirtle", "Pikachu", "Pichu", "Chikorita", "Cyndaquil",
        "Totodile", "Treecko", "Torchic", "Mudkip", "Turtwig", "Chimchar", "Piplup", "Shinx",
        "Riolu", "Eevee", "Vulpix", "Phanpy", "Skitty", "Meowth", "Munchlax"]
EEVEELUTIONS = ["Eevee", "Vaporeon", "Jolteon", "Flareon", "Espeon", "Umbreon", "Leafeon", "Glaceon"]
ARM9_EFFECT_DATA = 622884  # (effect id, stat boost index) per exclusive item

# EoS effect id -> (our enum, description lines)
EFFECTS = {
    0: ("STATS", None),
    6: ("EXPLOSION", ["Halves the damage taken from", "explosions."]),
    9: ("WEATHER", ["Protects against weather damage."]),
    15: ("BURN_FOE", ["May burn a foe that attacks."]),
    16: ("PARALYZE_FOE", ["May paralyze a foe that attacks."]),
    20: ("HOLD_FOE", ["May shadow-hold a foe that attacks."]),
    31: ("SPECIAL_GUARD", ["Halves the damage taken from", "special attacks."]),
    35: ("COUNTER", ["Returns 1/4 of the damage taken from", "physical attacks."]),
    36: ("LONG_TOSS", ["Thrown items fly farther."]),
    48: ("SUN_SPEED", ["Boosts movement speed in", "sunny weather."]),
    68: ("BYPASS_SCREENS", ["Attacks ignore Reflect and", "Light Screen."]),
    69: ("GHOST_HIT", ["Normal and Fighting moves can", "hit Ghost types."]),
    73: ("REGEN", ["Speeds up natural HP healing."]),
    74: ("SAVE_PP", ["Moves sometimes use no PP."]),
    76: ("TOUGH", ["Reduces damage, as extra", "maximum HP would."]),
    79: ("EXP", ["Earns bonus Exp. Points."]),
    82: ("SAVE_PP", ["Moves sometimes use no PP."]),
    83: ("NO_THROWN", ["Protects from thrown items."]),
    86: ("TREASURE", ["Defeated foes drop items more often."]),
    87: ("DRAIN", ["HP-draining moves restore more HP."]),
    95: ("FIND_STAIRS", ["Shows the stairs on the map."]),
    114: ("ABSORB_FIRE", ["Absorbs Fire-type moves to", "restore HP."]),
    115: ("ABSORB_WATER", ["Absorbs Water-type moves to", "restore HP."]),
    116: ("ABSORB_GRASS", ["Absorbs Grass-type moves to", "restore HP."]),
    117: ("ABSORB_ELECTRIC", ["Absorbs Electric-type moves to", "restore HP."]),
    119: ("ABSORB_FIGHTING", ["Absorbs Fighting-type moves to", "restore HP."]),
    120: ("ABSORB_GROUND", ["Absorbs Ground-type moves to", "restore HP."]),
    122: ("ABSORB_PSYCHIC", ["Absorbs Psychic-type moves to", "restore HP."]),
}
# boost index -> stats raised (attack, defense, sp. attack, sp. defense)
STAT_WORDS = ["Attack", "Defense", "Sp. Atk", "Sp. Def"]


def clean(text):
    return re.sub(r"\[[^\]]*\]", "", text)


def main():
    rom = NintendoDSRom.fromFile(sys.argv[1])
    cfg = get_ppmdu_config_for_rom(rom)
    special = FileType.ITEM_SP.deserialize(rom.getFileByName("BALANCE/item_s_p.bin")).item_list
    strings = FileType.STR.deserialize(rom.getFileByName("MESSAGE/text_e.str")).strings
    blocks = {b.name: b.begin for b in cfg.string_index_data.string_blocks.values()}
    boost_table = rom.arm9[ARM9_EFFECT_DATA - 60:ARM9_EFFECT_DATA]
    boosts = [tuple(boost_table[i:i + 4]) for i in range(0, 60, 4)]
    effect_data = rom.arm9[ARM9_EFFECT_DATA:ARM9_EFFECT_DATA + 1912]
    assert boosts[1] == (10, 7, 0, 0), "arm9 is not where expected"

    items = []
    for k in range(len(special)):
        eos_id = FIRST_EXCLUSIVE + k
        name = strings[blocks["Item Names"] + eos_id]
        desc = strings[blocks["Item Long Descriptions"] + eos_id]
        if name.startswith("[") or "team members:" not in desc:
            continue
        team_text = desc.split("team members:")[1].split("[C]")[0].split("Select detail")[0]
        members = re.findall(r"\[CS:K\]([^\[]+)\[CR\]", team_text)
        if "all evolutions" in team_text:
            members = EEVEELUTIONS
        if not set(members) & set(TEAM):
            continue
        items.append({
            "name": clean(name), "raw": desc, "family": tuple(members),
            "stars": desc.split("\n")[0].count("[M:S3]"),
            "effect": effect_data[2 * k], "boost": effect_data[2 * k + 1],
        })

    ids = {item["name"]: FIRST_ID + i for i, item in enumerate(items)}
    assert len(ids) == len(items)
    families = list(dict.fromkeys(item["family"] for item in items))

    for item in items:
        need = []
        if item["stars"] > 1:
            swap = item["raw"].split("[C]")[1].split("Select detail")[0]
            found = re.findall(r"\[(?:CS:Z|LS:\d+)\]([^\[]+)\[(?:CR|LE)\]", swap)
            need = [ids[n] for n in found if n != item["name"] and n in ids]
            assert len(need) in ((2,) if item["stars"] == 2 else (0, 2, 3)), (item["name"], found)
        item["need"] = need

    name_lines = ["@ Explorers of Sky's Exclusive Items (tools/make_sky_exclusive_items.py)", ""]
    desc_lines = list(name_lines)
    data_lines = ["/* Explorers of Sky's Exclusive Items (tools/make_sky_exclusive_items.py) */", ""]
    table = []
    for i, item in enumerate(items):
        label = "Excl%03d" % i
        enum, text = EFFECTS[item["effect"]]
        if enum == "STATS":
            raised = [STAT_WORDS[s] for s in range(4) if boosts[item["boost"]][s]]
            text = ["Slightly boosts " + " and ".join(raised) + "."]
        fam = item["family"]
        if fam == tuple(EEVEELUTIONS):
            who = "For Eevee and its evolutions."
        elif len(fam) == 3:
            who = "For %s, %s, %s." % fam
        else:
            who = "For %s." % " and ".join(fam)
        body = ["{color CYAN}Exclusive item{reset} (%d-star)." % item["stars"], who] + text
        body.append("Works while it's in the Toolbox.")
        name_lines += [".global ItemName%s" % label, "ItemName%s:" % label,
                       '.string "%s\\0"' % item["name"], ".align 2,0", ""]
        desc_lines += [".global ItemDescription%s" % label, "ItemDescription%s:" % label,
                       '.string "%s\\n\\0"' % "{NEW_LINE}".join(body), ".align 2,0", ""]
        stars = item["stars"]
        data_lines += [".4byte ItemName%s" % label, ".4byte %d" % (4000 * stars),
                       ".4byte %d" % (500 * stars), ".byte CATEGORY_OTHER", ".byte 10", ".2byte 0",
                       ".4byte ItemDescription%s" % label, ".byte 0, 0, 0", ".byte 0", ".2byte 0",
                       ".byte 237", ".byte 0, 0", ".byte 6", ".byte ITEM_ACTION_TYPE_MISC",
                       ".byte 0", ""]
        need = (item["need"] + [0, 0, 0])[:3]
        boost = item["boost"] if enum == "STATS" else 0
        table.append("    {%2d, EXCL_%s, %d, %d, {%d, %d, %d}}, /* %d %s */"
                     % (families.index(fam), enum, boost, stars, *need, FIRST_ID + i, item["name"]))

    enums = list(dict.fromkeys(e for e, _ in EFFECTS.values()))
    head = ["/* Generated by tools/make_sky_exclusive_items.py; do not edit. */"]
    consts = head + [
        "#ifndef GUARD_CONSTANTS_SKY_EXCLUSIVE_ITEMS_H",
        "#define GUARD_CONSTANTS_SKY_EXCLUSIVE_ITEMS_H", "",
        "#define ITEM_EXCL_FIRST %d" % FIRST_ID,
        "#define ITEM_EXCL_LAST %d" % (FIRST_ID + len(items) - 1),
        "#define NUM_EXCL_ITEMS (ITEM_EXCL_LAST - ITEM_EXCL_FIRST + 1)",
        "#define NUM_EXCL_FAMILIES %d" % len(families), "",
        "/* what an item does (#defines: assembly includes this header) */"
        ] + ["#define EXCL_%s %d" % (e, n) for n, e in enumerate(enums)] + ["", "#endif", ""]
    data = head + ["", "static const u8 sExclBoosts[][4] = {"]
    data += ["    {%d, %d, %d, %d}," % b for b in boosts] + ["};", ""]
    for i, fam in enumerate(families):
        data.append("static const u16 sExclFamily%d[] = {%s, MONSTER_NONE};"
                    % (i, ", ".join("MONSTER_" + m.upper() for m in fam)))
    data += ["", "static const u16 *const sExclFamilies[NUM_EXCL_FAMILIES] = {"]
    data += ["    sExclFamily%d," % i for i in range(len(families))] + ["};", ""]
    data += ["static const struct SkyExclusiveItem sExclItems[NUM_EXCL_ITEMS] = {"] + table + ["};", ""]

    (ROOT / "include/constants/sky_exclusive_items.h").write_text("\n".join(consts))
    (ROOT / "src/data/sky_exclusive_items.h").write_text("\n".join(data))
    (ROOT / "data/item/item_data_sky_excl.inc").write_text("\n".join(data_lines))
    (ROOT / "data/item/item_names_sky_excl.s").write_text("\n".join(name_lines))
    (ROOT / "data/item/item_descriptions_sky_excl.s").write_text("\n".join(desc_lines))
    print(len(items), "items,", len(families), "families")
    print(collections.Counter(i["stars"] for i in items))


if __name__ == "__main__":
    main()
