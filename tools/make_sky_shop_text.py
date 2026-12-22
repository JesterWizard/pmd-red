#!/usr/bin/env python3
"""Explorers of Sky demake: EoS's lines for Treasure Town's Kecleon Market and
Kangaskhan Storage.

    tools/make_sky_shop_text.py EOS.nds [--out src/data/locale/sky_shops_usa.h]

Red's shops (src/kecleon_bros*.c, src/kangaskhan_storage*.c) keep their menus
and rules; in the sky build their awake lines become EoS's (MESSAGE/text_e.str,
NA): Kangaskhan 791-810, the green Kecleon (the item shop) 830-853, the purple
one (Kecleon Wares, Orbs and TMs) 854-877. Each of Red's lines has an EoS line
for the same moment; EoS's multi-item buy lines (836, 860) have no Red
equivalent and are left out. Red's asleep lines (Red's dream) stay.

EoS markup to Red's:
  [kind:] / [kind:0]                  {POKEMON_6} (the shop's species name)
  [string0]                           {COLOR GREEN}{MOVE_ITEM_0}{RESET}
  [CS:G][gold_left:0][CR][M:S0]       {COLOR CYAN}{VALUE_0}{RESET} {POKE}
  [K]                                 {WAIT_PRESS}
  [C] then a line break               {EXTRA_MSG} (a new box)
  [M:B6] (Y), [M:B7] (X)              Red's L/R multi-select ({L_BUTTON}/{R_BUTTON},
                                      no select-all); the buy line's hint is
                                      cut (Red buys one item at a time)
The text is re-wrapped by SkyWrapDialogueText (src/string_format.c).
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

# (Red macro, EoS text_e.str id, hint) - hint: None keeps the text, "cut" drops
# EoS's "(You can use [M:B6]...)" sentence, "lr" turns it into Red's L/R hint.
KANG = [
    ("KANG_AWAKE_WELCOME", 791, None),
    ("KANG_AWAKE_ANYTHING_ELSE", 792, None),
    ("KANG_AWAKE_BYE", 793, None),
    ("KANG_AWAKE_STORE_WHAT", 794, "lr"),
    ("KANG_AWAKE_STORE_MORE", 795, None),
    ("KANG_AWAKE_DEPOSIT_ONE_PROMPT", 796, None),
    ("KANG_AWAKE_DEPOSIT_MANY_PROMPT", 797, None),
    ("KANG_AWAKE_DEPOSIT_CONFIRMATION", 798, None),
    ("KANG_AWAKE_TAKE_WHAT", 799, "lr"),
    ("KANG_AWAKE_TAKE_MORE", 800, None),
    ("KANG_AWAKE_WITHDRAW_ONE_PROMPT", 801, None),
    ("KANG_AWAKE_WITHDRAW_MANY_PROMPT", 802, None),
    ("KANG_AWAKE_WITHDRAW_CONFIRMATION", 803, None),
    ("KANG_AWAKE_YOU_HAVE_NOTHING", 804, None),
    ("KANG_AWAKE_YOU_ARE_FULL", 805, None),
    ("KANG_AWAKE_STORAGE_HAS_NOTHING", 806, None),
    ("KANG_AWAKE_DEPOSIT_INVALID_ITEM", 807, None),
    ("KANG_AWAKE_DEPOSIT_TOO_MANY_OF_ITEM", 808, None),
    ("KANG_AWAKE_STORAGE_FULL", 809, None),
    ("KANG_AWAKE_HOW_IT_WORKS", 810, None),
]

# Red's DLG_00..22 -> EoS ids (the item shop, then Kecleon Wares)
KEC_ITEMS = [830, 831, 832, 833, 834, 835, 837, 838, 839, 840, 841, 842,
             843, 844, 845, 846, 847, 848, 849, 850, 851, 852, 853]
KEC_WARES = [854, 855, 856, 857, 858, 859, 861, 862, 863, 864, 865, 866,
             867, 868, 869, 870, 871, 872, 873, 874, 875, 876, 877]
BUY_PROMPTS = {3}   # DLG_03: "Feel free to examine my merchandise"
SELL_PROMPTS = {7, 8}

LR_BUTTONS = "{L_BUTTON}/{R_BUTTON}"

# Electivire Link Shop (EoS T01P01A enter06, from (8, 0)): Red's Gulpin Link Shop
# (src/gulpin_shop*.c) as Electivire's, his lines EoS's 1016-1039. Red's DLG_NN ->
# EoS ids (several joined into one box run); None keeps Red's line (03: nothing to
# link, 04: not linked, so no delink: EoS's menu greys these out instead).
LINK = {0: [1016], 1: [1016], 2: [1028], 5: [1029], 6: [1018], 7: [1039], 8: [1017], 9: [1021],
        10: [1022], 11: [1026], 12: [1024], 13: [1027], 14: [1025], 15: [1020], 16: [1019],
        17: [1032], 18: [1030], 19: [1033], 20: [1031], 21: [1034], 22: [1035], 23: [1036, 1037],
        24: [1038]}
LINK_COST = "150 {POKE}"      # Red's price (gulpin_shop_801FB50.c); EoS's [gold_left:0]


def convert_link(text: str, sid: int) -> str:
    """EoS's Link Shop markup to Red's Gulpin shop's: {POKEMON_0} the move remembered,
    {POKEMON_1} the move forgotten, {POKEMON_5} the Pokémon."""
    remember = "{COLOR CYAN}{POKEMON_0}{RESET}"
    forget = "{COLOR GREEN}{POKEMON_1}{RESET}"
    text = text.replace("[move:1]", remember)
    text = text.replace("[move:]", remember if sid == 1022 else forget)
    text = text.replace("[name:]", "{COLOR CYAN_M}{POKEMON_5}{RESET}")
    text = re.sub(r"\[se_play:0\]", "", text)
    text = text.replace("[CS:G][gold_left:0][CR][M:S0]", LINK_COST)
    text = re.sub(r"\[CS:M\](.*?)\[CR\]", r"{COLOR CYAN}\1{RESET}", text)
    for eos, red in (("[M:B6]", "{L_BUTTON}"), ("[M:B2]", "{A_BUTTON}"), ("[M:B7]", "{R_BUTTON}"),
                     ("[M:B8]", "{DPAD}")):
        text = text.replace(eos, red)
    return convert(text, None)


def load_strings(rom_path: str) -> list[str]:
    import ndspy.rom
    from skytemple_files.common.types.file_types import FileType

    rom = ndspy.rom.NintendoDSRom.fromFile(rom_path)
    return FileType.STR.deserialize(rom.getFileByName("MESSAGE/text_e.str")).strings


def convert(text: str, hint: str | None) -> str:
    # the "(You can use [M:B6] ...)" sentence, with the line break before it
    m = re.search(r"\s*\(You\s+can\s+use\s+\[M:B6\][^)]*\)", text)
    if m:
        if hint == "cut" or hint is None:
            text = text[:m.start()] + text[m.end():]
        elif hint == "lr":
            # EoS's sentence and breaks, Red's buttons; Red has no select-all
            text = re.sub(r",\s*or \[M:B7\] and \[M:B6\] to select everything", "", text)
            text = text.replace("[M:B6]", LR_BUTTONS)
    elif hint == "lr":
        raise SystemExit(f"no [M:B6] hint in: {text!r}")

    text = text.replace("[CS:G][gold_left:0][CR][M:S0]", "{COLOR CYAN}{VALUE_0}{RESET} {POKE}")
    text = re.sub(r"\[kind:0?\]", "{POKEMON_6}", text)
    text = text.replace("[string0]", "{COLOR GREEN}{MOVE_ITEM_0}{RESET}")
    text = re.sub(r"\[C\]\n?", "{EXTRA_MSG}", text)
    text = text.replace("[K]", "{WAIT_PRESS}")
    text = text.replace(" \n", "\n")
    left = re.findall(r"\[[^\]]*\]", text)
    if left:
        raise SystemExit(f"unconverted EoS markup {left} in: {text!r}")
    return text


def c_macro(name: str, text: str) -> str:
    def esc(s: str) -> str:
        return s.replace("\\", "\\\\").replace('"', '\\"')

    # one C string per line; a box break ({EXTRA_MSG}) ends a line too
    pieces = re.split(r"(?<=\n)|(?<=\{EXTRA_MSG\})", text)
    pieces = [p for p in pieces if p]
    body = " \\\n".join('    "' + esc(p).replace("\n", "\\n") + '"' for p in pieces)
    return f"#undef {name}\n#define {name} (_( \\\n{body}))\n"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("rom")
    ap.add_argument("--out", default="src/data/locale/sky_shops_usa.h")
    args = ap.parse_args()

    strings = load_strings(args.rom)
    out = [
        "/* Generated by tools/make_sky_shop_text.py from EoS's MESSAGE/text_e.str:",
        " * Explorers of Sky demake, Treasure Town's Kecleon Market (green brother:",
        " * the item shop, 830-853; purple brother: Kecleon Wares, 854-877) and",
        " * Kangaskhan Storage (791-810). Included after Red's lines in",
        " * src/common_strings.c; Red's asleep lines stay. Do not edit by hand. */",
        "#ifdef SKY_STORY",
        "",
    ]
    for name, sid, hint in KANG:
        out.append(c_macro(name, convert(strings[sid], hint)))
    for prefix, ids in (("KEC_ITEMS_AWAKE_DLG_", KEC_ITEMS), ("KEC_WARES_AWAKE_DLG_", KEC_WARES)):
        for i, sid in enumerate(ids):
            hint = "cut" if i in BUY_PROMPTS else ("lr" if i in SELL_PROMPTS else None)
            out.append(c_macro(f"{prefix}{i:02d}", convert(strings[sid], hint)))
    for i, sids in LINK.items():
        out.append(c_macro(f"GULP_AWAKE_DLG_{i:02d}",
                           "{EXTRA_MSG}".join(convert_link(strings[sid], sid) for sid in sids)))
    out.append("#endif /* SKY_STORY */\n")
    Path(args.out).write_text("\n".join(out), encoding="utf-8")
    print(f"wrote {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
