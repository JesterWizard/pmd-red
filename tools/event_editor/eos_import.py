#!/usr/bin/env python3
"""Translate an Explorers of Sky scene script to a .scene file (a draft to hand-tune).

    tools/event_editor/eos_import.py ROM SCRIPT/G01P01B/m02a0101 [more...] -o OUT.scene
    tools/event_editor/eos_import.py ROM m02a0101 m02a0105 -o OUT.scene      # found by name
    tools/event_editor/eos_import.py --exps m02a0101.exps --ssa m02a0101.json -o OUT.scene
    tools/event_editor/eos_import.py ROM m02a0101 --dump DIR                 # write the .exps and .json

Each EoS acting script (SCRIPT/<LEVEL>/<name>.ssb, decompiled to ExplorerScript
with skytemple-files, and its .ssa: who stands where) becomes one group of the
scene file: the actors and objects of each SSA layer at their positions (a
layer is a sector), the main routine (`def 0`) as the group's station script,
and one script for each actor and object. The ROM is only read.

How the EoS commands map (chapter 1's hand-made scenes are the reference; see
documentation/EventEditor.md, "Import from EoS"):

* The main routine runs in the station script. A command for an actor
  (`MovePositionOffset<actor X>(...)`) runs in X's script: the station sends
  it a cue (ALERT_CUE / AWAIT_CUE_COND), X runs the commands, and
  `WaitExecuteLives(X)` waits for X's "done" cue (X meets it with
  AWAIT_CUE_COND, so no cue is lost).
* Messages, portraits (FACE_POS -> PLACEMENT), text tags ([K] -> {WAIT_PRESS},
  [hero] -> {NAME_0}, ...), sounds (se_Play ids -> the Red ids that play that
  EoS SE, SE_SKY_*), music (BGM_* -> MUS_SKY_*), jingles (me_Play), fades,
  white-outs, camera, emotes (SetEffect), the common coroutines (jumps, look
  around, head shake...), layers (supervision_Acting -> SELECT_LIVES /
  SELECT_OBJECTS), second-screen pictures (back2_SetGround -> SKY_CUTAWAY),
  Lock / Unlock, labels, switch / if, menus.
* Anything else becomes a `# TODO eos: <the EoS line>` comment (and nothing
  runs for it): it is never dropped without a mark.

Names the drafts use that do not exist yet (the chapter-2 maps, actors, songs,
CGs, SEs) follow documentation/Features/SkyChapter2.md; `scenes.py check
--allow-unknown` checks such a file up to them and lists them.
"""
from __future__ import annotations

import argparse
import copy
import json
import math
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import exps as X  # noqa: E402
import scenes  # noqa: E402

ROOT = HERE.parents[1]

# ---------------------------------------------------------------- mappings

# EoS actor (SSA / script name without ACTOR_) -> (NPC define, lives kind)
ACTORS = {
    "NPC_PINPUKU": ("HAPPINY", "SKY_LIVES_HAPPINY"),
    "NPC_WATAKKO": ("JUMPLUFF", "SKY_LIVES_JUMPLUFF"),
    "NPC_DONMERU": ("NUMEL", "SKY_LIVES_NUMEL"),
    "NPC_DERIBAADO": ("DELIBIRD", "SKY_LIVES_DELIBIRD"),
    "NPC_FUWARAIDO": ("DRIFBLIM", "SKY_LIVES_DRIFBLIM"),
    "NPC_TAMATAMA": ("EXEGGCUTE", "SKY_LIVES_EXEGGCUTE"),
    "NPC_PERIPPAA1": ("PELIPPER", "SKY_LIVES_PELIPPER"),
    "NPC_SHEIMI1": ("SHEIMI", "SKY_LIVES_SHEIMI"),
    "NPC_SHEIMI2": ("SHEIMI", "SKY_LIVES_SHEIMI"),
    "NPC_SHEIMI3": ("SHEIMI", "SKY_LIVES_SHEIMI"),
    "NPC_SHEIMI4": ("SHEIMI", "SKY_LIVES_SHEIMI"),
    "NPC_SHEIMI5": ("SHEIMI", "SKY_LIVES_SHEIMI"),
    "PLAYER": ("PLAYER", "0"),
    "ATTENDANT1": ("PARTNER", "34"),
    "NPC_ZUBATTO": ("ZUBAT", "SKY_LIVES_ZUBAT"),
    "NPC_SHEIMI_FC": ("SHEIMI", "SKY_LIVES_SHEIMI_FC"),
    "NPC_DOGAASU": ("KOFFING", "SKY_LIVES_KOFFING"),
    "NPC_PUKURIN": ("WIGGLYTUFF", "SKY_LIVES_WIGGLYTUFF"),
    "NPC_DIGUDA": ("DIGLETT", "SKY_LIVES_DIGLETT"),
    # chapter 2 (SkyChapter2.md, naming contract)
    "NPC_PERAPPU": ("CHATOT", "SKY_LIVES_CHATOT"),
    "NPC_DOGOOMU": ("LOUDRED", "SKY_LIVES_LOUDRED"),
    "NPC_DAGUTORIO": ("DUGTRIO", "SKY_LIVES_DUGTRIO"),
    "NPC_KIMAWARI": ("SUNFLORA", "SKY_LIVES_SUNFLORA"),
    "NPC_BIPPA": ("BIDOOF", "SKY_LIVES_BIDOOF"),
    "NPC_CHIRIIN": ("CHIMECHO", "SKY_LIVES_CHIMECHO"),
    "NPC_HEIGANI": ("CORPHISH", "SKY_LIVES_CORPHISH"),
    "NPC_GUREGGURU": ("CROAGUNK", "SKY_LIVES_CROAGUNK"),
    "NPC_BANEBUU": ("SPOINK", "SKY_LIVES_SPOINK"),
    "NPC_KEMUSSO": ("WURMPLE", "SKY_LIVES_WURMPLE"),
    "NPC_OOSUBAME": ("SWELLOW", "SKY_LIVES_SWELLOW"),
    "NPC_POPPO": ("PIDGEY", "SKY_LIVES_PIDGEY"),
    "NPC_REDIBA": ("LEDYBA", "SKY_LIVES_LEDYBA"),
    "NPC_TANEBOO": ("SEEDOT", "SKY_LIVES_SEEDOT"),
    # chapter 3 (SkyChapter3.md, "Sprites")
    "NPC_MARIRU": ("MARILL", "SKY_LIVES_MARILL"),
    "NPC_RURIRI": ("AZURILL", "SKY_LIVES_AZURILL"),
    "NPC_SURIIPU": ("DROWZEE", "SKY_LIVES_DROWZEE"),
    "NPC_KAKUREON1": ("KECLEON", "SKY_LIVES_KECLEON"),
    "NPC_TEST001": ("KECLEON", "SKY_LIVES_KECLEON"),  # m03d0312's stand-in for KAKUREON1 (ENT_STAND_INS)
    "NPC_KAKUREON2": ("KECLEON_PURPLE", "SKY_LIVES_KECLEON_PURPLE"),
    "NPC_BIIDARU": ("BIBAREL", "SKY_LIVES_BIBAREL"),
    "NPC_BIPPA_BRO": ("BIDOOF_BRO", "SKY_LIVES_BIDOOF"),
    "NPC_BIPPA_SIS": ("BIDOOF_SIS", "SKY_LIVES_BIDOOF"),
    "NPC_JIBAKOIRU": ("MAGNEZONE", "SKY_LIVES_MAGNEZONE"),
    "NPC_KOIRU": ("MAGNEMITE", "SKY_LIVES_MAGNEMITE"),
    "NPC_KOIRU2": ("MAGNEMITE2", "SKY_LIVES_MAGNEMITE2"),
    "NPC_JUPUTORU": ("GROVYLE", "SKY_LIVES_GROVYLE"),
    "NPC_YOMAWARU": ("DUSKULL", "SKY_LIVES_DUSKULL"),
    "NPC_GARUURA": ("KANGASKHAN", "SKY_LIVES_KANGASKHAN"),
    "NPC_GARAGARA": ("MAROWAK", "SKY_LIVES_MAROWAK"),
    "NPC_RINGUMA": ("URSARING", "SKY_LIVES_URSARING"),
    "NPC_RINGUMA2": ("URSARING", "SKY_LIVES_URSARING2"),
    "NPC_HIMEGUMA": ("TEDDIURSA", "SKY_LIVES_TEDDIURSA"),
    "NPC_YARUKIMONO": ("VIGOROTH", "SKY_LIVES_VIGOROTH"),
    "NPC_KAGEBOUZU": ("SHUPPET", "SKY_LIVES_SHUPPET"),
    "NPC_YAMIKARASU": ("MURKROW", "SKY_LIVES_MURKROW"),
    "NPC_TOGEPII": ("TOGEPI", "SKY_LIVES_TOGEPI"),
    "NPC_NYOROTONO": ("POLITOED", "SKY_LIVES_POLITOED"),
    "NPC_POCHIENA_A": ("POOCHYENA_A", "SKY_LIVES_POOCHYENA"),
    "NPC_POCHIENA_B": ("POOCHYENA_B", "SKY_LIVES_POOCHYENA"),
    "NPC_POCHIENA_C": ("POOCHYENA_C", "SKY_LIVES_POOCHYENA"),
    "NPC_PATCHIIRU": ("SPINDA", "SKY_LIVES_SPINDA"),
    # chapter 4's townsfolk (um04 stations; SkyChapter4.md, "Free roam")
    "NPC_MANYUURA": ("WEAVILE", "SKY_LIVES_WEAVILE"),
    "NPC_AABOKKU": ("ARBOK", "SKY_LIVES_ARBOK"),
    "NPC_DORAPION": ("DRAPION", "SKY_LIVES_DRAPION"),
    "NPC_SOONANO": ("WYNAUT", "SKY_LIVES_WYNAUT"),
    "NPC_SOONANSU": ("WOBBUFFET", "SKY_LIVES_WOBBUFFET"),
    # chapter 5 (SkyChapter5.md)
    "NPC_MADATSUBOMI": ("BELLSPROUT", "SKY_LIVES_BELLSPROUT"),
    "NPC_MANKII": ("MANKEY", "SKY_LIVES_MANKEY"),
    "NPC_OKORIZARU": ("PRIMEAPE", "SKY_LIVES_PRIMEAPE"),
    "NPC_PONIITA": ("PONYTA", "SKY_LIVES_PONYTA"),
    "NPC_SANDOPAN": ("SANDSLASH", "SKY_LIVES_SANDSLASH"),
    "NPC_SUTORAIKU": ("SCYTHER", "SKY_LIVES_SCYTHER"),
    "NPC_YADON": ("SLOWPOKE", "SKY_LIVES_SLOWPOKE"),
    "NPC_NAMAKERO": ("SLAKOTH", "SKY_LIVES_SLAKOTH"),
    "NPC_KOOTASU": ("TORKOAL", "SKY_LIVES_TORKOAL"),
    "NPC_RAPURASU": ("LAPRAS", "SKY_LIVES_LAPRAS"),
    "NPC_KABUTOPUSU": ("KABUTOPS", "SKY_LIVES_KABUTOPS"),
    "NPC_OMUSUTAA": ("OMASTAR1", "SKY_LIVES_OMASTAR1"),
    "NPC_OMUSUTAA2": ("OMASTAR2", "SKY_LIVES_OMASTAR2"),
    "NPC_ZANGUUSU": ("ZANGOOSE", "SKY_LIVES_ZANGOOSE"),
    "NPC_BAKUUDA": ("CAMERUPT", "SKY_LIVES_CAMERUPT"),
    "NPC_EREKIBURU": ("ELECTIVIRE", "SKY_LIVES_ELECTIVIRE"),
    "NPC_ERUREIDO": ("GALLADE", "SKY_LIVES_GALLADE"),
    "NPC_DARK_PUKURIN": ("WIGGLYTUFF", "SKY_LIVES_WIGGLYTUFF_ANGRY"),
    "NPC_SUKATANKU": ("SKUNTANK", "SKY_LIVES_SKUNTANK"),
    "NPC_BARIYAADO": ("MR_MIME", "SKY_LIVES_MR_MIME"),
    # the Miracle Sea arc (manaphy/scenes.py)
    "NPC_MANAFI": ("MANAFI", "SKY_LIVES_MANAFI"),
    "ATTENDANT2": ("MANAFI2", "SKY_LIVES_MANAFI"),   # Manaphy walking with the team
    # the Aegis Cave arc (aegis/scenes.py): Team Charm, the Regis, Bronzong
    "NPC_SAANAITO": ("SAANAITO", "SKY_LIVES_GARDEVOIR"),
    "NPC_MIMIROPPU": ("MIMIROPPU", "SKY_LIVES_LOPUNNY"),
    "NPC_CHAAREMU": ("CHAAREMU", "SKY_LIVES_MEDICHAM"),
    "NPC_REJIAISU": ("REJIAISU", "SKY_LIVES_REGICE"),
    "NPC_REJIROKKU": ("REJIROKKU", "SKY_LIVES_REGIROCK"),
    "NPC_REJISUCHIRU": ("REJISUCHIRU", "SKY_LIVES_REGISTEEL"),
    "NPC_REJIGIGASU": ("REJIGIGASU", "SKY_LIVES_REGIGIGAS"),
    "OBJ_IMAGE_REJIGIGASU": ("OBJ_IMAGE_REJIGIGASU", "SKY_LIVES_REGIGIGAS_STATUE"),
    "NPC_DOOTAKUN": ("DOOTAKUN", "SKY_LIVES_BRONZONG"),
    "OBJ_IMAGE_DOOTAKUN": ("OBJ_IMAGE_DOOTAKUN", "SKY_LIVES_BRONZONG_STATUE"),
    "NPC_DOOTAKUN2": ("DOOTAKUN2", "SKY_LIVES_BRONZONG2"),
    "OBJ_IMAGE_DOOTAKUN2": ("OBJ_IMAGE_DOOTAKUN2", "SKY_LIVES_BRONZONG2_STATUE"),
    "NPC_DOOTAKUN1": ("DOOTAKUN1", "SKY_LIVES_BRONZONG"),
    "NPC_DOOTAKUN3": ("DOOTAKUN3", "SKY_LIVES_BRONZONG3"),
    "NPC_DOOTAKUN4": ("DOOTAKUN4", "SKY_LIVES_BRONZONG4"),
    "NPC_SAWAMURAA1": ("SAWAMURAA1", "SKY_LIVES_HITMONLEE"),
    "NPC_SAWAMURAA2": ("SAWAMURAA2", "SKY_LIVES_HITMONLEE2"),
    "NPC_SAWAMURAA3": ("SAWAMURAA3", "SKY_LIVES_HITMONLEE3"),
    "NPC_SAWAMURAA4": ("SAWAMURAA4", "SKY_LIVES_HITMONLEE4"),
    "NPC_SAWAMURAA": ("SAWAMURAA", "SKY_LIVES_HITMONLEE"),
    "OBJ_IMAGE_DOOTAKUN1": ("OBJ_IMAGE_DOOTAKUN1", "SKY_LIVES_BRONZONG_STATUE"),
    "OBJ_IMAGE_DOOTAKUN3": ("OBJ_IMAGE_DOOTAKUN3", "SKY_LIVES_BRONZONG3_STATUE"),
    "OBJ_IMAGE_DOOTAKUN4": ("OBJ_IMAGE_DOOTAKUN4", "SKY_LIVES_BRONZONG4_STATUE"),
    "OBJ_IMAGE_SAWAMURAA1": ("OBJ_IMAGE_SAWAMURAA1", "SKY_LIVES_HITMONLEE_STATUE"),
    "OBJ_IMAGE_SAWAMURAA2": ("OBJ_IMAGE_SAWAMURAA2", "SKY_LIVES_HITMONLEE2_STATUE"),
    "OBJ_IMAGE_SAWAMURAA3": ("OBJ_IMAGE_SAWAMURAA3", "SKY_LIVES_HITMONLEE3_STATUE"),
    "OBJ_IMAGE_SAWAMURAA4": ("OBJ_IMAGE_SAWAMURAA4", "SKY_LIVES_HITMONLEE4_STATUE"),
    "OBJ_IMAGE_SAWAMURAA": ("OBJ_IMAGE_SAWAMURAA", "SKY_LIVES_HITMONLEE_STATUE"),
    "NPC_GYARADOSU": ("GYARADOSU", "SKY_LIVES_GYARADOSU"),
    "NPC_TODOZERUGA": ("TODOZERUGA", "SKY_LIVES_TODOZERUGA"),
    "NPC_FIONE1": ("FIONE1", "SKY_LIVES_PHIONE"),
    "NPC_FIONE2": ("FIONE2", "SKY_LIVES_PHIONE2"),
    "NPC_FIONE3": ("FIONE3", "SKY_LIVES_PHIONE3"),
    "NPC_FIONE4": ("FIONE4", "SKY_LIVES_PHIONE4"),
    "NPC_FIONE5": ("FIONE5", "SKY_LIVES_PHIONE5"),
    "NPC_FIONE6": ("FIONE6", "SKY_LIVES_PHIONE6"),
    "NPC_FIONE7": ("FIONE7", "SKY_LIVES_PHIONE7"),
    "NPC_FIONE8": ("FIONE8", "SKY_LIVES_PHIONE8"),
    "NPC_OKUTAN": ("OCTILLERY", "SKY_LIVES_OCTILLERY"),
    "NPC_PACHIRISU": ("PACHIRISU", "SKY_LIVES_PACHIRISU"),
    "NPC_HERAKUROSU": ("HERACROSS", "SKY_LIVES_HERACROSS"),
    "NPC_JIGUZAGUMA": ("ZIGZAGOON", "SKY_LIVES_ZIGZAGOON"),
    # chapter 9
    "NPC_GURAADON": ("GROUDON", "SKY_LIVES_GROUDON"),
    "NPC_YUKUSHII": ("UXIE", "SKY_LIVES_UXIE"),
    "NPC_BARUBIITO1": ("VOLBEAT1", "SKY_LIVES_VOLBEAT1"),
    "NPC_BARUBIITO2": ("VOLBEAT2", "SKY_LIVES_VOLBEAT2"),
    "NPC_BARUBIITO3": ("VOLBEAT3", "SKY_LIVES_VOLBEAT3"),
    "NPC_BARUBIITO4": ("VOLBEAT4", "SKY_LIVES_VOLBEAT4"),
    "NPC_IRUMIIZE1": ("ILLUMISE1", "SKY_LIVES_ILLUMISE1"),
    "NPC_IRUMIIZE2": ("ILLUMISE2", "SKY_LIVES_ILLUMISE2"),
    "NPC_IRUMIIZE3": ("ILLUMISE3", "SKY_LIVES_ILLUMISE3"),
    "NPC_IRUMIIZE4": ("ILLUMISE4", "SKY_LIVES_ILLUMISE4"),
    # chapter 10
    "NPC_YONOWAARU": ("DUSKNOIR", "SKY_LIVES_DUSKNOIR"),
    "NPC_NYUURA": ("SNEASEL", "SKY_LIVES_SNEASEL"),
    # chapter 10b
    "NPC_RAIBORUTO": ("MANECTRIC", "SKY_LIVES_MANECTRIC"),
    "NPC_RAKURAI": ("ELECTRIKE1", "SKY_LIVES_ELECTRIKE1"),
    "NPC_RAKURAI2": ("ELECTRIKE2", "SKY_LIVES_ELECTRIKE2"),
    "NPC_RAKURAI3": ("ELECTRIKE3", "SKY_LIVES_ELECTRIKE3"),
    "NPC_RAKURAI4": ("ELECTRIKE4", "SKY_LIVES_ELECTRIKE4"),
    "NPC_RAKURAI5": ("ELECTRIKE5", "SKY_LIVES_ELECTRIKE5"),
    "NPC_RAKURAI6": ("ELECTRIKE6", "SKY_LIVES_ELECTRIKE6"),
    "NPC_RAKURAI7": ("ELECTRIKE7", "SKY_LIVES_ELECTRIKE7"),
    "NPC_RAKURAI8": ("ELECTRIKE8", "SKY_LIVES_ELECTRIKE8"),
    "NPC_EMURITTO": ("MESPRIT", "SKY_LIVES_MESPRIT"),
    "NPC_AGUNOMU": ("AZELF", "SKY_LIVES_AZELF"),
    # chapter 13 (SkyChapter13.md): Dusknoir's Sableye
    "NPC_YAMIRAMI1": ("SABLEYE1", "SKY_LIVES_SABLEYE1"),
    "NPC_YAMIRAMI2": ("SABLEYE2", "SKY_LIVES_SABLEYE2"),
    "NPC_YAMIRAMI3": ("SABLEYE3", "SKY_LIVES_SABLEYE3"),
    # chapter 14 (SkyChapter14.md): the stockade's six (EoS's first has no number)
    "NPC_YAMIRAMI": ("SABLEYE1", "SKY_LIVES_SABLEYE1"),
    "NPC_YAMIRAMI4": ("SABLEYE4", "SKY_LIVES_SABLEYE4"),
    "NPC_YAMIRAMI5": ("SABLEYE5", "SKY_LIVES_SABLEYE5"),
    "NPC_YAMIRAMI6": ("SABLEYE6", "SKY_LIVES_SABLEYE6"),
    "NPC_MIKARUGE": ("SPIRITOMB", "SKY_LIVES_SPIRITOMB"),
    # chapter 15 (SkyChapter15.md)
    "NPC_SEREBII": ("CELEBI", "SKY_LIVES_CELEBI"),
    # Treasure Town's Chansey Day Care and Xatu Appraisal (T01P01A / T01P02A layer 99, from (12, 0))
    "NPC_RAKKII": ("CHANSEY", "SKY_LIVES_CHANSEY"),
    "NPC_NEITYIO": ("XATU", "SKY_LIVES_XATU"),
}

# EoS object (SSA object name) -> object kind
OBJECTS = {
    "g01p01a1": "SKY_OBJ_RELIC_FRAGMENT",
    "t01p01a1": "SKY_OBJ_TOTEM_POLE_1",
    "t01p01a3": "SKY_OBJ_TOTEM_POLE_2",
    # chapter 3 (SkyChapter3.md, "Sprites")
    "g01p03a1": "SKY_OBJ_OUTLAW_BOARD_PANEL",
    "p03p02a1": "SKY_OBJ_APPLE",
    "t01p01a2": "SKY_OBJ_TOTEM_POLE_3",
    "t01p01a4": "SKY_OBJ_TOTEM_POLE_4",
    "t01p04a1": "SKY_OBJ_DOJO_WARP",
    "v03p03a1": "SKY_OBJ_BOARD_PANEL_BACK",
    "v03p03a2": "SKY_OBJ_DUGTRIO_HOLE",
    "v03p06a1": "SKY_OBJ_TIME_GEAR",
    "v03p06a2": "SKY_OBJ_TIME_GEAR_GLOW",
    "v03p11a1": "SKY_OBJ_CRUMBLING_ROCK",
    "d04p11a1": "SKY_OBJ_SPLASH", "v05p02a1": "SKY_OBJ_LEAF", "v05p03a1": "SKY_OBJ_GEYSER",
    "d05p31a1": "SKY_OBJ_APPLE_TREE",
    # chapter 8 (SkyChapter8.md)
    "d08p11a1": "SKY_OBJ_CAMP_SPARKLE", "p03p01a1": "SKY_OBJ_RUNE_STONE", "p03p02a2": "SKY_OBJ_RUNE_STONE_STILL", "h01p99d1": "SKY_OBJ_SHARPEDO_BOULDER",
    # chapter 2 (SkyChapter2.md, Sprites: Objects)
    "g01p01a3": "SKY_OBJ_GUILD_GATE",
    "g01p05a1": "SKY_OBJ_EXPLORATION_KIT",
    "g01p06b1": "SKY_OBJ_DINNER",
    "d02p31a1": "SKY_OBJ_PEARL",
    "v10p01c1": "SKY_OBJ_LAKE_LIGHT_1",
    "v10p01c2": "SKY_OBJ_LAKE_LIGHT_2",
    "v10p01c3": "SKY_OBJ_LAKE_LIGHT_3",
    "v10p03c1": "SKY_OBJ_LAKE_WATER",
    "g01p03a2": "SKY_OBJ_SKULL_GAS",
    "d09p11a2": "SKY_OBJ_STEAM_2",
    "d09p11a3": "SKY_OBJ_STEAM_3",
    "d12p41a1": "SKY_OBJ_AMP_SPARKS",
    "d12p41a2": "SKY_OBJ_AMP_TIME_GEAR",
    "g01p01a2": "SKY_OBJ_LETTER",
    "d16p31a2": "SKY_OBJ_CRYSTAL_BLUE",
    "d16p31a3": "SKY_OBJ_CRYSTAL_PURPLE",
    "d16p31a4": "SKY_OBJ_CRYSTAL_RED",
    "d16p31a5": "SKY_OBJ_CRYSTAL_ORANGE",
    "d16p31a6": "SKY_OBJ_CRYSTAL_YELLOW",
    "d16p31a7": "SKY_OBJ_CRYSTAL_GREEN",
    "d16p31a8": "SKY_OBJ_CRYSTAL_GLOW",
    "d16p31a9": "SKY_OBJ_CRYSTAL_WAY",
    "v15p01a1": "SKY_OBJ_CRYSTAL_VIEW_1",
    "v15p01a2": "SKY_OBJ_CRYSTAL_VIEW_2",
    "v15p01a3": "SKY_OBJ_CRYSTAL_VIEW_3",
    "v15p01a4": "SKY_OBJ_CRYSTAL_VIEW_4",
    "s14p01a1": "SKY_OBJ_S14P01A1",
    "s14p01a2": "SKY_OBJ_S14P01A2",
    "s14p01a3": "SKY_OBJ_S14P01A3",
    "s14p01a4": "SKY_OBJ_S14P01A4",
    "g01p10a1": "SKY_OBJ_BIDOOF_DIARY",
    "g01p09a1": "SKY_OBJ_SUNFLORA_DIARY",
    "t01p01a5": "SKY_OBJ_DIMENSION_HOLE",
    "p05p01a1": "SKY_OBJ_PRIMAL_DIALGA",
    "p05p03a1": "SKY_OBJ_STOCKADE_ROPES",
    "p05p03a2": "SKY_OBJ_STOCKADE_SLASH",
    "d21p41a1": "SKY_OBJ_SPIRIT_SWIRL",
    "d21p41a2": "SKY_OBJ_ODD_KEYSTONE",
    "p09p01a1": "SKY_OBJ_PASSAGE_OF_TIME",
    "p09p01a2": "SKY_OBJ_CELEBI_LIGHT",
    "v19p02a1": "SKY_OBJ_DIALGA_SHADOW",
    "v19p05a1": "SKY_OBJ_DIALGA_CHARGE",
    "p26p01a1": "SKY_OBJ_P26P01A1",
    "p26p01a2": "SKY_OBJ_P26P01A2",
    "p26p01a3": "SKY_OBJ_P26P01A3",
    "p20p01a2": "SKY_OBJ_P20P01A2",
    "h02p99c1": "SKY_OBJ_H02P99C1",
    "h02p99c2": "SKY_OBJ_H02P99C2",
    "v21p02a1": "SKY_OBJ_V21P02A1",
    "v22p01a1": "SKY_OBJ_V22P01A1",
    "v22p02a1": "SKY_OBJ_V22P02A1",
    "v22p02a2": "SKY_OBJ_V22P02A2",
    "v22p03a1": "SKY_OBJ_V22P03A1",
    "v22p03a2": "SKY_OBJ_V22P03A2",
    "p11p01a2": "SKY_OBJ_P11P01A2",
    "p11p01a3": "SKY_OBJ_P11P01A3",
    "v23p04a1": "SKY_OBJ_V23P04A1",
    "v23p04a2": "SKY_OBJ_V23P04A2",
    "v24p01a1": "SKY_OBJ_V24P01A1",
    "v24p01a2": "SKY_OBJ_V24P01A2",
    "v24p01a3": "SKY_OBJ_V24P01A3",
    "v24p02a1": "SKY_OBJ_V24P02A1",
    "v24p02a2": "SKY_OBJ_V24P02A2",
    "v24p03a1": "SKY_OBJ_V24P03A1",
    "v24p03a2": "SKY_OBJ_V24P03A2",
    "v24p03a3": "SKY_OBJ_V24P03A3",
    "v24p04a1": "SKY_OBJ_V24P04A1",
    "v24p04a3": "SKY_OBJ_V24P04A3",
    "v24p05a1": "SKY_OBJ_V24P05A1",
    "v24p05a2": "SKY_OBJ_V24P05A2",
    "v24p05a3": "SKY_OBJ_V24P05A3",
    "v24p05a4": "SKY_OBJ_V24P05A4",
    "v24p05a5": "SKY_OBJ_V24P05A5",
    "v24p06a1": "SKY_OBJ_V24P06A1",
    "d28p32a1": "SKY_OBJ_D28P32A1",
    "d28p33a4": "SKY_OBJ_D28P33A4",
    "d28p33a5": "SKY_OBJ_D28P33A5",
    "d30p33a4": "SKY_OBJ_D30P33A4",
    "d28p33a2": "SKY_OBJ_D28P33A2",
    "d28p33a3": "SKY_OBJ_D28P33A3",
    "d28p33a6": "SKY_OBJ_D28P33A6",
    "d28p33a7": "SKY_OBJ_D28P33A7",
    "d28p33a8": "SKY_OBJ_D28P33A8",
    "d28p34a1": "SKY_OBJ_D28P34A1",
    "d28p34a2": "SKY_OBJ_D28P34A2",
    "d28p34a3": "SKY_OBJ_D28P34A3",
    "p12p01a1": "SKY_OBJ_P12P01A1",
    "v25p03a1": "SKY_OBJ_V25P03A1",
    "d01p11b2": "SKY_OBJ_D01P11B2",
    "d01p11b3": "SKY_OBJ_D01P11B3",
    "d30p33a5": "SKY_OBJ_D30P33A5",
    "v25p04a1": "SKY_OBJ_V25P04A1",
    "v25p04a2": "SKY_OBJ_V25P04A2",
    "v26p04a1": "SKY_OBJ_V26P04A1",
    "v26p04a2": "SKY_OBJ_V26P04A2",
    "v26p05a1": "SKY_OBJ_V26P05A1",
    "v26p07a1": "SKY_OBJ_V26P07A1",
    "v26p10a1": "SKY_OBJ_V26P10A1",
    "d31p31a1": "SKY_OBJ_D31P31A1",
    "p14p01a1": "SKY_OBJ_P14P01A1",
    "h02p99a1": "SKY_OBJ_H02P99A1",
    "d73p28a1": "SKY_OBJ_PEAK_PROP_1",
    "d73p28a2": "SKY_OBJ_PEAK_PROP_2",
    "d73p28a3": "SKY_OBJ_PEAK_PROP_3",
    "d73p28a6": "SKY_OBJ_PEAK_PROP_4",
    "d73p28a7": "SKY_OBJ_PEAK_PROP_5",
    "d73p28a8": "SKY_OBJ_PEAK_PROP_6",
    "d73p28a9": "SKY_OBJ_PEAK_PROP_7",
    "p19p02a1": "SKY_OBJ_PEAK_CAMPFIRE",
    "d79p41a1": "SKY_OBJ_ICE_BLOCK",
    "d34p41a1": "SKY_OBJ_SEA_EGG",
    "d32p14a1": "SKY_OBJ_AEGIS_EXIT",
    "d32p44a1": "SKY_OBJ_AEGIS_MARK_1",
    "d32p44a2": "SKY_OBJ_AEGIS_MARK_2",
    "d32p44a3": "SKY_OBJ_AEGIS_MARK_3",
    "d32p44a4": "SKY_OBJ_AEGIS_MARK_4",
    "d32p44a5": "SKY_OBJ_AEGIS_MARK_5",
    "d32p11a1": "SKY_OBJ_AEGIS_STAIRS",
}

# script actor -> the SSA actor standing in for it (m03d0312 places NPC_TEST001 for Kecleon)
ENT_STAND_INS = {"NPC_KAKUREON1": "NPC_TEST001"}

# EoS level -> GBA map id (chapter 1's maps; chapter 2's from the naming contract)
LEVELS = {
    "V01P07B": "SKY_STORM_WAVES", "V01P01A": "SKY_STORM_SEA", "D01P11A": "SKY_BEACH_DAY",
    "G01P01B2": "SKY_GUILD_DUSK", "V01P04B": "SKY_KRABBY_BUBBLES", "V01P05B": "SKY_KRABBY_SUNSET",
    "D01P11B": "SKY_BEACH_DUSK", "D01P41A": "SKY_BEACH_CAVE_PIT",
    "G01P01B": "SKY_GUILD_ENTRANCE", "G01P02A": "SKY_GUILD_1F", "G01P03A": "SKY_GUILD_B1F",
    "G01P04A": "SKY_GUILD_B2F", "G01P04A2": "SKY_GUILD_B2F_DOOR", "G01P04C": "SKY_GUILD_B2F_NIGHT",
    "G01P05A": "SKY_GUILD_WIGGLYTUFF", "G01P05C": "SKY_GUILD_WIGGLYTUFF_NIGHT",
    "G01P06B": "SKY_GUILD_MESS_HALL", "G01P07A": "SKY_GUILD_CREW_ROOM", "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT",
    "D02P11A": "SKY_DRENCHED_BLUFF_ENTRANCE", "D02P31A": "SKY_DRENCHED_BLUFF_END",
    # main-screen pictures EoS plays as maps, with actors or text over them
    "V02P03A": "SKY_SENTRY_POST", "V02P08A": "SKY_KIT_OPEN",
}
# chapter 2's scenes are on gs180 (SkyChapter2.md, station gs180): g01p01b2 (chapter 1's
# MAP_SKY_GUILD_DUSK, gs178) is MAP_SKY_GUILD_DUSK2 there, the same files on gs180
LEVELS_CH2 = {"G01P01B2": "SKY_GUILD_DUSK2"}
# chapter 3 (SkyChapter3.md, "Maps and CGs"): its own maps, on gs181
LEVELS.update({
    "T01P01A": "SKY_TREASURE_TOWN_SQUARE", "T01P02A": "SKY_TREASURE_TOWN_WEST", "P01P01A": "SKY_CROSSROADS",
    "P01P02A": "SKY_BEACH_PATH", "G01P01A": "SKY_GUILD_ENTRANCE_DAY", "D03P11A": "SKY_MT_BRISTLE_ENTRANCE",
    "D03P41A": "SKY_MT_BRISTLE_PEAK", "P15P01A": "SKY_BIDOOF_HOME", "V03P03A": "SKY_DUGTRIO_TUNNEL",
    "V03P05C": "SKY_STORM_CLOUDS", "V03P06A": "SKY_TIME_GEAR_FOREST", "V03P07A": "SKY_TIME_GEAR_LAKE",
    "V03P08A": "SKY_TIME_GEAR_VOLCANO", "V03P09A": "SKY_TIME_FLOW", "V03P11A": "SKY_GROVYLE_RUN",
    "V03P12A": "SKY_GROVYLE_CLOSEUP",
})
# chapter 3's scenes are on gs181 (SkyChapter3.md, "What plays"): SELECT_MAP also picks
# the station file, so the guild's maps (gs180) are the same files under map ids of
# their own that run gs181
# chapter 4 (SkyChapter4.md): its scenes are on gs182, the guild's maps under map ids of
# their own that run gs182
LEVELS.update({"V04P01A": "SKY_GUILD_CROSS_SECTION"})
LEVELS_CH4 = {"G01P04A": "SKY_GUILD_B2F_CH4", "G01P01B2": "SKY_GUILD_DUSK_CH4", "G01P06B": "SKY_GUILD_MESS_HALL_CH4",
              "G01P07A": "SKY_GUILD_CREW_ROOM_CH4", "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH4"}
# chapter 5 (SkyChapter5.md): its scenes are on gs184 (Red's Sinister Woods entrance
# slot), its own maps and the guild's / Treasure Town's under map ids of their own
LEVELS.update({"D04P11A": "SKY_WATERFALL", "D04P12A": "SKY_WATERFALL_CAVE", "D04P31A": "SKY_WATERFALL_CAVE_DEPTHS",
               "P02P01A": "SKY_HOT_SPRING", "V05P01A": "SKY_WATERFALL_VISION", "V05P02A": "SKY_WATERFALL_VISION_2",
               "V05P03A": "SKY_HOT_SPRING_SKY"})
LEVELS_CH5 = {"G01P04A": "SKY_GUILD_B2F_CH5", "G01P07A": "SKY_GUILD_CREW_ROOM_CH5",
              "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH5", "G01P05C": "SKY_GUILD_WIGGLYTUFF_NIGHT_CH5",
              "T01P01A": "SKY_TREASURE_TOWN_SQUARE_CH5", "T01P02A": "SKY_TREASURE_TOWN_WEST_CH5"}
# EoS's world map marks (worldmap_SetCamera / MoveCamera / SetMark ids) on MAP_SKY_WORLD_MAP
# (S01P01A's level-1 panel, its first: 504x336 px): EoS's marks, measured in melonDS
# (m05a0202: the mark's centre, the dot; m05a0604 for the Hot Spring)
WORLD_MAP_MARKS = {184: (211, 179),   # Treasure Town
                   7: (251, 155),     # the waterfall (Waterfall Cave)
                   192: (291, 179),   # the Hot Spring
                   # chapter 7's (EoS arm9 MAP_MARKER_PLACEMENTS, level 268, less 1 as mark 7's
                   # (252, 156) measured (251, 155)): the expedition's way
                   9: (291, 203),     # Craggy Coast
                   11: (347, 187),    # Mt. Horn
                   13: (387, 203),    # 13 and 15: the way on past Mt. Horn
                   15: (411, 227),
                   # chapter 11's: Northern Desert (MAP_MARKER_PLACEMENTS 21, level 268, less 1)
                   21: (207, 107),
                   # Quicksand Cave (MAP_MARKER_PLACEMENTS 22, level 268, less 1)
                   22: (179, 115),
                   # chapter 12's: Crystal Crossing, Crystal Lake (MAP_MARKER_PLACEMENTS 25, 26)
                   25: (307, 91), 26: (291, 67),
                   # chapter 16's (MAP_MARKER_PLACEMENTS, level 268, less 1): the Underground Lake
                   # and Treeshroud Forest
                   188: (163, 131), 35: (363, 107),
                   # chapter 18's (placement (196, 156), less 1): the expedition's
                   # destination across the sea (m23a0101: SetMark(184) then (36))
                   36: (195, 155),
                   # the ice arc's (MAP_MARKER_PLACEMENTS 47, 48, less 1): Blizzard
                   # Island and Crevice Cave
                   47: (75, 275), 48: (83, 291),
                   # the Miracle Sea arc's (51, 52): the Surrounded and Miracle Seas
                   51: (203, 291), 52: (83, 131)}
# EoS's world map levels after the first (S01P01A's panels, row by row: SkyChapter11.md)
WORLD_MAP_LEVELS = {2: "SKY_WORLD_MAP_2", 3: "SKY_WORLD_MAP_3", 4: "SKY_WORLD_MAP_4", 5: "SKY_WORLD_MAP_5",
                    6: "SKY_WORLD_MAP_6", 7: "SKY_WORLD_MAP_7", 8: "SKY_WORLD_MAP_8"}
LEVELS.update({"S01P01A": "SKY_WORLD_MAP", "S02P01A": "SKY_THAT_SHAPE"})
# chapter cards a chapter's own station plays (c00a0201's back_SetBanner2 by scenario)
CARDS = {3: "The Scream", 4: "The Gatekeepers", 5: "The First Official Exploration", 6: "Team Skull",
         # EoS's M08 (our chapter 7) shows EoS's chapter 7 card: SKY_CHAPTER_CARD takes the card's own number
         8: "The Guild's Big Expedition", 9: "Groudon's Heart",
         10: "The Mystery of Fogbound Lake", 11: "Dusknoir", 13: "Grovyle the Thief",
         14: "The Only Option", 15: "Dusknoir's Secret", 16: "Into the Future",
         17: "The Secret of the Planet's Paralysis", 18: "A New Dawn", 19: "The Guild's Crew", 20: "Lapras", 21: "Lapras", 22: "Lapras"}
# chapter 6 (SkyChapter6.md): its scenes are on gs185 (Red's Sinister Woods end slot),
# the guild's maps (and chapter 1's Beach Cave pit, the sentry cross-section) under map
# ids of their own
LEVELS_CH6 = {"G01P03A": "SKY_GUILD_B1F_CH6", "G01P04A": "SKY_GUILD_B2F_CH6",
              "G01P07A": "SKY_GUILD_CREW_ROOM_CH6", "D01P41A": "SKY_BEACH_CAVE_PIT_CH6",
              "V04P01A": "SKY_GUILD_CROSS_SECTION_CH6"}
# chapter 6b (SkyChapter6b.md): its scenes are on gs186 (Red's Silent Chasm entrance slot),
# Apple Woods' maps and the guild's under map ids of their own
LEVELS.update({"D05P11A": "SKY_APPLE_WOODS", "D05P31A": "SKY_APPLE_WOODS_DEPTHS"})
# chapter 7 (SkyChapter7.md): its scenes are on gs187 (Red's Silent Chasm end slot), the
# expedition's ways in and earlier maps under map ids of their own
LEVELS.update({"D06P11A": "SKY_CRAGGY_COAST", "D07P11A": "SKY_MT_HORN"})
LEVELS_CH7 = {"G01P04A": "SKY_GUILD_B2F_CH7", "G01P06B": "SKY_GUILD_MESS_HALL_CH7",
              "G01P07A": "SKY_GUILD_CREW_ROOM_CH7", "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH7",
              "S01P01A": "SKY_WORLD_MAP_CH7", "V03P07A": "SKY_TIME_GEAR_LAKE_CH7",
              "V03P12A": "SKY_GROVYLE_CLOSEUP_CH7"}
# chapter 8 (SkyChapter8.md): its scenes are on gs188 (Red's Mt. Thunder entrance slot)
LEVELS.update({"D08P11A": "SKY_BASE_CAMP", "P03P01A": "SKY_FOGGY_FOREST_END", "P03P02A": "SKY_FOGGY_FOREST_END",
               "V09P04A": "SKY_FOGBOUND_LAKE_VIEW"})
# chapter 9 (SkyChapter9.md): its scenes are on gs189 (Red's Mt. Thunder middle slot);
# P03P02A (beyond Foggy Forest) and V03P09A (time's flow) under gs189 ids of their own
LEVELS.update({"D09P11A": "SKY_STEAM_CAVE", "D10P21A": "SKY_UPPER_STEAM_CAVE", "D10P41A": "SKY_STEAM_CAVE_PEAK",
               "P04P01C": "SKY_FOGBOUND_LAKE", "V10P01C": "SKY_FOGBOUND_LAKE_GEYSERS",
               "V10P03C": "SKY_FOGBOUND_LAKE_TIME_GEAR"})
LEVELS_CH9 = {"P03P02A": "SKY_FOGGY_FOREST_END_CH9", "V03P09A": "SKY_TIME_FLOW_CH9"}
# chapter 10 (SkyChapter10.md): its scenes are on gs190 (Red's Mt. Thunder end slot)
LEVELS.update({"G01P01C": "SKY_GUILD_ENTRANCE_NIGHT"})
LEVELS_CH10 = {"G01P07A": "SKY_GUILD_CREW_ROOM_CH10", "G01P04A": "SKY_GUILD_B2F_CH10",
               "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH10", "T01P02A": "SKY_TREASURE_TOWN_WEST_CH10",
               "G01P06B": "SKY_GUILD_MESS_HALL_CH10", "V03P09A": "SKY_TIME_FLOW_CH10",
               "D10P41A": "SKY_STEAM_CAVE_PEAK_CH10", "P04P01C": "SKY_FOGBOUND_LAKE_CH10",
               "V03P12A": "SKY_GROVYLE_CLOSEUP_CH10"}
# chapter 10b (SkyChapter10b.md): its scenes are on gs191 (Red's Great Canyon entrance slot)
LEVELS.update({"D11P11A": "SKY_AMP_PLAINS", "D12P21A": "SKY_FAR_AMP_PLAINS", "D12P41A": "SKY_AMP_CLEARING"})
LEVELS_CH10B = {"G01P04A": "SKY_GUILD_B2F_CH10B", "G01P03A": "SKY_GUILD_B1F_CH10B",
               "G01P01A": "SKY_GUILD_ENTRANCE_DAY_CH10B", "T01P02A": "SKY_TREASURE_TOWN_WEST_CH10B",
               "D01P11A": "SKY_BEACH_DAY_CH10B"}
# chapter 11 (SkyChapter11.md): its scenes are on gs192 (Red's Hill of the Ancients slot)
LEVELS.update({"D13P11A": "SKY_NORTHERN_DESERT", "D14P11A": "SKY_QUICKSAND_CAVE_WAY_IN",
               # its M14 part: Quicksand Cave, Quicksand Pit (D15P21A: D10P21A's files)
               "D14P12A": "SKY_QUICKSAND_CAVE", "D15P21A": "SKY_QUICKSAND_REST_STOP",
               "D15P41A": "SKY_UNDERGROUND_LAKE", "V14P03A": "SKY_UNDERGROUND_LAKE_VIEW",
               "V14P04A": "SKY_UNDERGROUND_LAKE_VIEW_2"})
LEVELS_CH11 = {"G01P03A": "SKY_GUILD_B1F_CH11", "T01P01A": "SKY_TREASURE_TOWN_SQUARE_CH11",
               "P01P01A": "SKY_CROSSROADS_CH11", "S01P01A": "SKY_WORLD_MAP_CH11",
               "G01P04A": "SKY_GUILD_B2F_CH11", "D04P11A": "SKY_WATERFALL_CH11"}
# chapter 12 (SkyChapter12.md: m14a0901 on and EoS's M15 scripts; internally 14): its scenes are on
# gs193 (Red's Lapis Cave entrance slot)
LEVELS.update({"D16P11A": "SKY_CRYSTAL_CAVE", "D16P31A": "SKY_CRYSTAL_CAVE_DEPTHS",
               "D17P11A": "SKY_CRYSTAL_CROSSING", "D17P31A": "SKY_CRYSTAL_LAKE_PATH",
               "D17P32A": "SKY_CRYSTAL_LAKE_PATH_2", "D17P33A": "SKY_CRYSTAL_LAKE_PATH_3",
               "D17P34A": "SKY_CRYSTAL_LAKE_PATH_4", "D17P45A": "SKY_CRYSTAL_LAKE",
               "V15P01A": "SKY_CRYSTAL_CAVE_VIEW", "V15P02A": "SKY_CRYSTAL_LAKE_VIEW",
               "V15P03A": "SKY_CRYSTAL_LAKE_VIEW_2"})
LEVELS_CH12 = {"G01P04A": "SKY_GUILD_B2F_CH12", "G01P03A": "SKY_GUILD_B1F_CH12",
               "G01P07A": "SKY_GUILD_CREW_ROOM_CH12", "D15P41A": "SKY_UNDERGROUND_LAKE_CH12"}
# chapter 13 (SkyChapter13.md: EoS's M16 scripts; internally 15): its scenes are on gs195 (Red's
# slot d09p01)
LEVELS_CH13 = {"G01P04A": "SKY_GUILD_B2F_CH13", "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH13",
               "T01P01A": "SKY_TREASURE_TOWN_SQUARE_CH13", "P01P01A": "SKY_CROSSROADS_CH13",
               "D16P11A": "SKY_CRYSTAL_CAVE_CH13", "G01P09A": "SKY_GUILD_SUNFLORA_ROOM_CH13", "V16P02A": "SKY_CAPTURE_VIEW",
               "V17P03A": "SKY_FUTURE_VIEW"}
# Spinda's Café's story (EoS's S30 scripts, EVENT_S30_01 .. _03; SpindaCafe.md, "Explorers of
# Sky demake"): its scenes are on gs194 (Red's Lapis Cave end slot), "chapter" 30 (EoS's
# sub-scenario number), the crossroads and the café under gs194 ids of their own
CAFE_CHAPTER = 30
LEVELS_CAFE = {"P01P01A": "SKY_CROSSROADS_CAFE", "P01P03A": "SKY_CROSSROADS_CAFE", "P01P04A": "SKY_SPINDA_CAFE_EV"}
# chapter 14 (SkyChapter14.md: EoS's M17 scripts; internally 16): its scenes are on gs196 (Red's
# slot d09p02)
LEVELS_CH14 = {"V17P03A": "SKY_FUTURE_VIEW_CH14", "V17P02A": "SKY_FUTURE_CLIFFS", "P05P01A": "SKY_FUTURE_THRONE",
               "P05P02A": "SKY_FUTURE_JAIL", "P05P02A2": "SKY_FUTURE_JAIL_OPEN", "P05P03A": "SKY_STOCKADE",
               "P05P04A": "SKY_STOCKADE_EXIT", "D18P11A": "SKY_CHASM_CAVE_WAY_IN",
               "T01P01A": "SKY_TREASURE_TOWN_SQUARE_CH14",
               # its M18 scripts, on gs198 (slot d10p01)
               "D19P11A": "SKY_DARK_HILL_WAY_IN", "D20P11A": "SKY_SEALED_RUIN_WAY_IN",
               "D21P21A": "SKY_SEALED_RUIN_HALL", "D21P41A": "SKY_SEALED_RUIN_PIT",
               "P06P01A": "SKY_FUTURE_CAPTIVES"}
# chapter 15 (SkyChapter15.md: EoS's m18b1401 and M19 scripts; internally 17): its scenes are on gs197
# (Red's slot d09p03). The V19 levels are EoS's top screen's: chapter15_station plays them on the main one
LEVELS_CH15 = {"P07P01A": "SKY_FUTURE_HIDEOUT", "V17P02A": "SKY_FUTURE_CLIFFS_CH15", "P05P01A": "SKY_FUTURE_THRONE_CH15",
               "D22P11A": "SKY_DUSK_FOREST_WAY_IN", "P08P01A": "SKY_DUSK_FOREST_CLEARING",
               "D23P11A": "SKY_DEEP_DUSK_FOREST_WAY_IN", "P09P01A": "SKY_PASSAGE_OF_TIME",
               "V19P01A": "SKY_DIALGA_EYES", "V19P02A": "SKY_DIALGA_CLIFF", "V19P03A": "SKY_DIALGA_BLAST",
               "V19P04A": "SKY_DIALGA_FAN", "V19P05A": "SKY_DIALGA_CHARGE", "V19P06A": "SKY_TIME_BREAKS",
               "V16P02A": "SKY_CAPTURE_VIEW_CH15"}
# chapter 16 (SkyChapter16.md: EoS's M20 scripts; internally 18): its scenes are on gs199 (Red's slot
# d10p02). The flashbacks it replays (m18d0112, m19d1072, m05d0332, m10d0952, m16d0712) get their maps
# on that station too
LEVELS_CH16 = {"D01P11A": "SKY_BEACH_CH16", "P26P01A": "SKY_HOT_SPRING_CH16", "V01P03A": "SKY_BEACH_SKY_CH16",
               "V31P01A": "SKY_BEACH_SKY_CH16", "V21P01A": "SKY_BLUFF_VIEW_CH16", "V21P02A": "SKY_BLUFF_VIEW_2",
               "V21P02B": "SKY_BLUFF_VIEW_3", "H01P99A": "SKY_SHARPEDO_BLUFF_CH16", "H01P99D": "SKY_SHARPEDO_BLUFF_DUSK",
               "H01P99E": "SKY_SHARPEDO_BLUFF_NIGHT", "H02P99A": "SKY_BLUFF_INSIDE", "H02P99C": "SKY_BLUFF_INSIDE_NIGHT",
               "V02P06A": "SKY_GUILD_VIEW_CH16", "D24P11A": "SKY_BRINE_CAVE_WAY_IN", "D24P31B": "SKY_BRINE_CAVE_DEPTHS",
               "D24P31A": "SKY_BRINE_CAVE_DEPTHS", "V03P06B": "SKY_BRINE_VIEW", "V03P06A": "SKY_BRINE_VIEW",
               "D19P11A": "SKY_DARK_HILL_WAY_IN_CH16", "P09P01A": "SKY_PASSAGE_CH16", "D04P11A": "SKY_WATERFALL_CH16",
               "D10P41A": "SKY_STEAM_CAVE_CH16", "T01P01A": "SKY_TREASURE_TOWN_SQUARE_CH16",
               "V05P01A": "SKY_WATERFALL_VISION_CH16", "V05P02A": "SKY_WATERFALL_VISION_2_CH16"}
# chapter 17 (SkyChapter17.md: EoS's M21 scripts; internally 19): its scenes are on gs200
LEVELS_CH17 = {"G01P01B": "SKY_GUILD_ENTRANCE_CH17", "G01P04A": "SKY_GUILD_B2F_CH17",
               "T01P01A": "SKY_TREASURE_TOWN_SQUARE_CH17", "P02P01A": "SKY_HOT_SPRING_CH17",
               "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH17"}
# EoS's M22 scripts (the rest of chapter 17, then chapter 18's start; internally 20): on gs201
LEVELS_CH17B = {"G01P04A": "SKY_GUILD_B2F_CH18", "D01P11B": "SKY_BEACH_DUSK_CH18",
               "P01P01A": "SKY_CROSSROADS_CH18", "T01P01A": "SKY_TREASURE_TOWN_SQUARE_CH18", "P01P03A": "SKY_CROSSROADS_CAFE_CH18",
               "T01P02A": "SKY_TREASURE_TOWN_WEST_CH18", "H01P99A": "SKY_SHARPEDO_BLUFF_CH18",
               "H02P99A": "SKY_BLUFF_INSIDE_CH18", "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH18"}
LEVELS_CH18 = {"D01P11B": "SKY_BEACH_DUSK_CH18B", "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH18B",
               "V22P03A": "SKY_MOONLIT_SEA", "P10P01A": "SKY_SHORE_NIGHT"}
LEVELS_CH18B = {"G01P04A": "SKY_GUILD_B2F_CH18B", "D25P11A": "SKY_BRINE_CAVE_MOUTH", "D26P21A": "SKY_LOWER_BRINE_STOP",
                "D26P31A": "SKY_BRINE_PIT_WAY", "D26P43A": "SKY_BRINE_PIT_ARENA", "P11P01A": "SKY_LAPRAS_SHORE",
                "V23P01A": "SKY_BRINE_PATTERN", "V23P04A": "SKY_BRINE_ALTAR"}
LEVELS_CH19 = {"G01P01C": "SKY_GUILD_ENTRANCE_NIGHT_CH19", "G01P04C": "SKY_GUILD_B2F_NIGHT_CH19",
               "V23P01A": "SKY_BRINE_PATTERN", "P10P01A": "SKY_SHORE_NIGHT",
               "V24P01A": "SKY_NIGHT_SEA_CH19", "V24P02A": "SKY_DAY_SEA_CH19",
               "V24P03A": "SKY_LAPRAS_SIDE_CH19", "V24P04A": "SKY_CALM_SEA_CH19",
               "V24P05A": "SKY_HIDDEN_LAND_FAR_CH19", "V24P06A": "SKY_HIDDEN_LAND_CLIFF_CH19",
               "V24P09A": "SKY_SEA_HORIZON_CH19", "D27P11A": "SKY_HIDDEN_LAND",
               "D28P21A": "SKY_TEMPORAL_TOWER", "D28P31A": "SKY_TEMPORAL_TOWER_MID",
               "D28P32A": "SKY_TEMPORAL_TOWER_UP", "D28P33A": "SKY_TEMPORAL_TOWER_PEAK",
               "D28P44A": "SKY_TEMPORAL_SUMMIT"}
GRAD_CHAPTER = 27   # the postgame's graduation exam (EoS's S01 scripts)
LEVELS_CH20 = {"D28P44A": "SKY_TEMPORAL_SUMMIT_CH20", "D28P33A": "SKY_TEMPORAL_TOWER_PEAK_CH20",
               "D28P33C": "SKY_TEMPORAL_TOWER_PEAK_CH20",
               "P08P01A": "SKY_DUSK_FOREST_CLEARING_CH20", "P12P01A": "SKY_CLOUD_SEA_CH20_1",
               "P12P02A": "SKY_CLOUD_SEA_CH20_2", "P13P01A": "SKY_TOWER_CLOUDS_CH20",
               "D29P11A": "SKY_RAINBOW_STONESHIP", "D30P21A": "SKY_TEMPORAL_APPROACH",
               "D30P41A": "SKY_PINNACLE_APPROACH"}
LEVELS_CH21 = {"D30P41A": "SKY_PINNACLE_APPROACH_CH21", "D30P32A": "SKY_PINNACLE_FIELD",
               "D30P33A": "SKY_PINNACLE_RIDGE", "D30P34A": "SKY_PINNACLE_FIELD",
               "V26P09A": "SKY_RETURN_TOWER", "V26P10A": "SKY_RETURN_ISLE",
               "V26P02A": "SKY_RETURN_SEA", "V26P03A": "SKY_RETURN_CLOUDS",
               "V26P05A": "SKY_RETURN_SHORE", "V26P07A": "SKY_RETURN_FALLS",
               "V26P11A": "SKY_RETURN_SKY", "P13P01A": "SKY_TOWER_CLOUDS_CH21",
               "P12P02A": "SKY_CLOUD_SEA_CH20_2_CH21", "P12P01A": "SKY_CLOUD_SEA_CH20_1_CH21",
               "T01P01A": "SKY_TREASURE_TOWN_SQUARE_CH21", "T01P02A": "SKY_TREASURE_TOWN_WEST_CH21",
               "G01P01A": "SKY_GUILD_ENTRANCE_DAY_CH21", "G01P01B": "SKY_GUILD_ENTRANCE_CH21",
               "D01P11B": "SKY_BEACH_DUSK_CH21", "V01P04B": "SKY_KRABBY_BUBBLES_CH21",
               "V01P05B": "SKY_KRABBY_SUNSET_CH21", "G01P03A": "SKY_GUILD_B1F_CH21",
               "D04P11A": "SKY_WATERFALL_CH21", "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH21",
               "D10P41A": "SKY_STEAM_CAVE_PEAK_CH21", "V10P03C": "SKY_FOGBOUND_LAKE_TIME_GEAR_CH21",
               "P05P03A": "SKY_STOCKADE_CH21", "P06P01A": "SKY_FUTURE_CAPTIVES_CH21",
               "G01P05A": "SKY_GUILD_WIGGLYTUFF_CH21", "D14P11A": "SKY_QUICKSAND_CAVE_WAY_IN_CH21",
               "D17P11A": "SKY_CRYSTAL_CROSSING_CH21", "P07P01A": "SKY_FUTURE_HIDEOUT_CH21",
               "D28P44A": "SKY_TEMPORAL_SUMMIT_CH21"}
LEVELS_GRAD = {"D31P11A": "SKY_MYSTIFYING_FOREST", "D31P31A": "SKY_MYSTIFYING_CLEARING",
               "D31P41A": "SKY_MYSTIFYING_DEPTHS", "P14P01A": "SKY_LUMINOUS_SPRING",
               "P14P01A2": "SKY_LUMINOUS_SPRING_2", "G01P04A": "SKY_GUILD_B2F_GRAD",
               "T01P01A": "SKY_TREASURE_TOWN_SQUARE_GRAD", "H02P99A": "SKY_BLUFF_INSIDE_GRAD",
               "V21P01A": "SKY_BLUFF_VIEW_GRAD",
               "V17P03A": "SKY_FUTURE_VIEW_GRAD"}
SKY_PEAK_CHAPTER = 28   # Sky Peak (EoS's S31 scripts)
LEVELS_PEAK = {"D73P11A": "SKY_SHAYMIN_VILLAGE", "V37P01A": "SKY_SHAYMIN_WAY", "V37P02A": "SKY_SHAYMIN_PEAK_SKY",
               "V37P03A": "SKY_SHAYMIN_PEAK_NIGHT", "D73P21A": "SKY_PEAK_STATION_1", "D73P22A": "SKY_PEAK_STATION_2",
               "D73P23A": "SKY_PEAK_STATION_3", "D73P24A": "SKY_PEAK_STATION_4", "D73P25A": "SKY_PEAK_STATION_5",
               "D73P26A": "SKY_PEAK_STATION_6", "D73P27A": "SKY_PEAK_STATION_7", "D73P28A": "SKY_PEAK_STATION_8",
               "D73P29A": "SKY_PEAK_SUMMIT_WAY", "D73P31A": "SKY_PEAK_SUMMIT_GROUND",
               "D73P41A": "SKY_PEAK_SUMMIT_SLUDGE", "P01P01A": "SKY_CROSSROADS_PEAK",
               "P01P04A": "SKY_SPINDA_CAFE_PEAK",
               "P01P03A": "SKY_CROSSROADS_PEAK", "H02P99A": "SKY_BLUFF_INSIDE_PEAK"}
LEVELS_CHAPTER = {SKY_PEAK_CHAPTER: LEVELS_PEAK, GRAD_CHAPTER: LEVELS_GRAD, 25: LEVELS_CH21, 24: LEVELS_CH20, 23: LEVELS_CH19, 22: LEVELS_CH18B, 21: LEVELS_CH18, 20: LEVELS_CH17B, 19: LEVELS_CH17, 18: LEVELS_CH16, 10: LEVELS_CH9, 11: LEVELS_CH10, 12: LEVELS_CH10B, 13: LEVELS_CH11, 14: LEVELS_CH12, 15: LEVELS_CH13, 16: LEVELS_CH14, 17: LEVELS_CH15,
                  CAFE_CHAPTER: LEVELS_CAFE}
BLACK_MAPS = {SKY_PEAK_CHAPTER: "SKY_PEAK_SUMMIT_SLUDGE", GRAD_CHAPTER: "SKY_MYSTIFYING_DEPTHS", 24: "SKY_MT_BRISTLE_PEAK_CH20", 10: "SKY_UPPER_STEAM_CAVE", 11: "SKY_GUILD_B2F_CH10", 12: "SKY_FAR_AMP_PLAINS",
              13: "SKY_QUICKSAND_CAVE_WAY_IN", 14: "SKY_CRYSTAL_LAKE_PATH", 15: "SKY_CRYSTAL_CAVE_CH13", 16: "SKY_FUTURE_JAIL", 17: "SKY_DIALGA_CLIFF", 18: "SKY_BLUFF_VIEW_CH16", CAFE_CHAPTER: "SKY_SPINDA_CAFE_EV"}   # a small map of the chapter's station, hidden (EoS's black S04P01A)
LEVELS_CH6B = {"G01P03A": "SKY_GUILD_B1F_CH6B", "G01P04A": "SKY_GUILD_B2F_CH6B",
              "G01P07A": "SKY_GUILD_CREW_ROOM_CH6B", "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH6B",
              "G01P06B": "SKY_GUILD_MESS_HALL_CH6B", "G01P05C": "SKY_GUILD_WIGGLYTUFF_NIGHT_CH6B"}
LEVELS_CH3 = {"G01P02A": "SKY_GUILD_1F_CH3", "G01P03A": "SKY_GUILD_B1F_CH3", "G01P04A": "SKY_GUILD_B2F_CH3",
              "G01P05A": "SKY_GUILD_WIGGLYTUFF_CH3", "G01P07A": "SKY_GUILD_CREW_ROOM_CH3",
              "G01P07C": "SKY_GUILD_CREW_ROOM_NIGHT_CH3"}

# second-screen pictures (back2_SetGround, or a V level shown on the main
# screen) -> story CG; (still CG, pan CG over the scene's map)
CGS = {
    "V01P03A": ("SKY_DAY", "SKY_DAY_SCROLL"), "V01P03B": ("SKY_DUSK", None),
    "V02P01A": ("GUILD_SKY", "GUILD_SKY_SCROLL"), "V01P06B": ("RELIC_FRAGMENT", None),
    "V26P06A": ("SUNSET_SKY", None),
}
# the view each pan ends on (src/data/sky_scrolls.h, SKY_SCROLL_*_CAM_X/Y): a scene after it starts there
PAN_VIEWS = {"GUILD_SKY_SCROLL": (118, 112), "SKY_DAY_SCROLL": (166, 88)}
# chapter 2's (SkyChapter2.md, Story CGs; events/sky/cutaways.cfg)
CGS.update({"V02P02A": ("SENTRY_GRATE", None), "V02P06A": ("NIGHT_SKY", None)})
# chapter 3's (SkyChapter3.md, "Story CGs and the v03 levels")
CGS.update({"V03P01A": ("OUTLAW_BOARD", None), "V03P02A": ("OUTLAW_BOARD_FLIPPED", None),
            "V03P04A": ("DROWZEE_POSTER", None)})
# chapter 8's (SkyChapter8.md): the footprint runes (m09a0601), also the card's picture
CGS.update({"V09P01A": ("RUNE_INSCRIPTION", None)})
CGS.update({"V21P02A": ("BLUFF_SUNRISE", None)})   # chapter 16
CGS.update({"V22P01A": ("CROSSING_SEA", None),
            "V22P02A": ("CROSSING_ISLET", None), "V23P05A": ("BRINE_CARVING", None)})   # chapter 18
# chapter 10b's (SkyChapter10b.md): the sky the hero remembers on the beach (m12a1201)
CGS.update({"V12P01A": ("SKY_FLASH", None)})
# chapter 11's (SkyChapter11.md): Grovyle's picture at the guild's meeting (m13a0101)
CGS.update({"V13P01A": ("GROVYLE_PICTURE", None)})
# and its M14 part's: the underground lake (m14a0601)
CGS.update({"V14P01A": ("UNDERGROUND_LAKE", None)})
# main-screen levels with no actor and no text over them, shown as a CG
# (back_SetGround ... screen_FadeOut: the waits in between are its frames)
MAIN_CGS = {"V01P08B": "GUILD_GATE"}

# EoS song -> music id (MUS_SKY_*; chapter 2's from the naming contract)
MUSIC = {
    "BGM_WELCOME_TO_THE_WORLD_OF_POKEMON": "SKY_WELCOME_TO_THE_WORLD",
    "BGM_STORM": "SKY_STORM", "BGM_OCEAN1": "SKY_OCEAN", "BGM_FIRE_CRACKLING_LOUDER": "SKY_FIRE_CRACKLING", "BGM_FIRE_CRACKLING3": "SKY_FIRE_CRACKLING",
    "BGM_FIRE_CRACKLING4": "SKY_FIRE_CRACKLING", "BGM_HEAVY_WIND3": "SKY_STORM",
    "BGM_ON_THE_BEACH_AT_DUSK": "SKY_ON_THE_BEACH_AT_DUSK", "BGM_BEACH_CAVE": "SKY_BEACH_CAVE",
    "BGM_BOSS_BATTLE": "SKY_BOSS_BATTLE", "BGM_IN_THE_DEPTHS_OF_THE_PIT": "SKY_IN_THE_DEPTHS_OF_THE_PIT",
}
# EoS songs the scenes play as a stand-in (no conversion of their own)
MUSIC_SUBST = {}

# EoS dungeons (main_EnterDungeon) -> script dungeon: Beach Cave is Red's Tiny
# Woods, Drenched Bluff Red's Thunderwave Cave (SkyChapter2.md, Drenched Bluff);
# -1 (EoS's $DUNGEON_ENTER) is chapter 2's dungeon
DUNGEONS = {1: "TINY_WOODS", 3: "THUNDERWAVE_CAVE", -1: "THUNDERWAVE_CAVE"}
DUNGEON_OPEN = {3: "RESCUE_DUNGEON_THUNDERWAVE_CAVE", 34: "RESCUE_DUNGEON_METEOR_CAVE",
                6: "RESCUE_DUNGEON_SINISTER_WOODS",   # chapter 5: Waterfall Cave (Red's Sinister Woods)
                7: "RESCUE_DUNGEON_SILENT_CHASM",     # chapter 6b: Apple Woods (Red's Silent Chasm)
                # chapter 7: Craggy Coast, Side Path, Mt. Horn, Rock Path
                8: "RESCUE_DUNGEON_MT_THUNDER", 9: "RESCUE_DUNGEON_MT_THUNDER",
                10: "RESCUE_DUNGEON_GREAT_CANYON", 11: "RESCUE_DUNGEON_LAPIS_CAVE",
                # chapter 8: Foggy Forest, Forest Path (Red's Mt. Blaze, Mt. Blaze Peak)
                12: "RESCUE_DUNGEON_MT_BLAZE", 13: "RESCUE_DUNGEON_MT_BLAZE",
                # chapter 9: Steam Cave, Upper Steam Cave (Red's Frosty Forest, Frosty Grotto),
                # Steam Cave Peak (Red's Magma Cavern Pit)
                14: "RESCUE_DUNGEON_FROSTY_FOREST", 15: "RESCUE_DUNGEON_FROSTY_FOREST",
                16: "RESCUE_DUNGEON_MAGMA_CAVERN",
                # chapter 10b: Amp Plains, Far Amp Plains (Red's Mt. Freeze, Mt. Freeze Peak),
                # Amp Clearing (Red's Sky Tower)
                17: "RESCUE_DUNGEON_MT_FREEZE", 18: "RESCUE_DUNGEON_MT_FREEZE", 19: "RESCUE_DUNGEON_SKY_TOWER",
                # chapter 12: Crystal Cave, Crystal Crossing (Red's Stormy Sea, Silver Trench)
                24: "RESCUE_DUNGEON_STORMY_SEA", 25: "RESCUE_DUNGEON_SILVER_TRENCH",
                # chapter 14: Chasm Cave, Dark Hill, Sealed Ruin (Red's Fiery Field, Northwind
                # Field, Solar Cave)
                27: "RESCUE_DUNGEON_FIERY_FIELD", 28: "RESCUE_DUNGEON_NORTHWIND_FIELD",
                29: "RESCUE_DUNGEON_SOLAR_CAVE",
                # chapter 15: Dusk Forest, Deep Dusk Forest (Red's Southern Cavern, Wyvern Hill)
                32: "RESCUE_DUNGEON_SOUTHERN_CAVERN", 33: "RESCUE_DUNGEON_WYVERN_HILL",
                # chapter 19: the Hidden Land, the Hidden Highland, EoS 40
                # (Red's Far-Off Sea, Joyous Tower, Western Cave)
                38: "RESCUE_DUNGEON_FAR_OFF_SEA", 39: "RESCUE_DUNGEON_JOYOUS_TOWER",
                40: "RESCUE_DUNGEON_WESTERN_CAVE",
                # chapter 20: the Temporal Tower, Spire, Pinnacle (Red's Buried
                # Relic, Northern Range, Marvelous Sea)
                41: "RESCUE_DUNGEON_BURIED_RELIC", 42: "RESCUE_DUNGEON_NORTHERN_RANGE",
                43: "RESCUE_DUNGEON_MARVELOUS_SEA"}
# chapter 3: the event scripts (sky_ch3_events.h) enter Mt. Bristle (Red's Mt. Steel run)
# and its peak (SCRIPT_DUNGEON_3), SkyChapter3.md "Mt. Bristle": the scene ends there
DUNGEONS_CH3 = {44: "DESERT_REGION", 45: "FANTASY_STRAIT", 4: "MT_STEEL", 5: "3",
                # chapter 16: Brine Cave (Red's Meteor Cave slot), SkyChapter16.md
                34: "METEOR_CAVE",
                # chapter 5: Waterfall Cave (Red's Sinister Woods slot), SkyChapter5.md
                6: "SINISTER_WOODS",
                # chapter 6b: Apple Woods (Red's Silent Chasm slot), SkyChapter6b.md
                7: "SILENT_CHASM",
                # chapter 7 (SkyChapter7.md): Craggy Coast, Side Path, Mt. Horn, Rock Path on
                # Red's Mt. Thunder, Mt. Thunder Peak, Great Canyon, Lapis Cave
                8: "MT_THUNDER", 9: "MT_THUNDER_PEAK", 10: "GREAT_CANYON", 11: "LAPIS_CAVE",
                # chapter 8 (SkyChapter8.md): Foggy Forest, Forest Path on Red's Mt. Blaze, Mt. Blaze Peak
                12: "MT_BLAZE", 13: "MT_BLAZE_PEAK",
                # chapter 9 (SkyChapter9.md): Steam Cave, Upper Steam Cave, Steam Cave Peak
                14: "FROSTY_FOREST", 15: "FROSTY_GROTTO", 16: "MAGMA_CAVERN_PIT",
                # chapter 10b (SkyChapter10b.md): Amp Plains, Far Amp Plains, Amp Clearing
                17: "MT_FREEZE", 18: "MT_FREEZE_PEAK", 19: "SKY_TOWER",
                # chapter 18 (SkyChapter18.md): Brine Cave, Lower Brine Cave, Brine Cave Pit
                35: "GRAND_SEA", 36: "REMAINS_ISLAND", 37: "MURKY_CAVE",
                # chapter 11 (SkyChapter11.md): Northern Desert on Red's Magma Cavern
                20: "MAGMA_CAVERN",
                # chapter 11's M14 part: Quicksand Cave, Quicksand Pit, Underground Lake (Mesprit)
                21: "SKY_TOWER_SUMMIT", 22: "UPROAR_FOREST", 23: "HOWLING_FOREST",
                # chapter 12 (SkyChapter12.md): Crystal Cave, Crystal Crossing, Crystal Lake (Grovyle)
                24: "STORMY_SEA", 25: "SILVER_TRENCH", 26: "PITFALL_VALLEY",
                # chapter 14 (SkyChapter14.md): Chasm Cave, Dark Hill, Sealed Ruin, its pit and
                # Spiritomb's floor
                27: "FIERY_FIELD", 28: "NORTHWIND_FIELD", 29: "SOLAR_CAVE", 30: "LIGHTNING_FIELD",
                31: "DARKNIGHT_RELIC",
                # chapter 15 (SkyChapter15.md): Dusk Forest, Deep Dusk Forest
                32: "SOUTHERN_CAVERN", 33: "WYVERN_HILL",
                # chapter 19 (SkyChapter19.md): the Hidden Land, the Hidden
                # Highland (Red's Far-Off Sea, Joyous Tower), EoS 40's summit
                # floor (Red's Western Cave)
                38: "FAR_OFF_SEA", 39: "JOYOUS_TOWER", 40: "WESTERN_CAVE",
                # chapter 20: the Temporal Tower, its Spire and Pinnacle
                # (Red's Buried Relic, Northern Range, Marvelous Sea)
                41: "BURIED_RELIC", 42: "NORTHERN_RANGE", 43: "MARVELOUS_SEA"}
# EoS's guild boards -> Red's job board (Pelipper's, re-skinned), each straight
# to its own list (B closes it, as EoS's): the usual jobs on the Job Bulletin
# Board, the outlaws on the Outlaw Notice Board (src/textbox.c, src/pelipper_board.c)
BOARD_MENUS = {"MENU_JOB_BOARD": "SPECIAL_TEXT_JOB_BOARD",
               "MENU_OUTLAW_BOARD": "SPECIAL_TEXT_OUTLAW_BOARD"}
# EoS's shop menus -> Red's shop, opened with SPECIAL_TEXT (src/textbox.c)
SHOP_MENUS = {"MENU_KECLEON_SHOP": "SPECIAL_TEXT_GREEN_KECLEON_SHOP",
              "MENU_KECLEON_WARES": "SPECIAL_TEXT_PURPLE_KECLEON_SHOP",
              "MENU_DUSKULL_BANK": "SPECIAL_TEXT_BANK",
              "MENU_KANGASKHAN_STORAGE": "SPECIAL_TEXT_STORAGE_WITH_DIALOG",
              # Electivire Link Shop: Red's link shop as Electivire's (src/gulpin_shop_801FB50.c)
              "MENU_LINK_SHOP": "SPECIAL_TEXT_LINK_SHOP",
              # Spinda's Café: the hack's Juice Bar and Recycle Shop (src/spinda_cafe.c, src/recycle_shop.c)
              "MENU_RECYCLE_SHOP": "SPECIAL_TEXT_RECYCLE_SHOP",
              # chapter 7's camps (D06P11A / D07P11A enter05: "Check Storage"): Red's storage list
              "MENU_STORAGE": "SPECIAL_TEXT_STORAGE",
              # Electivire Link Shop (T01P01A, from (8, 0)): Red's Gulpin Link Shop as his
              "MENU_LINK_SHOP": "SPECIAL_TEXT_LINK_SHOP",
              # Chimecho Assembly (guild B1F, from (6, 1)): src/sky_assembly.c
              "MENU_TEAM_ASSEMBLY": "SPECIAL_TEXT_TEAM_ASSEMBLY"}
# EoS's story coroutines a free-roam script starts -> the event scripts that play them
# (src/data/ground/sky/sky_ch3_events.h, names in include/sky_story.h)
CH3_EVENTS = {"CORO_EVENT_M03_01B": "SKY_CH3_TOWN_EVENT", "CORO_EVENT_M03_02": "SKY_CH3_DETOUR_EVENT",
              "CORO_EVENT_M03_03": "SKY_CH3_KECLEON_EVENT", "CORO_EVENT_M03_04": "SKY_CH3_VISION_EVENT",
              "CORO_EVENT_M03_05_06": "SKY_CH3_OUTLAW_EVENT",
              # chapter 4: Loudred's "Will you go on sentry duty?" (sky_ch4_events.h)
              "CORO_HA_MIHARIBAN": "SKY_SENTRY_DUTY_EVENT"}
# chapter 3 scenes that go on from free roam with the hero and partner where the player
# left them, which their SSA does not place: where they stand (layer, SSA actor)
INJECT_CH3 = {
    # talking to the Kecleon brothers (T01P02A enter11 / enter12): in front of the counter
    "m03a0301": [(0, dict(name="PLAYER", dir="Up", x=41, y=22, yo=2)),
                 (0, dict(name="ATTENDANT1", dir="Up", x=41, y=25))],
}

# chapter 4: B2F's scenes call supervision_StationCommon(99), which places G01P04A's
# enter.sse layer 99: Croagunk by his swap shop
_CROAGUNK_B2F = [(0, dict(name="NPC_GUREGGURU", dir="Down", x=29, y=28))]
INJECT_CH4 = {"m04a0101": _CROAGUNK_B2F + [(0, dict(name="NPC_PERAPPU", dir="Down", x=57, y=28))],   # Chatot stays after the address "m04a0104": _CROAGUNK_B2F, "m04a0106": _CROAGUNK_B2F,
              "m04a0201": _CROAGUNK_B2F}
# chapter 6: the same on B2F after the morning address (c00a0101: Chatot stays)
INJECT_CH6 = {"m06a0301": _CROAGUNK_B2F,
              "m06a0401": _CROAGUNK_B2F + [(0, dict(name="NPC_PERAPPU", dir="Down", x=57, y=28))],
              "m06a0403": _CROAGUNK_B2F}
# chapter 6b: the same (m07a0301 / m07a1301 / m07a1401 after the morning address, c00a0801)
INJECT_CH6B = {"m07a0301": _CROAGUNK_B2F, "m07a1301": _CROAGUNK_B2F, "m07a1401": _CROAGUNK_B2F}

FACE_POS = {   # EoS FACE_POS_* -> PLACEMENT_* (chapter 1: STANDARD, BOTTOM_*_FACEINW, TOP_*_CENTER, TOP_LC_FACEOUTW)
    "STANDARD": "LEFT_BOTTOM_2",
    "BOTTOM_L_FACEINW": "LEFT_BOTTOM_2", "BOTTOM_R_FACEINW": "RIGHT_BOTTOM_FLIP",
    "BOTTOM_L_FACEOUTW": "LEFT_BOTTOM_FLIP", "BOTTOM_R_FACEOUTW": "RIGHT_BOTTOM",
    "BOTTOM_L_CENTER": "MIDLEFT_BOTTOM", "BOTTOM_R_CENTER": "MIDRIGHT_BOTTOM_FLIP",
    "BOTTOM_LC_FACEOUTW": "MIDLEFT_BOTTOM_FLIP", "BOTTOM_RC_FACEOUTW": "MIDRIGHT_BOTTOM",
    "BOTTOM_C_FACER": "CENTERLEFT_CENTER", "BOTTOM_C_FACEL": "CENTERRIGHT_CENTER_FLIP",
    "TOP_L_FACEINW": "LEFT_MIDTOP", "TOP_R_FACEINW": "RIGHT_MIDTOP_FLIP",
    "TOP_L_FACEOUTW": "LEFT_MIDTOP_FLIP", "TOP_R_FACEOUTW": "RIGHT_MIDTOP",
    "TOP_L_CENTER": "MIDLEFT_TOP", "TOP_R_CENTER": "MIDRIGHT_TOP_FLIP",
    "TOP_LC_FACEOUTW": "MIDLEFT_TOP_FLIP", "TOP_RC_FACEOUTW": "MIDRIGHT_TOP",
    "TOP_RC_FACER": "MIDRIGHT_TOP",
    "TOP_C_FACER": "CENTERLEFT_TOP", "TOP_C_FACEL": "CENTERRIGHT_TOP_FLIP",
}

FACES = {   # EoS FACE_* -> EMOTION_*
    "NORMAL": "NORMAL", "HAPPY": "HAPPY", "PAIN": "PAINED", "ANGRY": "ANGRY", "WORRIED": "WORRIED",
    "SAD": "SAD", "CRYING": "CRYING", "SHOUTING": "SHOUTING", "TEARY_EYED": "TEARY_EYE",
    "DETERMINED": "DETERMINED", "JOYOUS": "JOYOUS", "INSPIRED": "INSPIRED", "SURPRISED": "SUPRISED",
    "DIZZY": "DIZZY", "SIGH": "SIGH", "STUNNED": "STUNNED", "SPECIAL2": "SPECIAL2",
}

# EoS faces with no exported picture yet: the emotion is kept (Normal shows) and
# marked. DIZZY (13) and SIGH (16) show EoS's face in the sky build
# (EventEditor.md, "Emotions").
FACES_MISSING = {"STUNNED"}

DIRS = {   # EoS DIR_* / SSA direction -> DIRECTION_*
    "DIR_DOWN": "SOUTH", "DIR_DOWNRIGHT": "SOUTHEAST", "DIR_RIGHT": "EAST", "DIR_UPRIGHT": "NORTHEAST",
    "DIR_UP": "NORTH", "DIR_UPLEFT": "NORTHWEST", "DIR_LEFT": "WEST", "DIR_DOWNLEFT": "SOUTHWEST",
    "Down": "SOUTH", "DownRight": "SOUTHEAST", "Right": "EAST", "UpRight": "NORTHEAST",
    "Up": "NORTH", "UpLeft": "NORTHWEST", "Left": "WEST", "DownLeft": "SOUTHWEST",
}
TURN = {0: "NONE", 1: "SPINRIGHT1", 2: "SPINLEFT1", 3: "SPINRIGHT2", 4: "SPINLEFT2", 5: "FLIP", 10: "DIR_TRANS_10", 11: "DIR_TRANS_11"}


def turn_full(n):
    t = TURN.get(n)
    return str(n) if t is None else (t if t.startswith("DIR_TRANS_") else "DIR_TRANS_" + t)

EFFECTS = {   # EoS EFFECT_* -> (EMOTION_EFFECT_*, the common script that shows it and waits)
    "NONE": ("NONE", None),
    "EXCLAMATION_MARK": ("NOTICE", "NOTICE_FUNC"), "QUESTION_MARK": ("QUESTION", "QUESTION_FUNC"),
    "SHOCKED": ("SHOCK", "SHOCK_FUNC"), "SHOCKED_MIRRORED": ("SHOCK", "SHOCK_FUNC"),
    "SWEAT_DROP": ("SWEAT", "SWEAT_FUNC"), "SWEAT_DROP_SLOW": ("SWEAT", "SWEAT_FUNC"),
    "SWEAT_DROPS_FROM_BOTH_SIDES_MEDIUM": ("SWEAT", "SWEAT_FUNC"),
    "ANGRY": ("ANGRY", None), "ANGRY_MIRRORED": ("ANGRY", None),
    "JOYOUS": ("SMILE", None), "LAUGHING": ("SMILE", None),
    # no GBA picture: the closest emote (marked `# TODO emotion`), or none
    "TWO_ARROWS_AT_SIDE_LEFT": ("NOTICE", None), "TWO_ARROWS_AT_SIDE_RIGHT": ("NOTICE", None),
}
# EoS SetAnimation ids whose value (SETANIMATION_TABLE) is at another index of Red's
# table (gUnknown_8117F64): SkyChapter2.md, Animation ids. 0-13 and 17-29 are the same.
EOS_RED_ANIM = {14: 53, 77: 55, 78: 54, 15: 2, 16: 2, 30: 46, 31: 47, 32: 48, 34: 50, 42: 30, 43: 31, 44: 32, 45: 33, 46: 34, 47: 35,
                48: 36, 49: 37, 53: 49, 55: 51, 56: 52, 63: 23, 64: 32, 65: 33, 66: 26, 67: 27, 68: 28,
                69: 37, 70: 46, 71: 47, 72: 48, 74: 50, 75: 51, 76: 52}
# objects: EoS SetAnimation -> Red SELECT_ANIMATION (SkyChapter2.md, Sprites: Objects)
OBJECT_ANIMS = {9: 1, 17: 4, 18: 4}
OBJECT_ANIM_NOTES = {9: "closed (direction 0, held)", 17: "opens once and stays open (0x1001)",
                     18: "opens once and stays open (0x1001)"}
# chapter 3's objects (SkyChapter3.md, Sprites: Objects, "States and the scripts' calls"):
# EoS SetAnimation -> the object's Red SELECT_ANIMATION (1 loops sequence 0; 4 / 5 / 6 play
# sequence 1 / 2 / 3 once and hold), read from what each scene shows
OBJECT_ANIMS_KIND = {
    # the outlaw board's revolving panel: 18 flips to the outlaw side, 11 holds it, 20 flips back, 9 rests
    "SKY_OBJ_OUTLAW_BOARD_PANEL": {18: 4, 11: 5, 20: 6, 9: 1},
    # the panel seen from behind (v03p03a): 9 at rest, 17 and 18 its two spins
    "SKY_OBJ_BOARD_PANEL_BACK": {9: 1, 17: 4, 18: 5},
    # the apple: 18 its last bounce, played once
    "SKY_OBJ_APPLE": {9: 25, 18: 6},
    # the Time Gear and its glow: 3 (0x300) holds the first frame
    "SKY_OBJ_TIME_GEAR": {}, "SKY_OBJ_TIME_GEAR_GLOW": {},
    # chapter 8's rune stone: 18 its flash, 19 open (each once, held)
    "SKY_OBJ_RUNE_STONE": {18: 4, 19: 5},
    # chapter 12's crystals (d16p31a2 .. a7): direction 0 white to its colour, 1 back to white;
    # 17 appears (3: 0x1000, once, held: the colour), 18 fades (4: 0x1001), 9 / 10 at rest
    # (the colour: 3; Red's default, 0x800, would loop the appearing)
    **{f"SKY_OBJ_CRYSTAL_{c}": {9: 3, 10: 3, 17: 3, 18: 4}
       for c in ("BLUE", "PURPLE", "RED", "ORANGE", "YELLOW", "GREEN")},
    # their glow (d16p31a8): 17 once; 9 (before it) the same once
    "SKY_OBJ_CRYSTAL_GLOW": {9: 3, 17: 3},
    # the middle crystal (d16p31a9): 17, 18 once each; 3 the last (held)
    "SKY_OBJ_CRYSTAL_WAY": {17: 3, 18: 4, 3: 4},
    # chapter 14's Primal Dialga (p05p01a1): 9 the dark, 17 it fades in, 18 / 3 / 20 its roar's
    # start, loop and end, 21 it fades out
    "SKY_OBJ_PRIMAL_DIALGA": {9: 25, 17: 3, 18: 4, 3: 9, 20: 6, 21: 24},
    # the stockade's ropes (p05p03a1): 18 slashed, 19 they fall, 12 on the ground; the slashes (a2)
    "SKY_OBJ_STOCKADE_ROPES": {18: 4, 19: 5, 12: 26}, "SKY_OBJ_STOCKADE_SLASH": {1: 1},
    # chapter 15: the Passage of Time (p09p01a1): 1 shut, 18 it opens, 3 open; Primal Dialga on its
    # cliff (v19p02a1): 1 breathing, 20 it rears up, 18 it roars, 3 roaring; its charge (v19p05a1)
    "SKY_OBJ_PASSAGE_OF_TIME": {1: 1, 18: 4, 3: 9}, "SKY_OBJ_DIALGA_SHADOW": {1: 1, 18: 4, 3: 9, 20: 6},
    "SKY_OBJ_DIALGA_CHARGE": {9: 25, 17: 3},
    # m15a0602's sparkles: 17 once
    **{f"SKY_OBJ_CRYSTAL_VIEW_{n}": {17: 3} for n in (1, 2, 3, 4)},
    # the carving's flash out to sea (p11p01a2): 17 the sparkle, orb and beam, once (3: 0x1000)
    "SKY_OBJ_P11P01A2": {17: 3},
    # chapter 18's beam of light (v23p04a1): 17 it shoots down (once), 2 it holds (loop), 19 it
    # thins away (once)
    "SKY_OBJ_V23P04A1": {17: 3, 2: 2, 19: 5},
    "SKY_OBJ_V23P04A2": {19: 5},   # the swimmer, nearer
}
EFFECTS_NO_PICTURE = {"TWO_ARROWS_AT_SIDE_LEFT", "TWO_ARROWS_AT_SIDE_RIGHT"}
# EoS effects drawn from EoS's own sprites (tools/make_sky_eos_effects.py)
SKY_ACTOR_EFFECTS = {"EATING", "EATING_SLOW", "APPLE_ON_HEAD",
                     # chapter 5's Hot Spring: the bathers, at EoS's attach point 4 (the feet)
                     "STUCK_IN_YELLOW_WATER", "STUCK_IN_YELLOW_WATER_DEEP", "STUCK_IN_YELLOW_WATER_MEDIUM",
                     "STUCK_IN_YELLOW_WATER_MEDIUM2", "STUCK_IN_YELLOW_WATER_DEEP2"}
SKY_EFFECT_DY = {3: 8, 4: -8}
# numeric EoS actor effects (no EFFECT_* name in the script): id -> SKY_EFFECT_* name
NUMERIC_ACTOR_EFFECTS = {646: "LAPRAS_RIPPLE", 664: "LAPRAS_RIPPLE_GOLD"}
EFFECTS_NONE = {"EATING", "EATING_SLOW", "APPLE_ON_HEAD"}

# EoS common coroutines (ExecuteCommon / CallCommon) -> Red common script, or a
# list of commands (EoS's own definition in SCRIPT/COMMON/unionall.ssb)
COROS = {
    "JUMP_HAPPY_FUNC": "JUMP_HAPPY_FUNC", "JUMP_SURPRISE_FUNC": "JUMP_SURPRISE_FUNC",
    "JUMP_ANGRY_FUNC": "JUMP_ANGRY_FUNC", "LOOK_AROUND_FUNC": "LOOK_AROUND_FUNC",
    "LOOK_AROUND_DOWN_FUNC": "LOOK_AROUND_DOWN_FUNC", "LOOK_AROUND_RIGHT_FUNC": "LOOK_AROUND_RIGHT_FUNC",
    "LOOK_AROUND_LEFT_FUNC": "LOOK_AROUND_LEFT_FUNC", "WAKEUP_FUNC": "WAKEUP_FUNC",
    "INIT_SLEEP_FUNC": "INIT_SLEEP_FUNC",
    "HEAD_SHAKE_FUNC": ["ROTATE_RELATIVE 2 1 DIR_TRANS_SPINRIGHT1", "WAIT 2", "ROTATE_RELATIVE 2 2 DIR_TRANS_SPINLEFT2",
                        "WAIT 2", "ROTATE_RELATIVE 2 1 DIR_TRANS_SPINRIGHT2", "WAIT 2", "ROTATE_RELATIVE 2 2 DIR_TRANS_SPINLEFT1"],
    "EXPLANATION_FUNC": ["SELECT_ANIMATION 5", "WAIT 45", "SELECT_ANIMATION 2", "WAIT 30"],
    "LOOK_AROUND_FAST_FUNC": ["ROTATE_RELATIVE 1 1 DIR_TRANS_SPINRIGHT2", "WAIT 5", "ROTATE_RELATIVE 1 2 DIR_TRANS_FLIP",
                              "WAIT 15", "ROTATE_RELATIVE 1 1 DIR_TRANS_FLIP", "WAIT 5", "ROTATE_RELATIVE 1 2 DIR_TRANS_SPINLEFT2"],
}

# EoS script variables -> Red's (include/constants/event_flag.h) or the sky
# build's (include/sky_story.h)
VARS = {"CARRY_GOLD": "GOLD", "BANK_GOLD": "BANK_GOLD", "SCENARIO_MAIN_BIT_FLAG": "SKY_SCENARIO_MAIN_BIT_FLAG",
        # chapter 12's crystals (include/sky_story.h: Red's EVENT_ORNAMENT_01 .. 03)
        "CRYSTAL_COLOR_01": "SKY_CRYSTAL_COLOR_1", "CRYSTAL_COLOR_02": "SKY_CRYSTAL_COLOR_2",
        "CRYSTAL_COLOR_03": "SKY_CRYSTAL_COLOR_3",
        # the story's bag level (include/sky_story.h: Red's EVENT_ORNAMENT_04; src/items.c GetBagCapacity)
        "SCENARIO_BALANCE_FLAG": "SKY_SCENARIO_BALANCE_FLAG"}
# EoS $SCENARIO_MAIN_BIT_FLAG bits that sit elsewhere on the GBA (include/sky_story.h): bit 12
# (Marowak Dojo's first visit seen) is the GBA's SKY_DEMO_FLAG_DONE
BIT_FLAGS = {12: "SKY_DOJO_FLAG_SEEN"}
# EoS variables with nothing to do on the GBA: setting them does nothing
VARS_DROPPED = {"PERFORMANCE_PROGRESS_LIST": "unlocks EoS menus", "COMPULSORY_SAVE_POINT": "EoS's bed save point",
                # chapter 3
                "REQUEST_CLEAR_COUNT": "EoS's count of jobs done (its job list)",
                "SPECIAL_EPISODE_OPEN": "special episodes",
                "SCENARIO_TALK_BIT_FLAG": "EoS's talked-to flags: the free roam's NPCs keep none"}
# EoS variables the GBA can't ask: a switch on one takes this case
VARS_FIXED = {"CONFIG_COLOR_KIND": (0, "the quiz's colour, which Red's quiz does not ask")}
# EoS-only items -> the closest Red item (EoS item name pattern, Red item, its name)
# EoS items Red does not have -> (a pattern of the EoS name, Red's item, Red's name): the
# scene gives Red's and says its name. Nectar (chapter 4's good sentry duty) raises the
# team's IQ: Red's Wonder Gummi raises IQ.
ITEM_SUBST = [(r" Bow$", "ITEM_FRIEND_BOW", "Friend Bow"), (r"^Nectar$", "ITEM_WONDER_GUMMI", "Wonder Gummi")]
RED_VARS = set(re.findall(r"^\s*/\* 0x[0-9a-f]+ \*/ ([A-Z][A-Z0-9_]+)",
                          (ROOT / "include" / "constants" / "event_flag.h").read_text(), re.M))

ME = {1: 200, 2: 201, 3: 202, 4: 203, 5: 204, 6: 205, 7: 207, 8: 210, 9: 212, 10: 214, 11: 217, 12: 215, 13: 219}

# EoS se ids chapter 1 maps to a different Red id than the first one listed
SE_PREFER = {0x230B: 457}

TEXT_TAGS = {"K": "{WAIT_PRESS}", "CN": "{CENTER_ALIGN}", "hero": "{NAME_0}", "partner": "{NAME_1}",
             "player": "{NAME_0}", "team:": "{TEAM_NAME}", "CR": "",
             "MP": ",", "M:S0": "{POKE}", "W:30": "",   # [MP] the thousands mark, [M:S0] the Poké coin
             # EoS's button glyphs in its help texts (chapter 3's free roam): the GBA's buttons
             "M:B2": "A", "M:B4": "START", "M:B7": "A"}

# EoS's text colours the GBA shows (measured in melonDS: [CS:I] item names are pink,
# [CS:G] money amounts cyan): the colour's {COLOR}, and its [CR] -> {RESET}. The
# other colours ([CS:N] names, [CS:K] shops, [CS:P] places) are left out.
TEXT_COLORS = {"I": "{COLOR PINK}", "G": "{COLOR CYAN}"}

# The hero's and partner's EoS ground animations past Red's table (62-76: lying in
# bed, waking, eating...) are in EOS_RED_ANIM, as for any actor: every hero /
# partner choice carries EoS's ground groups 13-27 (SkyChapter2.md, "Hero and
# partner"). 62 (lying asleep) is Red's id 30 for them; anyone else sleeps with
# Red's sleep pose (6). Red ids whose value loops (0x800): WaitAnimation on them
# would wait for ever, so it becomes a WAIT.
HERO_SLEEP_ANIM = 30
RED_ANIM_LOOPS = {1, 4, 5, 6, 9, 20, 21, 30, 31, 32, 33, 34, 35, 36, 37, 38, 43, 49, 51, 52, 53}


def ival(e):
    return e[1] if e and e[0] == "num" else None


def speed256(v) -> int:
    return int(round(float(v) * 256))


# ---------------------------------------------------------------- sound tables

def _se_tables():
    sys.path.insert(0, str(ROOT / "tools" / "eos_music"))
    try:
        import sky_red_se_map as m
        inv = {}
        for red, (eos, _) in sorted(m.SE_MAP.items()):
            inv.setdefault(eos, red)
        inv.update(SE_PREFER)
    except Exception:  # pragma: no cover
        inv = {}
    names = {}
    for line in (ROOT / "include" / "sky_story.h").read_text().splitlines():
        mm = re.match(r"#define (SE_SKY_[A-Z0-9_]+)\s+(\d+)", line)
        if mm:
            names[int(mm.group(2))] = mm.group(1)
    return inv, names


SE_TO_RED, SE_SKY_NAMES = _se_tables()


# ---------------------------------------------------------------- loading

def find_script(rom, name: str) -> str:
    """'m02a0101' or 'SCRIPT/G01P01B/m02a0101' -> the .ssb path in the ROM."""
    if "/" in name:
        return name if name.endswith(".ssb") else name + ".ssb"
    hits = []

    def walk(folder, prefix):
        for f in folder.files:
            yield prefix + f
        for n, sub in folder.folders:
            yield from walk(sub, prefix + n + "/")
    for p in walk(rom.filenames, ""):
        if p.startswith("SCRIPT/") and p.split("/")[-1] == name + ".ssb":
            hits.append(p)
    if not hits:
        raise SystemExit(f"{name}: no SCRIPT/*/{name}.ssb in the ROM")
    if len(hits) > 1:
        raise SystemExit(f"{name}: several scripts ({', '.join(hits)}); give the full path")
    return hits[0]


class Rom:
    """The EoS ROM through skytemple-files (only read)."""

    def __init__(self, path):
        import ndspy.rom
        from skytemple_files.common.util import get_ppmdu_config_for_rom
        self.rom = ndspy.rom.NintendoDSRom.fromFile(str(path))
        self.cfg = get_ppmdu_config_for_rom(self.rom)
        self._se = None

    def load(self, name: str):
        from skytemple_files.common.types.file_types import FileType
        from skytemple_files.script.ssb.handler import SsbHandler
        path = find_script(self.rom, name)
        ssb = SsbHandler.deserialize(self.rom.getFileByName(path), self.cfg)
        text, _ = ssb.to_explorerscript()
        ssa = FileType.SSA.deserialize(self.rom.getFileByName(path[:-4] + ".ssa"), self.cfg.script_data)
        return text, ssa_json(ssa, path)

    def se_name(self, se: int):
        if self._se is None:
            try:
                import sedl
                self._se = {k: v.name for k, v in sedl.load_all(self.rom).items()}
            except Exception:
                self._se = {}
        return self._se.get(se)


def _pos(p):
    return dict(x=p.x_relative, y=p.y_relative, xo=p.x_offset, yo=p.y_offset)


def ssa_json(ssa, path: str) -> dict:
    """The parts of an .ssa the translator reads, as JSON."""
    layers = []
    for layer in ssa.layer_list:
        layers.append(dict(
            actors=[dict(name=a.actor.name, dir=a.pos.direction.name if a.pos.direction else None,
                         script=a.script_id, **_pos(a.pos)) for a in layer.actors],
            objects=[dict(name=o.object.unique_name.upper(), kind=o.object.name, w=o.hitbox_w, h=o.hitbox_h,
                          dir=o.pos.direction.name if o.pos.direction else None, script=o.script_id, **_pos(o.pos))
                     for o in layer.objects],
            performers=[dict(type=p.type, w=p.hitbox_w, h=p.hitbox_h, **_pos(p.pos)) for p in layer.performers],
        ))
    parts = path.split("/")
    return dict(level=parts[1], script=parts[-1][:-4], layers=layers)


# ---------------------------------------------------------------- the scene model

def tiles(v: int, off: int) -> str:
    return f"{v}.5" if off >= 2 else str(v)


class Entity:
    """An actor or object of one SSA layer: one GBA lives / object and its script."""

    def __init__(self, tr, layer, idx, d, is_object):
        self.tr, self.layer, self.d, self.is_object = tr, layer, d, is_object
        self.eos = d["name"]
        if is_object:
            base = d.get("kind", d["name"].lower().rsplit("_", 1)[0])
            self.kind = OBJECTS.get(base, f"SKY_OBJ_{base.upper()}")
            self.npc = None
            self.sname = f"g{tr.group}_s{layer}_obj{idx}_{base}"
        else:
            base = self.eos.replace("NPC_S_", "NPC_")
            npc, self.kind = ACTORS.get(base, (re.sub(r"^NPC_", "", base), f"SKY_LIVES_{re.sub(r'^NPC_', '', base)}"))
            self.npc = tr.npc_slot(npc)
            self.sname = f"g{tr.group}_s{layer}_{npc.lower()}"
        # walks are worked out from the SSA tile without its half-tile offset (as chapter 1 did)
        self.px, self.py = d["x"] * 8, d["y"] * 8
        self.facing = DIRS.get(d.get("dir") or "", "SOUTH")
        self.cmd_cue = self.done_cue = None
        self.batches = []          # [Batch]
        self.own = []              # rows of its own coroutine (def N for actor X)
        self.table = False         # dispatch-table mode (commands from inside branches)
        self.idle = False          # known to be waiting for its next command
        self.spawned = self.destroyed = False
        self.has_own = False       # runs its own coroutine (def N for actor X)

    def cues(self):
        if self.cmd_cue is None:
            self.cmd_cue, self.done_cue = self.tr.new_cue(), self.tr.new_cue()


class Batch:
    def __init__(self, ent, k):
        self.ent, self.k = ent, k
        self.rows = []
        self.open = True
        self.waited = False
        self.alert = False         # the station may ALERT (the entity is known to be waiting)


class Dispatch:
    """The station's row that starts a batch (decided once the scene is read)."""

    def __init__(self, batch):
        self.batch = batch

    def render(self):
        b, e = self.batch, self.batch.ent
        who = e.npc or e.eos
        if e.table:
            return f"AWAIT_CUE_COND {e.cmd_cue} {b.k}   # -> {who}: batch {b.k}"
        if b.alert:
            return f"ALERT_CUE {e.cmd_cue}   # -> {who}"
        return f"AWAIT_CUE_COND {e.cmd_cue} 0   # -> {who} (waits until it is ready)"


class Script:
    def __init__(self, name):
        self.name = name
        self.rows = []
        self.labels = 1000

    def label(self):
        self.labels += 1
        return self.labels


class Translator:
    def __init__(self, text, ssa, group=0, rom=None, notes=None, chapter=None, sector=None):
        self.chapter_n = chapter    # 3 / 4 / 5 / 6: chapter 3's station gs181 / 4's gs182 / 5's gs184 / 6's gs185 (maps, card, dungeons)
        self.sector_n = sector      # EoS's supervision_ExecuteActingSub(..., sector): switch (sector())
        self.mod = X.parse(text)
        self.ssa = ssa
        self.group = group
        self.rom = rom
        self.level = ssa.get("level", "")
        self.name = ssa.get("script", "")
        self.notes = notes if notes is not None else []
        inject = {3: INJECT_CH3, 4: INJECT_CH4, 6: INJECT_CH6, 7: INJECT_CH6B}.get(self.chapter_n, {})
        if self.name in inject:
            # actors EoS's scene finds on the map (the free roam's) and its SSA does not place
            ssa = json.loads(json.dumps(ssa))
            for li, a in inject[self.name]:
                ssa["layers"][li]["actors"].append(dict(a, xo=a.get("xo", 0), yo=a.get("yo", 0), script=-1))
            self.ssa = ssa
        self.slots = {}            # NPC define -> slot (shared by the file: see SceneFile)
        self.cue = 63
        self.station = Script(f"g{group}_s0_station")
        self.ents = []             # every Entity
        self.layers = []           # [ [Entity] ]
        for li, layer in enumerate(ssa["layers"]):
            row = []
            for i, a in enumerate(layer["actors"]):
                if re.fullmatch(r"UNIT_NPC\d", str(a.get("name"))):
                    continue      # EoS's other team members: the GBA team is the hero and the partner
                row.append(Entity(self, li, i, a, False))
            for i, o in enumerate(layer["objects"]):
                row.append(Entity(self, li, i, o, True))
            self.layers.append(row)
            self.ents += row
        # chapter 1's storm cloud (GROUND/v01p07b1.wan) is SKY_STORM_BOLT (src/sky_storm.c), not an object
        self.storm_objs = {e.eos for e in self.ents if e.is_object and str(e.d.get("kind", "")).lower() == "v01p07b1"}
        if self.storm_objs:
            self.ents = [e for e in self.ents if e.eos not in self.storm_objs]
            self.layers = [[e for e in row if e.eos not in self.storm_objs] for row in self.layers]
        self.perf_layers = [layer.get("performers", []) for layer in ssa["layers"]]
        # state of the main routine
        self.speaker = None        # NPC define or None
        self.placed = {}           # NPC define -> last placement
        self.camera = None         # ("perf", (x, y)) / ("ent", Entity)
        self.perf_pos = {}         # performer index -> (x, y) pixels
        self.perf_move = None      # (index, the frame its move ends)
        self.now = 0               # frames since the start, as far as the station knows (messages count 0)
        self.screen = "black"      # black / white / shown
        self.faded_in = False
        self.cg_open = None        # (name, rows index) a second-screen picture waiting for its frames
        self.items = {}            # item_Set slots
        self.todo = 0
        self.translated = 0
        self.depth = 0             # inside a branch / loop of the main routine
        self.after_label = False
        self.lock_users = set()    # Lock numbers some coroutine waits on
        self.used = set()          # names that may not exist yet (type, name)
        # chapter 4's scenes are translated as chapter 3's (the town era), on their own maps
        self.chapter4 = self.chapter_n == 4
        self.chapter5 = self.chapter_n == 5
        self.chapter6 = self.chapter_n == 6
        self.chapter6b = self.chapter_n == 7
        self.chapter7 = self.chapter_n == 8
        self.chapter8 = self.chapter_n == 9
        self.chapter3 = self.chapter_n in (3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, GRAD_CHAPTER, SKY_PEAK_CHAPTER, CAFE_CHAPTER)
        self.chapter2 = self.name.startswith(("m02", "c00")) and not self.chapter3
        self.main_cg = None        # [CG, frames, rows, index]: a main-screen level shown as a CG
        self.banner = False        # back_SetBanner2's fade in / wait / fade out follow

    # -- small helpers
    def new_cue(self):
        self.cue += 1
        if self.cue > 127:
            raise SystemExit(f"{self.name}: out of cues")
        return self.cue

    def npc_slot(self, npc):
        if npc not in self.slots:
            self.slots[npc] = len(self.slots)
        return npc

    def use(self, kind, name):
        self.used.add((kind, name))
        return name

    def ent(self, name, kind="actor"):
        """The entity a script name refers to (the one on the map now, else the first)."""
        nm = re.sub(r"^(ACTOR_|OBJECT_)", "", str(name))
        cands = [e for e in self.ents if e.eos == nm and e.is_object == (kind == "object")]
        if not cands and nm in ENT_STAND_INS:
            # the SSA places a stand-in for the actor the script names (m03d0312: Kecleon)
            cands = [e for e in self.ents if e.eos == ENT_STAND_INS[nm] and e.is_object == (kind == "object")]
        live = [e for e in cands if e.spawned and not e.destroyed]
        return (live or cands or [None])[-1]

    def todo_row(self, s, rows, why=""):
        self.todo += 1
        rows.append(f"# TODO eos: {s.src}" + (f"   ({why})" if why else ""))

    def lives_kind(self, name):
        nm = re.sub(r"^ACTOR_", "", str(name)).replace("NPC_S_", "NPC_")   # NPC_S_*: the same Pokémon
        if nm in ("PLAYER", "PLAYER_HERO"):   # EoS ACTOR_PLAYER_HERO (m14a0903): the hero
            return "LIVES_KIND_PLAYER"
        if nm == "ATTENDANT1":
            return "LIVES_KIND_PARTNER"
        if nm.startswith("PLAYER_"):   # EoS ACTOR_PLAYER_BIPPA (m15b1101): that guild member
            nm = "NPC_" + nm[len("PLAYER_"):]
        return ACTORS.get(nm, (None, f"SKY_LIVES_{re.sub(r'^NPC_', '', nm)}"))[1]

    def who(self, name):
        nm = re.sub(r"^ACTOR_", "", str(name)).replace("NPC_S_", "NPC_")
        if nm in ("TALK_MAIN", "TALK_SUB"):
            return None
        npc = ACTORS.get(nm, (re.sub(r"^NPC_", "", nm), None))[0]
        return self.npc_slot(npc)

    # -- text
    def text(self, e, rows=None):
        if e is None:
            return ""
        if e[0] == "text":
            s = e[1].get("english", "")
        elif e[0] == "str":
            s = e[1]
        else:
            return ""
        return self.convert_text(s, rows)

    def convert_text(self, s, rows=None):
        unknown = []
        colour = [False]   # a TEXT_COLORS colour is open: its [CR] resets it

        def tag(m):
            t = m.group(1)
            if t == "CR" and colour[0]:
                colour[0] = False
                return "{RESET}"
            if t in TEXT_TAGS:
                if t in ("hero", "player"):
                    self.need_name("PLAYER")
                if t == "partner":
                    self.need_name("PARTNER")
                return TEXT_TAGS[t]
            if re.fullmatch(r"CS:.", t):
                colour[0] = t[3] in TEXT_COLORS
                return TEXT_COLORS.get(t[3], "")   # items and money; other colours left out
            if re.fullmatch(r"W:\d+", t):
                return ""        # a pause inside the line (EoS [W:n]): the GBA prints on
            mm = re.fullmatch(r"c_(kind|name):(.+)", t)
            if mm:
                who = self.who(mm.group(2))
                if who is None:
                    unknown.append(t)
                    return ""
                self.need_name(who)
                return "{" + ("POKEMON_" if mm.group(1) == "kind" else "NAME_") + f"@{who}@" + "}"
            mm = re.fullmatch(r"s_item:(\d+)", t)
            if mm:
                item = self.items.get(int(mm.group(1)))
                return f"{{ITEM:{item}}}"   # replaced below with the item's name
            unknown.append(t)
            return ""
        out = re.sub(r"\[([^\]]*)\]", tag, s)
        for nm in getattr(self, "item_names", {}).values():   # EoS-only items: the Red item's name
            for pat, _, red_name in ITEM_SUBST:
                if nm and re.search(pat, nm) and nm in out:
                    out = out.replace(nm, red_name)
        out = re.sub(r"\{ITEM:(\w+)\}", lambda m: self.item_name(m.group(1)), out)
        out = out.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n")
        if unknown and rows is not None:
            self.todo += 1
            rows.append(f"# TODO eos: text tags left out: {', '.join('[' + u + ']' for u in unknown)}")
        return out

    def item_name(self, item):
        names = getattr(self, "item_names", {})
        try:
            return names.get(int(item), f"item {item}")
        except ValueError:
            return f"item {item}"

    def need_name(self, npc):
        """A text names an actor: the station binds the name if the actor is not on the map."""
        self.named = getattr(self, "named", set())
        self.named.add(npc)

    # -- sounds, music, places
    def se(self, n, rows):
        red = SE_TO_RED.get(n)
        if red is not None:
            return SE_SKY_NAMES.get(red, str(red)), f"EoS se_Play({n})"
        nm = self.rom.se_name(n) if self.rom else None
        name = "SE_SKY_" + (re.sub(r"^SE_NUM_", "", nm) if nm else f"EOS_{n:04X}")
        self.use("se", name)
        return name, f"EoS se_Play({n}) = {nm or hex(n)}: not converted yet"

    def music(self, e):
        n = e[1] if e[0] == "name" else str(ival(e))
        if n in MUSIC:
            return MUSIC[n]
        mus = "SKY_" + re.sub(r"^BGM_", "", n)
        self.use("music", "MUS_" + mus)
        return mus

    def map_of(self, level):
        lv = re.sub(r"^LEVEL_", "", level)
        if self.chapter2 and lv in LEVELS_CH2:
            return LEVELS_CH2[lv]
        if self.chapter4 and lv in LEVELS_CH4:
            self.use("map", "MAP_" + LEVELS_CH4[lv])
            return LEVELS_CH4[lv]
        if self.chapter5 and lv in LEVELS_CH5:
            self.use("map", "MAP_" + LEVELS_CH5[lv])
            return LEVELS_CH5[lv]
        if self.chapter6 and lv in LEVELS_CH6:
            self.use("map", "MAP_" + LEVELS_CH6[lv])
            return LEVELS_CH6[lv]
        if self.chapter6b and lv in LEVELS_CH6B:
            self.use("map", "MAP_" + LEVELS_CH6B[lv])
            return LEVELS_CH6B[lv]
        if self.chapter7 and lv in LEVELS_CH7:
            self.use("map", "MAP_" + LEVELS_CH7[lv])
            return LEVELS_CH7[lv]
        own = LEVELS_CHAPTER.get(self.chapter_n, {})
        if lv in own:
            self.use("map", "MAP_" + own[lv])
            return own[lv]
        if self.chapter3 and lv in LEVELS_CH3:
            self.use("map", "MAP_" + LEVELS_CH3[lv])
            return LEVELS_CH3[lv]
        if lv in LEVELS:
            m = LEVELS[lv]
            if not lv.startswith(("V01", "D01", "G01P01B2")):
                self.use("map", "MAP_" + m)
            return m
        self.use("map", "MAP_SKY_" + lv)
        return "SKY_" + lv

    def cg_of(self, level):
        lv = re.sub(r"^LEVEL_", "", level)
        if lv in CGS:
            return CGS[lv]
        self.use("cg", "SKY_CUTAWAY_" + lv)
        return (lv, None)

    # ------------------------------------------------------------ routing

    def batch_rows(self, ent):
        """The rows a command for `ent` goes to: its open batch (started here if none)."""
        if ent.batches and ent.batches[-1].open:
            return ent.batches[-1].rows
        ent.cues()
        b = Batch(ent, len(ent.batches) + 1)
        if (self.depth or self.after_label) and not ent.has_own:
            ent.table = True
        b.alert = ent.idle or ent.has_own   # its own coroutine runs: never block on it
        b.t0 = self.now
        ent.idle = False
        ent.batches.append(b)
        self.station.rows.append(Dispatch(b))
        return b.rows

    def close_batches(self):
        """The station is about to wait: what it sent its actors so far starts now."""
        for e in self.ents:
            if e.batches and e.batches[-1].open:
                e.batches[-1].open = False

    def freeze(self):
        """A branch or a label: what was sent before it is not waited for inside it (the other
        path would leave the actor waiting to report)."""
        self.close_batches()
        for e in self.ents:
            if e.batches:
                e.batches[-1].frozen = True

    def wait_for(self, ent, rows):
        if not ent.batches or ent.batches[-1].waited:
            rows.append(f"# eos: WaitExecuteLives({ent.eos}): nothing to wait for")
            return
        if ent.has_own:
            rows.append(f"# eos: WaitExecuteLives({ent.eos}): it runs its own coroutine, not waited for")
            return
        if getattr(ent.batches[-1], "frozen", False):
            rows.append(f"# eos: WaitExecuteLives({ent.eos}): sent before a branch, not waited for here")
            return
        b = ent.batches[-1]
        b.open = False
        b.waited = True
        ent.idle = not ent.table
        self.now = max(self.now, b.t0 + sum(est_frames(r) for r in b.rows))
        rows.append(f"AWAIT_CUE {ent.done_cue}   # <- {ent.npc or ent.eos} done")

    # ------------------------------------------------------------ the routines

    def run(self):
        main = self.mod.routine("0")
        if main is None:
            raise SystemExit(f"{self.name}: no def 0")
        for r in self.mod.routines:
            for s in walk(r.body):
                if s.kind == "call" and s.name == "Lock" and r.id != "0":
                    self.lock_users.add(ival(s.args[0]))
            if r.id != "0" and r.target and r.target[0] in ("actor", "object"):
                for e in self.ents:
                    if e.eos == re.sub(r"^(ACTOR_|OBJECT_)", "", str(r.target[1])):
                        e.has_own = True
        # "hand-over" locks: an actor's own coroutine ends with `Lock(n); hold;` and the main
        # routine waits for it there (WaitLockLives(n, X)) and never unlocks it, then gives it
        # commands itself. The actor signals n (AWAIT_CUE_COND) and goes on to the station's
        # commands; the station waits for n (AWAIT_CUE) and from then on dispatches as to any actor.
        unlocked = {ival(s.args[0]) for s in walk(main.body) if s.kind == "call" and s.name == "Unlock"}
        self.handover = set()
        for r in self.mod.routines:
            if r.id == "0":
                continue
            b = r.body
            for i in range(len(b) - 1):
                if (b[i].kind == "call" and b[i].name == "Lock" and b[i + 1].kind == "ctrl"
                        and b[i + 1].name == "hold" and ival(b[i].args[0]) not in unlocked):
                    self.handover.add(ival(b[i].args[0]))
        st = self.station.rows
        st += ["SET_PLACE_MODE 1", "FADE_OUT wait=TRUE frames=0"]
        if (self.chapter_n or 0) >= 24 and getattr(self, "prev_screen", "").startswith("white"):
            # EoS's screen_FadeIn takes the last scene's white off; Red's FADE_IN does not
            kind = "PALUTIL_KIND_01" if self.prev_screen == "white_all" else "PALUTIL_KIND_05"
            st.append(f"FLASH_FROM wait=TRUE kind={kind} frames=0 color=RGB_U32(0xFF, 0xFF, 0xFF)   # (the last scene's white)")
        if self.chapter3 and self.layers and not any(t.kind == "call" and t.name == "back_SetGround"
                                                     for t in walk(main.body)):
            # a scene that goes on on the map as it is (the free roam's or the last scene's): the GBA
            # loads it again. Its layer 0 is who is there: shown at once, or by its supervision_Acting(0)
            st.append(f"SELECT_MAP {self.map_of(self.level)}   # EoS: the scene goes on on the map as it is")
            if any(t.kind == "call" and t.name == "supervision_Acting" and t.args and ival(t.args[0]) == 0
                   for t in walk(main.body)):
                self.pending_fade_in = True
            else:
                st.append("SELECT_ENTITIES group=-1 sector=0   # (its layer 0: who is there)")
                for e in self.layers[0]:
                    e.spawned = True
                st += ["FADE_IN wait=TRUE frames=0", "SET_PLACE_MODE 4"]
                self.faded_in, self.screen = True, "shown"
        elif self.layers and not any(t.kind == "call" and t.name in ("back_SetGround", "supervision_Acting")
                                     for t in walk(main.body)):
            # a scene that goes on on the map as it is (m02a0301): its layer 0 is what is there
            st += [f"SELECT_MAP {self.map_of(self.level)}   # EoS: the scene goes on on the map as it is",
                   "SELECT_ENTITIES group=-1 sector=0   # (its layer 0: who is there)"]
            for e in self.layers[0]:
                e.spawned = True
            st += ["FADE_IN wait=TRUE frames=0", "SET_PLACE_MODE 4"]
            self.faded_in, self.screen = True, "shown"
        self.block(main.body, None, st)
        self.close_batches()
        self.flush_cg(st)
        if not st or not isinstance(st[-1], str) or not st[-1].startswith(("RET", "HALT", "JUMP_LABEL")):
            st.append("RET")
        # the actors' own coroutines
        for r in self.mod.routines:
            if r.id == "0" or r.kind != "def":
                continue
            if r.target and r.target[0] in ("actor", "object"):
                e = self.ent(r.target[1], r.target[0])
                if e is None:
                    self.notes.append(f"{self.name}: def {r.id} for {r.target[0]} {r.target[1]}: not on the map")
                    continue
                rows = []
                self.block(r.body, e, rows, own=True)
                e.own = rows
            else:
                self.notes.append(f"{self.name}: def {r.id} {r.target}: not translated")
                self.todo += 1
        if (self.chapter_n or 0) >= 24:
            # a handover the station never waits for would leave its cue locked for the
            # rest of the chapter: the next scene's handshake on that number then hangs
            awaited = {str(x).split()[1] for x in self.station.rows if str(x).startswith("AWAIT_CUE ")}
            for e in self.ents:
                own = getattr(e, "own", None)
                for i, x in enumerate(own or []):
                    if "hold: the station takes over" in str(x) and str(x).split()[1] not in awaited:
                        own[i] = "HALT   # EoS: it holds (the station never takes over)"

    def block(self, stmts, me, rows, own=False):
        """Translate statements. me: None (the station), or the entity whose own coroutine this is."""
        if me is None and (self.chapter_n or 0) >= 24:
            stmts = without_preloads(stmts)
        i = 0
        while i < len(stmts):
            s = stmts[i]
            nxt = stmts[i + 1:]
            try:
                self.stmt(s, me, rows, nxt)
            except Exception as ex:  # a translator bug must not lose the line
                self.todo_row(s, rows, f"translator error: {ex}")
            i += 1

    def stmt(self, s, me, rows, nxt):
        k = s.kind
        if self.banner and me is None:
            if k == "call" and (s.name in ("screen_FadeIn", "screen_FadeOut", "screen_FadeInAll", "screen_FadeOutAll",
                                           "Wait", "back_SetEffect")
                                or (s.name == "CallCommon" and "CORO_FADE_OUT_ALL_" in s.src)):
                # m14a0901 fades the card in and out with screen_FadeInAll / FadeOutAll: the card
                # is shown by the map load (SKY_CHAPTER_CARD), whose fades are its own; fading
                # the screen in here would show the map before its camera is set (top-left)
                rows.append(f"# eos: {s.src} (the chapter card's)")
                return
            self.banner = False
        if k == "label":
            n = int(re.sub(r"\D", "", s.name) or 0)
            if me is None:
                self.freeze()
                self.after_label = True
            rows.append(("LABEL", n))
            return
        if k == "jump":
            n = int(re.sub(r"\D", "", s.name) or 0)
            if me is None:
                self.freeze()
            rows.append(f"JUMP_LABEL {n}")
            return
        if k == "ctrl":
            if s.name in ("end", "return") and me is None:
                self.close_batches()
                self.flush_cg(rows)
                if getattr(self, "text_faded", False):
                    rows.append("FADE2_IN wait=TRUE frames=0   # the text layer back for the next scene")
                rows.append("RET")
            elif s.name in ("end", "return"):
                rows.append("END_DELETE" if s.name == "end" else "RET")
            elif s.name == "hold" and me is not None and getattr(me, "handed_over", False):
                rows.append("# eos: hold (handed over to the station: its commands follow)")
            elif s.name == "hold":
                rows.append("HALT")
            elif s.name in ("break", "continue"):
                pass   # the switch / forever translation jumps on its own
            elif s.name == "break_loop" and getattr(self, "loops", None):
                rows.append(f"JUMP_LABEL {self.loops[-1]}")
            else:
                self.todo_row(s, rows)
            return
        if k == "forever":
            top = self.label_for(me)
            out = self.label_for(me)
            self.loops = getattr(self, "loops", []) + [out]
            rows.append(("LABEL", top))
            self.depth += 1
            if me is None:
                self.freeze()
            self.block(s.body, me, rows)
            if me is None:
                self.freeze()
            self.depth -= 1
            rows.append("WAIT 1   # (a forever loop)")
            rows.append(f"JUMP_LABEL {top}")
            rows.append(("LABEL", out))
            self.loops.pop()
            return
        if k == "with":
            ent = self.ent(s.target[1], s.target[0])
            for b in s.body:
                if b.kind == "call":
                    b.target = s.target
                    self.stmt(b, me, rows, [])
                elif b.kind == "ctrl" and b.name == "hold" and ent is not None:
                    self.emit(ent, me, rows, "HALT")
                else:
                    self.todo_row(b, rows)
            return
        if k == "if":
            return self.if_stmt(s, me, rows)
        if k == "switch":
            return self.switch(s, me, rows, nxt)
        if k == "textswitch":
            return self.message(s, me, rows, nxt)
        if k == "assign":
            return self.assign(s, rows)
        if k == "call":
            return self.call(s, me, rows, nxt)
        self.todo_row(s, rows)

    def label_for(self, me):
        if me is None:
            return self.station.label()
        me.labels = getattr(me, "labels", 2000) + 1
        return me.labels

    # -- conditions
    def cond_jumps(self, c, label):
        """Rows that jump to label when c holds, or None if c can't be translated."""
        if c[0] == "bin" and c[1] == "||":
            a, b = self.cond_jumps(c[2], label), self.cond_jumps(c[3], label)
            return None if a is None or b is None else a + b
        if c[0] == "bin" and c[2][0] == "scn" and c[3][0] == "list":
            var = c[2][1][1].lstrip("$")
            a, b = (ival(x) for x in c[3][1])
            op = {"==": "JUMPIF_SCENE_EQ", "<": "JUMPIF_SCENE_LT", ">": "JUMPIF_SCENE_GT"}.get(c[1])
            if op:
                return [f"{op} {var} {a} {b} {label}   # EoS scenario numbers"]
            if c[1] == ">=" and b > 0 and self.chapter_n == SKY_PEAK_CHAPTER:
                # Sky Peak's "have we climbed past here?": first visits take the else branch
                return [f"JUMPIF_SCENE_GT {var} {a} {b - 1} {label}   # EoS scenario numbers (>= {b})"]
        if c == ("name", "variation"):
            return []        # EoS's "variation" run (the demo version): never in the story
        if c[0] == "bin" and c[1] == "==" and c[2][0] == "var" and ival(c[3]) is not None:
            return [f"JUMPIF_EQUAL {self.var(c[2][1])} {ival(c[3])} {label}"]
        if c[0] == "index" and c[1][0] == "var" and ival(c[2]) is not None:
            return [f"JUMPIF_ARRAY {self.var(c[1][1])} {self.bit(c[1][1], ival(c[2]))} {label}"]
        return None

    def bit(self, v, i):
        """The GBA index of element i of EoS array v (BIT_FLAGS)."""
        return BIT_FLAGS.get(i, i) if v.lstrip("$") == "SCENARIO_MAIN_BIT_FLAG" else i

    def var(self, v):
        n = v.lstrip("$")
        if n in VARS:
            if VARS[n].startswith("SKY_"):
                self.use("var", VARS[n])
            return VARS[n]
        if n not in RED_VARS:
            self.use("var", n)
        return n

    def if_stmt(self, s, me, rows):
        end = self.label_for(me)
        branches = [(s.cond, s.body)] + list(s.elifs)
        labels = [self.label_for(me) for _ in branches]
        if me is None:
            self.freeze()
        for (c, _), lab in zip(branches, labels):
            j = self.cond_jumps(c, lab)
            if j == []:
                rows.append(f"# eos: if ( {X.fmt(c)} ): never in the story (EoS's variation run)")
            if j is None:
                self.todo += 1
                rows.append(f"# TODO eos: if ( {X.fmt(c)} ): taken as true")
                rows.append(f"JUMP_LABEL {lab}")
                break
            rows += j
        else:
            if s.orelse is not None:
                self.depth += 1
                self.block(s.orelse, me, rows)
                self.depth -= 1
            rows.append(f"JUMP_LABEL {end}")
        for (c, body), lab in zip(branches, labels):
            rows.append(("LABEL", lab))
            self.depth += 1
            self.block(body, me, rows)
            if me is None:
                self.freeze()
            self.depth -= 1
            rows.append(f"JUMP_LABEL {end}")
        rows.append(("LABEL", end))

    def switch(self, s, me, rows, nxt):
        c = s.cond
        if c[0] == "call" and c[1] == "message_Menu":
            return self.menu(s, c, me, rows)
        if c[0] == "call" and c[1] == "message_SwitchMenu":
            return self.ask(s, me, rows)
        if c[0] == "call" and c[1] == "ProcessSpecial":
            return self.special(s, c, me, rows)
        if c[0] == "var" and c[1].lstrip("$") in VARS_FIXED:
            val, why = VARS_FIXED[c[1].lstrip("$")]
            pick = next((i for i, (v, b) in enumerate(s.cases) if ("num", val) in v), 0)
            self.translated += 1
            return self.chosen_case(s, me, rows, pick, f"# eos: {s.src}: case {val} ({why})")
        if c[0] == "index" and c[1][0] == "scn" and ival(c[2]) in (0, 1):
            if me is None:
                self.freeze()
            end = self.label_for(me)
            labs = [self.label_for(me) for _ in s.cases]
            rows.append(f"CJUMP_SCENARIO_{ival(c[2])} {c[1][1][1].lstrip('$')}   # EoS {s.src.rstrip(' {')}")
            dflt = end
            for (values, body), lab in zip(s.cases, labs):
                for v in values:
                    if v == "default":
                        dflt = lab
                    elif ival(v) is not None:
                        rows.append(f"COND_EQUAL {ival(v)} {lab}")
            rows.append(f"JUMP_LABEL {dflt}")
            self.translated += 1
            return self.cases_code(s.cases, labs, end, me, rows)
        # a switch on a value: the first case (the variant EoS plays by default) if it can't be decided
        if c[0] == "call" and c[1] == "sector" and self.sector_n is not None:
            # the sector the flow runs this script with (supervision_ExecuteActingSub's third argument)
            pick = next((i for i, (v, b) in enumerate(s.cases) if ("num", self.sector_n) in v), None)
            if pick is None:
                pick = next((i for i, (v, b) in enumerate(s.cases) if "default" in v), 0)
            self.translated += 1
            return self.chosen_case(s, me, rows, pick, f"# eos: {s.src.rstrip(' {')}: sector {self.sector_n}")
        if c[0] == "call" and c[1] == "sector":
            vals = None
        else:
            vals = c
        if me is None:
            self.freeze()
        end = self.label_for(me)
        labs = []
        for values, body in s.cases:
            labs.append(self.label_for(me))
        dflt = None
        jumps = []
        for (values, body), lab in zip(s.cases, labs):
            for v in values:
                if v == "default":
                    dflt = lab
                elif vals is not None and vals[0] == "var" and ival(v) is not None:
                    jumps.append(f"JUMPIF_EQUAL {self.var(vals[1])} {ival(v)} {lab}")
                elif vals is not None and vals[0] == "scn" and v[0] == "list":
                    a, b = (ival(x) for x in v[1])
                    jumps.append(f"JUMPIF_SCENE_EQ {vals[1][1].lstrip('$')} {a} {b} {lab}   # EoS scenario numbers")
                else:
                    jumps = None
                    break
            if jumps is None:
                break
        if jumps is None:
            self.todo += 1
            rows.append(f"# TODO eos: {s.src} (the first case is taken)")
            rows.append(f"JUMP_LABEL {labs[0]}")
        else:
            rows += jumps
            rows.append(f"JUMP_LABEL {dflt if dflt is not None else end}")
        self.cases_code(s.cases, labs, end, me, rows)

    def cases_code(self, cases, labs, end, me, rows):
        """Every case's code under its label (the decompiler's jumps go from one case into another)."""
        for (values, body), lab in zip(cases, labs):
            rows.append(("LABEL", lab))
            self.depth += 1
            self.block(body, me, rows)
            if me is None:
                self.freeze()
            self.depth -= 1
            if not ends(body):
                rows.append(f"JUMP_LABEL {end}")
        rows.append(("LABEL", end))

    def chosen_case(self, s, me, rows, pick, note):
        """A switch on something the GBA can't ask: go to case `pick` (index), keep the others' code."""
        if me is None:
            self.freeze()
        end = self.label_for(me)
        labs = [self.label_for(me) for _ in s.cases]
        rows.append(note)
        rows.append(f"JUMP_LABEL {labs[pick] if s.cases else end}")
        self.cases_code(s.cases, labs, end, me, rows)

    def ask(self, s, me, rows):
        """message_SwitchMenu after a question -> ASK2 + CHOICE; the answers' code under their labels."""
        q = None
        for j in range(len(rows) - 1, -1, -1):
            r = rows[j]
            if isinstance(r, str) and r.startswith(("MSG_NPC ", "MSG_QUIET ", "MSG_INSTANT ")):
                q = j
                break
            if isinstance(r, str) and (r.startswith("#") or r.startswith("PORTRAIT")):
                continue
            break
        if q is None:
            self.todo += 1
            rows.append("# TODO eos: a menu without a question before it")
            who, text = "-1", ""
        else:
            m = re.match(r'MSG_\w+ who=(\S+) text="(.*)"', rows[q])
            if m:
                who, text = m.group(1), m.group(2)
            else:   # a narrated question (message_Mail: MSG_INSTANT), no speaker
                who, text = "-1", re.match(r'MSG_INSTANT text="(.*?)"(\s*#.*)?$', rows[q]).group(1)
            del rows[q]
        if me is None:
            self.freeze()
        end = self.label_for(me)
        labs = [self.label_for(me) for _ in s.cases]
        rows.append(f'ASK2 flag=FALSE default=-1 who={who} text="{text}"')
        dflt = None
        for (values, body), lab in zip(s.cases, labs):
            for v in values:
                if v == "default":
                    dflt = lab
                elif v[0] == "menu":
                    rows.append(f'CHOICE label={lab} text="{self.convert_text(v[1].get("english", ""), rows)}"')
        rows.append(f"JUMP_LABEL {dflt if dflt is not None else labs[-1]}   # (B / no choice)")
        for (values, body), lab in zip(s.cases, labs):
            rows.append(("LABEL", lab))
            rows.append("TEXTBOX_CLEAR")
            self.depth += 1
            self.block(body, me, rows)
            if me is None:
                self.freeze()
            self.depth -= 1
            if not ends(body):
                rows.append(f"JUMP_LABEL {end}")
        rows.append(("LABEL", end))

    def menu(self, s, c, me, rows):
        m = c[2][0][1] if c[2] else ""
        if m == "MENU_TEAM_NAME":
            rows.append("RENAME_TEAM   # EoS message_Menu(MENU_TEAM_NAME)")
            self.translated += 1
        elif m == "MENU_PLAYER_NAME":
            rows += ["CLEAR_HERO_NAME   # EoS message_Menu(MENU_PLAYER_NAME)", "RENAME_ALLY 1"]
            self.translated += 1
        elif m == "MENU_SAVE_MENU":
            rows.append("SKY_SAVE_GAME   # EoS message_Menu(MENU_SAVE_MENU)")
            self.translated += 1
        elif m == "MENU_GUILD_MINI_GAME_SCOREBOARD":
            # Loudred's "Check High Score": the GBA keeps no sentry-duty score table
            rows.append(f"# eos: {s.src.rstrip(' {}')} (the high scores: not kept on the GBA)")
            self.translated += 1
        elif m == "MENU_GUILD_F_A_Q_BOARD":
            # the guild's notice board: EoS lets the player pick a question; the GBA reads them in order
            rows.append(f"# eos: {s.src.rstrip(' {}')} (every question and its answer, in order)")
            self.translated += 1
        elif m in BOARD_MENUS:
            # the guild's boards: each opens its own job list
            rows.append(f"SPECIAL_TEXT {BOARD_MENUS[m]} 0 0   # EoS message_Menu({m})")
            self.translated += 1
        elif m in SHOP_MENUS:
            # Treasure Town's shops: Red's own shop / storage / bank systems, re-skinned as EoS's
            # (SkyChapter3.md, "Free roam"): SPECIAL_TEXT opens them
            rows.append(f"SPECIAL_TEXT {SHOP_MENUS[m]} 0 0   # EoS message_Menu({m})")
            self.translated += 1
        elif m in ("MENU_DUNGEON_INITIALIZE_TEAM", "MENU_DUNGEON_TEAM_RETURNS_FROM_MAP"):
            rows.append(f"# eos: {s.src.rstrip(' {}')} (EoS's team set-up before a dungeon: Red's own runs)")
            self.translated += 1
        elif m in ("MENU_GIVE_ITEM", "MENU_GIVE_ITEM2"):
            item = self.items.get(0)
            if item is None:
                self.todo_row(s, rows, "no item_Set before it")
            else:
                rows.append(f"SKY_GIVE_ITEM item={self.item_const(item)}   # EoS item_Set(0, {item}); message_Menu({m})")
                self.translated += 1
        else:
            self.todo_row(s, rows)
        for values, body in s.cases:
            self.block(body, me, rows)

    def item_const(self, item):
        name = getattr(self, "item_consts", {}).get(int(item))
        nm = getattr(self, "item_names", {}).get(int(item))
        for pat, red, _ in ITEM_SUBST:
            if name is None and nm and re.search(pat, nm):
                return red
        if name is None:     # an EoS-only item: named after it (the items piece adds it)
            name = "ITEM_" + (re.sub(r"[^A-Z0-9]+", "_", nm.upper()).strip("_") if nm else f"SKY_EOS_{item}")
            self.use("item", name)
        return name

    def special(self, s, c, me, rows):
        kind = c[2][0]
        kn = kind[1] if kind[0] == "name" else ival(kind)
        if kn == "PROCESS_SPECIAL_GET_HERO_KIND":
            # 0: the story's hero (the other kinds are the special episodes' heroes)
            pick = next((i for i, (v, b) in enumerate(s.cases) if ("num", 0) in v or "default" in v), 0)
            self.chosen_case(s, me, rows, pick, f"# eos: {s.src} (the story's hero: case 0)")
            self.translated += 1
            return
        if kn == 53:      # only in EoS's variation run (the demo version): never in the story
            rows.append(f"# eos: {s.src.rstrip(' {}')} (EoS's demo version only)")
            self.translated += 1
            if s.cases:
                self.cases_code(s.cases, [self.label_for(me) for _ in s.cases], self.label_for(me), me, rows)
            return
        if kn == "PROCESS_SPECIAL_JUMP_TO_TITLE_SCREEN":
            rows.append("SKY_DEMO_TO_TITLE   # EoS ProcessSpecial(PROCESS_SPECIAL_JUMP_TO_TITLE_SCREEN)")
            self.translated += 1
            return
        self.todo_row(s, rows, "ProcessSpecial: see SkyChapter2.md, engine gaps")
        if s.cases:
            self.chosen_case(s, me, rows, 0, "# (its first case is taken)")

    def assign(self, s, rows):
        lhs0 = s.args[0] if s.args else None
        nm = (lhs0[1] if lhs0 and lhs0[0] == "var" else lhs0[1][1] if lhs0 and lhs0[0] == "index"
              and lhs0[1][0] == "var" else "").lstrip("$")
        if nm in VARS_DROPPED:
            rows.append(f"# eos: {s.src} ({VARS_DROPPED[nm]}: nothing on the GBA)")
            self.translated += 1
            return
        m = re.match(r"dungeon_mode\((\d+)\) = DMODE_OPEN", s.src)
        if m and int(m.group(1)) in DUNGEON_OPEN:
            rows.append(f"CMD_UNK_AF {DUNGEON_OPEN[int(m.group(1))]} TRUE   # EoS {s.src}")
            self.translated += 1
            return
        if m and self.chapter3 and int(m.group(1)) in (4, 5):
            rows.append(f"CMD_UNK_AF RESCUE_DUNGEON_MT_STEEL TRUE   # EoS {s.src} (Mt. Bristle: Red's Mt. Steel)")
            self.translated += 1
            return
        m = re.match(r"clear (\$\w+);", s.src)
        if m and m.group(1).lstrip("$") in RED_VARS:
            rows.append(f"UPDATE_VARINT CALC_SET {m.group(1).lstrip('$')} 0   # EoS {s.src}")
            self.translated += 1
            return
        if s.name == "=" and s.args and s.args[0] == ("var", "$SCENARIO_MAIN") and s.args[1][0] == "scnval":
            a, b = (ival(x) for x in s.args[1][1][1])
            rows.append(f"SCENARIO_CALC SCENARIO_MAIN {a} {b}   # EoS scenario numbers")
            self.translated += 1
            return
        op = {"=": "CALC_SET", "+=": "CALC_ADD", "-=": "CALC_SUB"}.get(s.name)
        if op and len(s.args) == 2 and ival(s.args[1]) is not None:
            lhs, val = s.args[0], ival(s.args[1])
            if lhs[0] == "var":
                rows.append(f"UPDATE_VARINT {op} {self.var(lhs[1])} {val}   # EoS {s.src}")
                self.translated += 1
                return
            if lhs[0] == "index" and lhs[1][0] == "var" and ival(lhs[2]) is not None and op == "CALC_SET":
                rows.append(f"SET_ARRAYVAL {self.var(lhs[1][1])} {self.bit(lhs[1][1], ival(lhs[2]))} {val}   # EoS {s.src}")
                self.translated += 1
                return
        self.todo_row(s, rows, "script variable")

    # ------------------------------------------------------------ calls

    def emit(self, ent, me, rows, line):
        """A command for ent: in its batch (from the station) or here (its own coroutine)."""
        if ent is None:
            rows.append(f"# eos: no such entity: {line}")
            return
        if me is ent:
            rows.append(line)
        elif me is None:
            if not ent.spawned or ent.destroyed:
                rows.append(f"# eos: {ent.eos} is not on the map here: {line}")
                return
            self.batch_rows(ent).append(line)
        else:
            rows.append(f"# TODO eos: {ent.eos} from {me.eos}'s coroutine: {line}")
            self.todo += 1

    def target(self, s, me):
        if s.target is None:
            return me
        kind, name = s.target
        if kind == "performer":
            return ("performer", int(name))
        return self.ent(name, kind)

    def call(self, s, me, rows, nxt):
        n = s.name
        a = s.args
        names = ([str(s.target[1])] if s.target else []) + [str(x[1]) for x in a if isinstance(x, tuple) and len(x) > 1]
        if any(re.fullmatch(r"(ACTOR_)?UNIT_NPC\d", x) for x in names):
            # EoS's other team members (beyond the hero and the partner): the GBA team has none
            rows.append(f"# eos: {s.src} (the team's other members: not on the GBA)")
            return
        h = getattr(self, "c_" + n, None)
        if h is None:
            return self.todo_row(s, rows)
        before = self.todo
        r = h(s, a, me, rows, nxt)
        if r is False:
            self.todo_row(s, rows)
        elif self.todo == before:
            self.translated += 1

    # ---- timing
    def c_Wait(self, s, a, me, rows, nxt):
        if me is None and self.main_cg:
            self.main_cg[1] += ival(a[0]) or 0
            rows.append(f"# eos: {s.src} (the CG is up)")
            return
        if me is None:
            self.close_batches()
            self.clock(ival(a[0]))
            if self.cg_open:
                self.cg_open[3] += ival(a[0]) or 0
                rows.append(f"# eos: {s.src} (the CG is up)")
                return
        rows.append(f"WAIT {ival(a[0])}")

    def c_WaitRandom(self, s, a, me, rows, nxt):
        if me is None:
            self.close_batches()
        rows.append(f"WAIT_RANDOM {ival(a[0])} {ival(a[1])}")

    def clock(self, n):
        self.now += n or 0

    def c_WaitExecuteLives(self, s, a, me, rows, nxt):
        e = self.ent(a[0][1])
        if e is None:
            return False
        if me is not None:
            rows.append(f"# eos: {s.src} (in a coroutine: no wait)")
            return
        self.close_batches()
        self.wait_for(e, rows)

    def storm(self, s):
        return s.target is not None and re.sub(r"^OBJECT_", "", str(s.target[1])) in self.storm_objs

    def c_WaitExecuteObject(self, s, a, me, rows, nxt):
        if re.sub(r"^OBJECT_", "", str(a[0][1])) in self.storm_objs:
            rows.append(f"# eos: {s.src} (SKY_STORM_BOLT)")
            return
        e = self.ent(a[0][1], "object")
        if e is None or me is not None:
            return False
        self.close_batches()
        self.wait_for(e, rows)

    def c_WaitExecutePerformer(self, s, a, me, rows, nxt):
        if me is None:
            self.close_batches()
        if self.main_cg and self.perf_move:
            self.main_cg[1] += max(0, self.perf_move[1] - self.now)
            rows.append(f"# eos: {s.src} (the CG is up)")
            self.perf_move = None
            return
        if self.perf_move and self.perf_move[1] > self.now:
            left = self.perf_move[1] - self.now
            rows.append(f"WAIT {left}   # EoS WaitExecutePerformer({ival(a[0])}): the rest of the camera's move")
            self.now += left
            self.perf_move = None
        else:
            rows.append(f"# eos: {s.src} (the camera has arrived)")

    def c_WaitLockLives(self, s, a, me, rows, nxt):
        n = ival(a[0])
        e = self.ent(a[1][1]) if len(a) > 1 else None
        if me is None and n in getattr(self, "handover", ()) and e is not None:
            self.close_batches()
            rows.append(f"AWAIT_CUE {n}   # EoS {s.src}: {e.eos} waits at Lock({n}), then takes the station's commands")
            e.has_own = False          # from here its commands are dispatched as to any actor
            e.idle = True
            return
        rows.append(f"# eos: {s.src} (Unlock below waits for it)")

    def c_Lock(self, s, a, me, rows, nxt):
        if me is None:
            self.close_batches()
        if me is not None and ival(a[0]) in getattr(self, "handover", ()):
            me.handed_over = True
            rows.append(f"AWAIT_CUE_COND {ival(a[0])} 0   # EoS Lock({ival(a[0])}); hold: the station takes over")
            return
        rows.append(f"AWAIT_CUE {ival(a[0])}   # EoS Lock({ival(a[0])})")

    def c_Unlock(self, s, a, me, rows, nxt):
        n = ival(a[0])
        if n in self.lock_users:
            rows.append(f"AWAIT_CUE_COND {n} 0   # EoS Unlock({n}): once it is waiting")
        else:
            rows.append(f"ALERT_CUE {n}   # EoS Unlock({n})")

    def c_WaitEffect(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if isinstance(e, tuple) and getattr(self, "burst", False):
            rows.append(f"WAIT 14   # EoS {s.src}: the burst's length")
            self.burst = False
            return
        if isinstance(e, tuple) and getattr(self, "vision_effect", False):
            # the scream's length (src/sky_scream.c): 60 frames in, 24 out
            last = next((r for r in reversed(rows) if r and r.startswith("SKY_SCREAM")), "")
            rows.append(f"WAIT {60 if last.endswith('1') else 24}   # EoS {s.src}")
            self.vision_effect = False
            return
        if isinstance(e, Entity):
            # SetEffect + WaitEffect -> the common script that shows it and waits (chapter 1)
            rr = rows if me is e else (e.batches[-1].rows if e.batches and e.batches[-1].open else None)
            if rr is not None and rr and re.match(r"EMOTION_EFFECT (\w+)", rr[-1] or ""):
                eff = re.match(r"EMOTION_EFFECT (\w+)", rr[-1]).group(1)
                func = {v[0]: v[1] for v in EFFECTS.values() if v[1]}.get(eff)
                if func:
                    rr[-1] = f"CALL_SCRIPT {func}"
                    return
            self.emit(e, me, rows, "WAIT_EFFECT")
            return
        return False

    def c_WaitAnimation(self, s, a, me, rows, nxt):
        if self.storm(s):
            rows.append("WAIT 118   # EoS WaitAnimation: the storm cloud's lightning (118 frames)")
            return
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        rr = rows if me is e else (e.batches[-1].rows if e.batches and e.batches[-1].open else [])
        m = re.match(r"SELECT_ANIMATION (\d+)", rr[-1]) if rr and isinstance(rr[-1], str) else None
        if m and not e.is_object and int(m.group(1)) in RED_ANIM_LOOPS:
            # a looping pose never ends: STOP_ANIMATION_ON_CURRENT_FRAME would wait for ever
            self.emit(e, me, rows, "WAIT 30   # EoS WaitAnimation (the pose loops)")
            return
        if rr and isinstance(rr[-1], str) and rr[-1].lstrip().startswith("#") and "SetAnimation" in rr[-1]:
            # the animation was not ported: the pose held may loop, and never end
            self.emit(e, me, rows, "WAIT 30   # EoS WaitAnimation (its animation was not ported)")
            return
        if (e.is_object and me is None and (self.chapter_n or 0) >= 24
                and not any(str(r).startswith("SELECT_ANIMATION") for b in e.batches for r in b.rows)):
            self.emit(e, me, rows, "WAIT 30   # EoS WaitAnimation (the pose it opens with loops)")
            return
        self.emit(e, me, rows, "STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation")

    def c_WaitScreenFade(self, s, a, me, rows, nxt):
        rows.append("WAIT_FADE")

    # ---- actors
    def c_SetAnimation(self, s, a, me, rows, nxt):
        if self.storm(s):
            rows.append(f"SKY_STORM_BOLT_CLOUDS   # EoS {s.src} (chapter 1's lightning, src/sky_storm.c)")
            return
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        n = ival(a[0])
        if e.is_object and e.kind in OBJECT_ANIMS_KIND:   # chapter 3's objects: their own states
            red = OBJECT_ANIMS_KIND[e.kind].get(n)
            if red is None:
                self.emit(e, me, rows, f"# eos: SetAnimation({n}) (held on its first frame: the GBA's default state)")
            else:
                self.emit(e, me, rows, f"SELECT_ANIMATION {red}   # EoS SetAnimation({n})")
            return
        if e.is_object and n in OBJECT_ANIMS:     # an object's states are the directions of its group
            self.emit(e, me, rows, f"SELECT_ANIMATION {OBJECT_ANIMS[n]}   # EoS SetAnimation({n}): {OBJECT_ANIM_NOTES[n]}")
            return
        if n == 62:          # EoS's lying asleep (INIT_SLEEP_FUNC)
            if e.npc in ("PLAYER", "PARTNER"):
                self.emit(e, me, rows, f"SELECT_ANIMATION {HERO_SLEEP_ANIM}   # EoS SetAnimation(62): asleep")
            else:
                self.emit(e, me, rows, "SELECT_ANIMATION 6   # EoS SetAnimation(62): asleep (Red's sleep pose)")
            return
        if n in EOS_RED_ANIM and not e.is_object:   # the Red id that holds EoS's value
            red = EOS_RED_ANIM[n]
            self.emit(e, me, rows, f"SELECT_ANIMATION {red}   # EoS SetAnimation({n})")
            return
        if 51 < n < 0x100:   # past Red's ground animation table (gUnknown_8117F64)
            self.todo += 1
            self.emit(e, me, rows, f"# TODO eos: {s.src} (no such Red animation id)")
            return
        name = {22: "TWITCH", 24: "BEATEN"}.get(n, str(n))
        note = f"   # EoS animation {n}: check the sprite has it" if 24 < n < 0x100 else ""
        self.emit(e, me, rows, f"SELECT_ANIMATION {name}{note}")

    def c_SetDirection(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        d = DIRS.get(a[0][1])
        if d is None:
            return False
        e.facing = d
        self.emit(e, me, rows, f"SET_DIR_WAIT DIRECTION_{d} 0")

    def c_Turn2Direction(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        d = DIRS.get(a[2][1]) if len(a) > 2 and a[2][0] == "name" else None
        if not isinstance(e, Entity) or d is None:
            return False
        e.facing = d
        self.emit(e, me, rows, f"ROTATE_TO speed={ival(a[0])} turn={TURN.get(ival(a[1]), ival(a[1]))} direction={d}")

    def c_Turn2DirectionTurn(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        self.emit(e, me, rows, f"ROTATE_RELATIVE {ival(a[0])} {ival(a[1])} {turn_full(ival(a[2]))}")

    def c_Turn2DirectionLives(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        t = ival(a[1])
        turn = "DIR_TRANS_11" if t == 10 else TURN.get(t, t)   # chapter 1: 10 -> DIR_TRANS_11
        self.emit(e, me, rows, f"ROTATE_TO_LIVES speed={ival(a[0])} turn={turn} kind={self.lives_kind(a[2][1])}")

    def move(self, s, a, me, rows, slide, mode):
        e = self.target(s, me)
        spd = speed256(a[0][1])
        if isinstance(e, tuple):       # a performer: the camera
            return self.perf_move_to(s, a, rows, mode, e[1])
        if not isinstance(e, Entity):
            return False
        if mode == "offset":
            dx, dy = ival(a[1]), ival(a[2])
            if dx is None or dy is None:
                return False
        elif mode == "mark":
            p = a[1]
            dx, dy = int(round(p[2] * 8 - e.px)), int(round(p[3] * 8 - e.py))
        elif mode == "lives":
            o = self.ent(a[1][1])
            if o is None:
                return False
            dx, dy = o.px - e.px, o.py - e.py
        e.px += dx
        e.py += dy
        op = "MOVE_RELATIVE" if slide else "WALK_RELATIVE"
        note = f"   # EoS {s.src.split('<')[0]} to {X.fmt(a[1])}" if mode == "mark" else ""
        self.emit(e, me, rows, f"{op} speed={spd} dx={dx} dy={dy}{note}")

    def gas_move(self, s, a, me, rows):
        """chapter 6: the gas performer (type 3, effect 639) drifting: src/sky_gas.c moves its source"""
        e = self.target(s, me)
        if e == ("performer", 3) and getattr(self, "gas", False) and float(ival(a[0])) == 0.5:
            rows.append(f"SKY_GAS_MOVE dx={ival(a[1])} dy={ival(a[2])}   # EoS {s.src}")
            return True
        return False

    def c_MovePositionOffset(self, s, a, me, rows, nxt):
        if self.gas_move(s, a, me, rows):
            return
        return self.move(s, a, me, rows, False, "offset")

    def c_Move2PositionOffset(self, s, a, me, rows, nxt):
        if self.gas_move(s, a, me, rows):
            return
        return self.move(s, a, me, rows, False, "offset")

    def c_SlidePositionOffset(self, s, a, me, rows, nxt):
        return self.move(s, a, me, rows, True, "offset")

    def c_Slide2PositionOffset(self, s, a, me, rows, nxt):
        return self.move(s, a, me, rows, True, "offset")

    def c_Slide2PositionMark(self, s, a, me, rows, nxt):
        return self.move(s, a, me, rows, True, "mark")

    def c_MovePositionMark(self, s, a, me, rows, nxt):
        return self.move(s, a, me, rows, False, "mark")

    def c_Move2PositionMark(self, s, a, me, rows, nxt):
        return self.move(s, a, me, rows, False, "mark")

    def c_SlidePositionMark(self, s, a, me, rows, nxt):
        return self.move(s, a, me, rows, True, "mark")

    def c_MovePositionLives(self, s, a, me, rows, nxt):
        return self.move(s, a, me, rows, False, "lives")

    def c_SetPositionLives(self, s, a, me, rows, nxt):
        # a performer (the camera's) put where an actor stands: SetPositionLives<performer N>(actor)
        e = self.target(s, me)
        if not isinstance(e, tuple):
            return False
        who = ival(a[0])
        o = next((x for x in self.ents if not x.is_object and x.eos == ("PLAYER" if who == 0 else "ATTENDANT1")
                  and x.spawned and not x.destroyed), None) if who in (0, 1) else None
        if o is None:
            return False
        self.perf_pos[e[1]] = (o.px + 4, o.py + 4)
        rows.append(f"# eos: {s.src} (the camera's performer at {o.eos})")

    def c_SetPositionMark(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if isinstance(e, tuple):
            p = a[0]
            self.perf_pos[e[1]] = (int(p[2] * 8 + 4), int(p[3] * 8 + 4))
            if self.camera == ("perf", e[1]):
                rows.append(f"SKY_CAMERA_SET x={int(p[2] * 8) + 4 - 120} y={int(p[3] * 8) + 4 - 80}   # EoS {s.src}")
            else:
                rows.append(f"# eos: {s.src} (a performer the camera does not follow)")
            return
        if not isinstance(e, Entity):
            return False
        p = a[0]
        dx, dy = int(round(p[2] * 8 - e.px)), int(round(p[3] * 8 - e.py))
        e.px += dx
        e.py += dy
        self.emit(e, me, rows, f"MOVE_RELATIVE_POS 0 {dx} {dy}   # EoS SetPositionMark")

    def c_SetPositionOffset(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        dx, dy = ival(a[0]), ival(a[1])
        e.px += dx
        e.py += dy
        self.emit(e, me, rows, f"MOVE_RELATIVE_POS 0 {dx} {dy}")

    def c_SetPositionInitial(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        x0, y0 = e.d["x"] * 8, e.d["y"] * 8
        dx, dy = x0 - e.px, y0 - e.py
        e.px, e.py = x0, y0
        if dx or dy:
            self.emit(e, me, rows, f"MOVE_RELATIVE_POS 0 {dx} {dy}   # EoS SetPositionInitial")
        else:
            rows.append(f"# eos: {s.src} (already there)")

    def c_MoveHeight(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        self.emit(e, me, rows, f"HEIGHT_TO {speed256(a[0][1])} {ival(a[1])}")

    def c_SetHeight(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        self.emit(e, me, rows, f"SET_HEIGHT {ival(a[0])}")

    def c_ResetHitAttribute(self, s, a, me, rows, nxt):
        # an actor stops blocking the player (EoS's hit flags): the scene's actors are scripted
        # and have no collision on the GBA (CLEAR_OBJ_FLAGS INTERACT_MASK)
        rows.append(f"# eos: {s.src} (scripted actors have no collision on the GBA)")

    c_SetHitAttribute = c_ResetHitAttribute

    def c_SetOutputAttribute(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        if ival(a[0]) == 256:
            self.emit(e, me, rows, f"SET_OBJ_FLAGS 0x1000000   # EoS {s.src}: the shadow")
            return
        self.emit(e, me, rows, f"SET_OBJ_FLAGS 0x80000   # EoS SetOutputAttribute({ival(a[0])}): drawn over the map's front layer")

    def c_ResetOutputAttribute(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if isinstance(e, Entity) and ival(a[0]) == 256:
            # EoS's output attribute 256 is the shadow: Red's actor flag 0x1000000 (its sprite flag 0x100,
            # src/ground_sprite_monster.c): the Hot Spring's bathers have none
            self.emit(e, me, rows, f"CLEAR_OBJ_FLAGS 0x1000000   # EoS {s.src}: no shadow")
            return
        rows.append(f"# eos: {s.src} (back to the default drawing)")

    def c_WaitSubScreen(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src} (the top screen)")

    def c_SetEffect(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        nm = re.sub(r"^EFFECT_", "", a[0][1]) if a and a[0][0] == "name" else None
        if isinstance(e, tuple) and nm == "VERY_HEAVY_RAIN":
            # the rain over the whole screen (chapter 1's storm: SKY_BUBBLES_RAIN)
            rows.append(f"SKY_BUBBLES RAIN   # EoS {s.src}")
            self.rain = True
            return
        if isinstance(e, tuple) and nm == "NONE" and not (e == ("performer", 3) and getattr(self, "gas", False)):
            rows.append(f"SKY_BUBBLES OFF   # EoS {s.src}" if getattr(self, "rain", False)
                        else f"# eos: {s.src} (nothing on)")
            if getattr(self, "blizzard", False):
                rows.append("FANFARE_STOP2 SE_SKY_EFF_SNOW")
                self.blizzard = False
            self.rain = False
            return
        if isinstance(e, tuple) and ival(a[0]) in (647, 648):
            # the Crevice Caves' blizzard (s02p0101 .. s02p0701): src/sky_bubbles.c
            rows.append(f"SKY_BUBBLES BLIZZARD   # EoS {s.src}")
            rows.append("FANFARE_PLAY2 SE_SKY_EFF_SNOW   # the effect's own sound")
            self.rain = self.blizzard = True
            return
        if isinstance(e, tuple) and self.chapter6b and ival(a[0]) == 244:
            # chapter 6b: Wigglytuff's outburst (m07a1001): EoS bursts effect 244 around the
            # room; here a white flash for each burst (the camera already shakes)
            rows.append(f"FLASH_TO wait=TRUE kind=PALUTIL_KIND_05 frames=2 color=RGB_U32(0xFF, 0xFF, 0xFF)   # EoS {s.src}: a burst")
            rows.append("FLASH_FROM wait=TRUE kind=PALUTIL_KIND_05 frames=8 color=RGB_U32(0xFF, 0xFF, 0xFF)")
            self.burst = True
            return
        if isinstance(e, Entity) and self.chapter6b and ival(a[0]) == 438:
            self.emit(e, me, rows, f"# eos: {s.src} (blown back by the outburst: the flashes and the shake show it)")
            return
        if e == ("performer", 3) and (self.chapter6 or self.chapter6b) and (ival(a[0]) == 639 or (nm == "NONE" and getattr(self, "gas", False))):
            # Skuntank's gas (m06a0203, m06a0501): EoS's effect 639 on the SSA's type-3
            # performer, which then drifts: src/sky_gas.c from that performer's place
            if nm == "NONE":
                rows.append(f"SKY_GAS x=-1 y=-1   # EoS {s.src}: no more puffs")
                self.gas = False
                return
            p = next(p for layer in self.perf_layers for p in layer if p["type"] == 3)
            x, y = p["x"] * 8 + (4 if p["xo"] >= 2 else 0), p["y"] * 8 + (4 if p["yo"] >= 2 else 0)
            rows.append(f"SKY_GAS x={x} y={y}   # EoS {s.src}: Skuntank's gas")
            self.gas = True
            return
        if isinstance(e, tuple) and ival(a[0]) in (621, 635) and self.chapter3:
            # EoS's dimensional scream (c00a0701 / c00a1701): effects 621 and 635 on the
            # camera's performer: src/sky_scream.c (the line, the sparkle, the burst to
            # white; out of the vision, the burst back to black)
            rows.append(f"# eos: {s.src}: the dimensional scream")
            rows.append(f"SKY_SCREAM mode={1 if ival(a[0]) == 621 else 2}")
            self.vision_effect = True
            return
        if isinstance(e, Entity) and ival(a[0]) in NUMERIC_ACTOR_EFFECTS:
            dy = SKY_EFFECT_DY.get(ival(a[1]), 8)
            self.emit(e, me, rows, f"SKY_ACTOR_EFFECT effect={NUMERIC_ACTOR_EFFECTS[ival(a[0])]} dy={dy}   # EoS {s.src}")
            return
        if isinstance(e, Entity) and nm in SKY_ACTOR_EFFECTS:
            # EoS's own effect sprites, from baserom.nds at build time (src/sky_actor_effect.c);
            # attach point 3 is the head (8 px over the actor's centre), 4 the feet
            dy = SKY_EFFECT_DY.get(ival(a[1]), 8)
            self.emit(e, me, rows, f"SKY_ACTOR_EFFECT effect={nm} dy={dy}   # EoS {s.src}")
            return
        if isinstance(e, Entity) and nm in EFFECTS_NONE:
            self.emit(e, me, rows, f"# TODO emotion: EoS {s.src} (no GBA picture: none shown)")
            return
        if not isinstance(e, Entity) or nm not in EFFECTS:
            return False
        note = f"   # TODO emotion: EoS EFFECT_{nm} has no GBA picture: the closest" if nm in EFFECTS_NO_PICTURE else ""
        self.emit(e, me, rows, f"EMOTION_EFFECT {EFFECTS[nm][0]}{note}")

    def c_Destroy(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        self.emit(e, me, rows, "END_DELETE")
        if me is None:
            e.destroyed = True
            if e.batches:
                e.batches[-1].open = False

    def c_ExecuteCommon(self, s, a, me, rows, nxt):
        e = self.target(s, me)
        if not isinstance(e, Entity):
            return False
        coro = re.sub(r"^CORO_|_SERIES$", "", a[0][1])
        f = COROS.get(coro)
        if f is None:
            return False
        if isinstance(f, list):
            for ln in f:
                self.emit(e, me, rows, ln)
            rows_note = f"# (EoS {a[0][1]})"
            self.emit(e, me, rows, rows_note)
        else:
            self.emit(e, me, rows, f"CALL_SCRIPT {f}   # EoS {a[0][1]}")

    def c_CallCommon(self, s, a, me, rows, nxt):
        coro = a[0][1]
        if coro == "CORO_MESSAGE_CLOSE_WAIT_FUNC":
            return self.close(s, me, rows, nxt)
        if coro == "CORO_HANYOU_SAVE_FUNC":
            return self.save_prompt(me, rows)
        if coro == "CORO_EVENT_END_MAPIN":
            return self.flow(s, a, me, rows, nxt)
        if coro == "CORO_FADE_OUT_ALL_AFTER":
            rows.append("# eos: CallCommon(CORO_FADE_OUT_ALL_AFTER) (the scene's end)")
            return
        if coro == "CORO_EVENT_END_FREE":
            rows.append("# eos: CallCommon(CORO_EVENT_END_FREE) (back to free roam: the event scripts)")
            return
        if coro == "CORO_FADE_OUT_ALL_BEFORE":
            # screen_FadeOutAll(1, 0); Wait(1); screen_FadeIn(1, 0): EoS hides its second screen
            # and its text layer before a scene's fade in; the GBA has nothing to hide
            rows.append("# eos: CallCommon(CORO_FADE_OUT_ALL_BEFORE) (EoS's top screen: nothing on the GBA)")
            return
        if coro == "CORO_BOSS_WIPE_FUNC":
            rows.append("# eos: CallCommon(CORO_BOSS_WIPE_FUNC) (the peak's cutscene plays the boss "
                        "transition: src/sky_boss_wipe.c)")
            return
        if me is not None:
            return self.c_ExecuteCommon(s, a, me, rows, nxt)
        return False

    def save_prompt(self, me, rows):
        """EoS CORO_HANYOU_SAVE_FUNC: "Would you like to save your adventure?" (as the demo's end asks)."""
        save, skip, fail = self.label_for(me), self.label_for(me), self.label_for(me)
        if me is None:
            self.close_batches()
        rows += ['ASK2 flag=FALSE default=-1 who=-1 text="{CENTER_ALIGN}Would you like to save your adventure?"',
                 f'CHOICE label={save} text="Save"', f'CHOICE label={skip} text="Don\'t save"',
                 ("LABEL", save), "TEXTBOX_CLEAR", "SKY_SAVE_GAME   # EoS CORO_HANYOU_SAVE_FUNC",
                 f"COND_EQUAL 0 {fail}", 'MSG_INSTANT text="{CENTER_ALIGN}Your adventure has been saved."',
                 f"JUMP_LABEL {skip}", ("LABEL", fail),
                 'MSG_INSTANT text="{CENTER_ALIGN}The data could not be saved."', ("LABEL", skip), "TEXTBOX_CLEAR"]

    def c_JumpCommon(self, s, a, me, rows, nxt):
        if a[0][1] == "CORO_END_TALK":
            rows.append("TEXTBOX_CLEAR")
            rows.append("RET   # EoS JumpCommon(CORO_END_TALK)")
            return
        return False

    # ---- messages
    def portrait(self, who, face, pos, rows):
        place = FACE_POS.get(re.sub(r"^FACE_POS_", "", pos), None)
        emo = FACES.get(re.sub(r"^FACE_", "", face).replace("-", "_"))
        if place is None or emo is None:
            return False
        if self.placed.get(who) == (place, emo):
            return       # the same face again: chapter 1 leaves it out
        p = "KEEP" if (self.placed.get(who) or (None,))[0] == place else place
        self.placed[who] = (place, emo)
        if emo in FACES_MISSING:
            # Red's portraits have 13 faces (PortraitGfx.sprites[13], the emotion masked to 4 bits)
            rows.append(f"PORTRAIT place={p} who={who if who else -1} emotion={emo}   "
                        f"# TODO emotion: no FACE_{emo} picture exported yet (Normal shows)")
            return
        rows.append(f"PORTRAIT place={p} who={who if who else -1} emotion={emo}")

    def c_message_SetFace(self, s, a, me, rows, nxt):
        who = self.who(a[0][1])
        self.speaker = who
        if who:
            self.need_name(who)
        face = a[1][1]
        if a[0][1].endswith("SHEIMI_FC") and face.endswith("FACE_NORMAL"):
            # Sky Shaymin's face (EoS md 535 has only this one) is Shaymin's
            # Special2 on the GBA (tools/make_sky_gen4_portraits.py)
            face = "FACE_SPECIAL2"
        return self.portrait(who, face, a[2][1], rows)

    def c_message_FacePositionOffset(self, s, a, me, rows, nxt):
        # EoS nudges a face by (dx, dy) from its place; the GBA's places are laid out for its
        # narrower screen (checked in the emulator: Chatot's TOP_C_FACEL + (2, 2) in m02a1001 ends
        # up past the right edge), so each face stays at its place's own position.
        rows.append(f"# eos: {s.src} (the face stays at its place on the GBA)")

    def c_message_SetFaceOnly(self, s, a, me, rows, nxt):
        # the face without the name (a speaker not met yet: Azelf in m15b0904): the
        # lines that follow are who=-1, under this face
        r = self.c_message_SetFace(s, a, me, rows, nxt)
        if self.speaker:
            self.speaker = f"NPC_{self.speaker}+SKY_SPEAKER_FACE_ONLY"   # (the bare name is what gets NPC_ added)
        return r

    def c_message_SetFaceEmpty(self, s, a, me, rows, nxt):
        # a face and no name (the graduation exam's "Grand Master:" lines, s01p0602)
        r = self.c_message_SetFace(s, a, me, rows, nxt)
        if self.speaker:
            self.speaker = f"NPC_{self.speaker}+SKY_SPEAKER_NO_NAME"
        return r

    def c_message_SetActor(self, s, a, me, rows, nxt):
        self.speaker = self.who(a[0][1])
        if self.speaker:
            self.need_name(self.speaker)
        rows.append(f"# eos: {s.src}")
        if self.speaker:
            # a name without a face (Red's box would show the speaker's last
            # face): sprite id -2 hides it (ScriptSetPortraitInfo)
            rows.append(f"PORTRAIT place=KEEP who={self.speaker} emotion=-2   # EoS message_SetActor: no face")
            self.placed.pop(self.speaker, None)

    def c_message_ResetActor(self, s, a, me, rows, nxt):
        self.speaker = None
        rows.append(f"# eos: {s.src} (no speaker)")

    def c_message_EmptyActor(self, s, a, me, rows, nxt):
        return self.c_message_ResetActor(s, a, me, rows, nxt)

    def message(self, s, me, rows, nxt):
        """message_Talk / Monologue / SwitchTalk...: one line of text (the default variant)."""
        n = s.name
        if s.kind == "textswitch":
            # chapter 1 plays the default variant ($PARTNER_TALK_KIND / $HERO_TALK_KIND)
            body = next((b for v, b in s.cases if "default" in v), s.cases[-1][1])
            text = self.text(body, rows)
            n = "message_Monologue" if n == "message_SwitchMonologue" else "message_Talk"
        else:
            text = self.text(s.args[-1] if s.args else None, rows)
        if me is None:
            self.close_batches()
        self.flush_cg(rows)
        who = self.speaker if self.speaker is not None else "-1"
        if n == "message_Talk":
            rows.append(f'MSG_NPC who={who} text="{text}"')
        elif n == "message_Monologue":
            rows.append(f'MSG_QUIET who={who} text="{text}"')
        elif n in ("message_Mail", "message_Notice"):
            rows.append(f'MSG_INSTANT text="{text}"   # EoS {n}')
        elif n == "message_Explanation":
            rows.append(f'MSG_NPC who=-1 text="{text}"   # EoS message_Explanation')
        elif n == "message_ImitationSound":
            rows.append(f'MSG_OVERHEARD text="{text}"   # EoS message_ImitationSound')
        elif n == "message_Narration":
            frames = ival(s.args[0]) if len(s.args) > 1 else 30
            if not getattr(self, "narrating", False):
                # on-black text fades the text layer: out before, back in after (chapter 1, Red)
                rows.append("FADE2_OUT wait=TRUE frames=0   # the text on black (message_Narration)")
                self.narrating = True
            rows.append(f'MSG_ON_BG_AUTO frames={frames} text="{text}"')
        else:
            return False
        self.translated += 1

    def c_message_Talk(self, s, a, me, rows, nxt):
        self.message(s, me, rows, nxt)
        self.translated -= 1

    c_message_Monologue = c_message_Mail = c_message_Notice = c_message_Explanation = c_message_Talk
    c_message_ImitationSound = c_message_Narration = c_message_Talk

    def close(self, s, me, rows, nxt):
        """Close the text box, unless another line follows straight away (chapter 1 runs them on)."""
        for t in nxt:
            if t.kind == "textswitch" or (t.kind == "call" and t.name in (
                    "message_Talk", "message_Monologue", "message_Explanation")):
                rows.append(f"# eos: {s.src} (the next line follows)")
                return
            if t.kind == "call" and t.name in ("message_SetFace", "message_SetFaceOnly", "message_SetActor",
                                                 "message_ResetActor", "message_EmptyActor", "message_SetFaceEmpty"):
                continue
            break
        rows.append("TEXTBOX_CLEAR")
        if getattr(self, "narrating", False):
            rows += ["WAIT 1", "FADE2_IN wait=TRUE frames=0   # the text layer back after the text on black"]
            self.narrating = False

    def c_message_Close(self, s, a, me, rows, nxt):
        return self.close(s, me, rows, nxt)

    def c_message_CloseEnforce(self, s, a, me, rows, nxt):
        rows.append("TEXTBOX_CLEAR")

    def c_message_KeyWait(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src} (the line above waits for a button)")

    def c_message_SetWaitMode(self, s, a, me, rows, nxt):
        rows.append(f"TEXTBOX_AUTO_PRESS {ival(a[0])} {ival(a[1])}   # EoS message_SetWaitMode")

    # ---- sound
    def c_sound_Stop(self, s, a, me, rows, nxt):
        rows.append("BGM_STOP")

    def c_bgm_Stop(self, s, a, me, rows, nxt):
        rows.append("BGM_STOP")

    def c_bgm_PlayFadeIn(self, s, a, me, rows, nxt):
        song, fr = self.music(a[0]), ival(a[1])
        rows.append(f"BGM_FADEIN frames={fr} song={song}" if fr else f"BGM_SWITCH {song}")

    def c_bgm_Play(self, s, a, me, rows, nxt):
        rows.append(f"BGM_SWITCH {self.music(a[0])}")

    def c_bgm_FadeOut(self, s, a, me, rows, nxt):
        rows.append(f"BGM_FADEOUT {ival(a[0])}")

    def c_WaitBgm(self, s, a, me, rows, nxt):
        if me is None:
            self.close_batches()
        rows.append(f"WAIT_BGM MUS_{self.music(a[0])}")

    def c_bgm2_PlayFadeIn(self, s, a, me, rows, nxt):
        rows.append(f"SKY_AMBIENCE song={self.music(a[0])} frames={ival(a[1])}")

    def c_bgm2_Play(self, s, a, me, rows, nxt):
        rows.append(f"SKY_AMBIENCE song={self.music(a[0])} frames=0")

    def c_bgm2_Stop(self, s, a, me, rows, nxt):
        rows.append("SKY_AMBIENCE_FADEOUT 0")

    def c_bgm2_FadeOut(self, s, a, me, rows, nxt):
        rows.append(f"SKY_AMBIENCE_FADEOUT {ival(a[0])}")

    def c_se_Play(self, s, a, me, rows, nxt):
        name, note = self.se(ival(a[0]), rows)
        rows.append(f"FANFARE_PLAY2 {name}   # {note}")

    def c_WaitSe(self, s, a, me, rows, nxt):
        if me is None:
            self.close_batches()
        name, _ = self.se(ival(a[0]), rows)
        rows.append(f"WAIT_FANFARE2 {name}")

    def c_se_Stop(self, s, a, me, rows, nxt):
        name, _ = self.se(ival(a[0]), rows)
        rows.append(f"FANFARE_STOP2 {name}")

    def c_se_FadeOut(self, s, a, me, rows, nxt):
        name, _ = self.se(ival(a[0]), rows)
        rows.append(f"FANFARE_FADEOUT2 {ival(a[1])} {name}")

    def c_me_Play(self, s, a, me, rows, nxt):
        n = ival(a[0])
        if n not in ME:
            return False
        rows.append(f"FANFARE_PLAY {ME[n]}   # EoS me_Play({n})")

    def c_WaitMe(self, s, a, me, rows, nxt):
        n = ival(a[0])
        if n not in ME:
            return False
        if me is None:
            self.close_batches()
        rows.append(f"WAIT_FANFARE1 {ME[n]}")

    # ---- screen
    def c_screen_FadeIn(self, s, a, me, rows, nxt):
        if self.main_cg and me is None:
            rows.append(f"# eos: {s.src} (the CG fades in itself)")
            return
        w, f = ival(a[0]), ival(a[1])
        if me is None and w:
            self.close_batches()
        self.flush_cg(rows)
        if self.screen.startswith("white"):
            kind = "PALUTIL_KIND_01" if self.screen == "white_all" else "PALUTIL_KIND_05"
            rows.append(f"FLASH_FROM wait={'TRUE' if w else 'FALSE'} kind={kind} frames={f} color=RGB_U32(0xFF, 0xFF, 0xFF)")
        else:
            pan = getattr(self, "pending_pan", None)
            if pan:
                view = PAN_VIEWS.get(pan)
                for j in range(len(rows) - 1, -1, -1):
                    m = re.match(r"SKY_CAMERA_SET x=(-?\d+) y=(-?\d+)", rows[j]) if isinstance(rows[j], str) else None
                    if m and view and max(abs(int(m.group(1)) - view[0]), abs(int(m.group(2)) - view[1])) <= 16:
                        # the pan ends on its own view (src/data/sky_scrolls.h): the scene starts there
                        rows[j] = (f"SKY_CAMERA_SET x={view[0]} y={view[1]}   # the pan's last view "
                                   f"(EoS's centre: ({m.group(1)}, {m.group(2)}))")
                        break
                    if m:
                        break
                rows.append("WAIT 1   # the actors take their poses; the pan draws them")
                rows.append(f"SKY_CUTAWAY cg={pan} frames=90   # EoS: the top screen's picture over the map: pan down to it")
                rows.append("FADE_IN wait=TRUE frames=0   # the pan ends on this exact view")
                self.pending_pan = None
            else:
                rows.append(f"FADE_IN wait={'TRUE' if w else 'FALSE'} frames={f}")
        if getattr(self, "text_faded", False):
            rows.append("FADE2_IN wait=TRUE frames=0   # the text layer (screen_FadeOutAll faded it)")
            self.text_faded = False
        self.screen = "shown"
        if not self.faded_in:
            self.faded_in = True
            rows.append("SET_PLACE_MODE 4")

    def c_screen_FadeChange(self, s, a, me, rows, nxt):
        # screen_FadeChange(wait, frames, from, to): a fade between two brightness levels (EoS's
        # nights: 0 -> 192). The GBA fades in to full brightness: the night maps are dark already.
        w, f = ival(a[0]), ival(a[1])
        if ival(a[2]) == 0:
            self.c_screen_FadeIn(s, [("num", w), ("num", f)], me, rows, nxt)
            rows[-2 if rows[-1] == "SET_PLACE_MODE 4" else -1] += f"   # EoS {s.src} (to full brightness)"
            return
        return False

    def c_screen_FadeInAll(self, s, a, me, rows, nxt):
        self.c_screen_FadeIn(s, a, me, rows, nxt)
        rows.append("FADE2_IN wait=TRUE frames=0")

    def c_screen_FadeOut(self, s, a, me, rows, nxt):
        if self.main_cg and me is None:
            cg, frames, rr, idx = self.main_cg
            rr[idx] = f"SKY_CUTAWAY cg={cg} frames={max(60, frames)}   # EoS: the main screen's picture (and its waits)"
            rows.append(f"# eos: {s.src} (the CG fades out itself)")
            self.main_cg = None
            return
        self.flush_cg(rows)
        w, f = ival(a[0]), ival(a[1])
        if me is None and w:
            self.close_batches()
        rows.append(f"FADE_OUT wait={'TRUE' if w else 'FALSE'} frames={f}")
        self.screen = "black"

    def c_screen_FadeOutAll(self, s, a, me, rows, nxt):
        self.c_screen_FadeOut(s, a, me, rows, nxt)
        rows.append("FADE2_OUT wait=TRUE frames=0")
        self.text_faded = True

    def white(self, s, a, me, rows, kind):
        w, f = ival(a[0]), ival(a[1])
        if me is None and w:
            self.close_batches()
        rows.append(f"FLASH_TO wait={'TRUE' if w else 'FALSE'} kind={kind} frames={f} color=RGB_U32(0xFF, 0xFF, 0xFF)")

    def c_screen_WhiteOut(self, s, a, me, rows, nxt):
        self.white(s, a, me, rows, "PALUTIL_KIND_05")
        if self.screen != "white_all" or (self.chapter_n or 0) < 24:
            self.screen = "white"     # a white of everything stays one: only FadeInAll takes it off

    def c_screen_WhiteOutAll(self, s, a, me, rows, nxt):
        self.white(s, a, me, rows, "PALUTIL_KIND_01")
        self.screen = "white_all"

    def c_screen_FlushOut(self, s, a, me, rows, nxt):
        # screen_FlushOut(wait, ?, kind, r, g, b)
        w, f = ival(a[0]), ival(a[2])
        col = ", ".join(f"0x{ival(x):02X}" for x in a[3:6])
        if all(ival(x) == 0 for x in a[3:6]):
            # EoS tints the map and the sprites, the text windows as they are (melonDS,
            # against the levels' own colours). The kind picks the tint, whatever the
            # chapter: 8, a memory or flashback (m02d0112, m03d0312, m03d0812 sector 0,
            # m09d0212, m13d0712, m14d0812, ...), warm (R, G x3/4, B x1/2); 6, a
            # dimensional scream's vision (m03d0812 sector 1, m05d0314 sector 1),
            # violet, and m15b0904's vision of Crystal Lake blue (R x1/2, G x9/16).
            if f == 8:
                tint = "SKY_VISION_TINT_WARM"
            elif self.chapter_n in (13, 14, 15, 16, 17) and not self.name.startswith("m05"):
                tint = "SKY_VISION_TINT_BLUE"
            else:
                tint = "TRUE"
            if self.chapter5 and self.screen == "black":
                # after the scream (c00a0701 leaves the screen white): clear the white under
                # the black first, as chapter 3's m03d0313
                rows.append("FADE_OUT wait=TRUE frames=0")
                rows.append("FLASH_FROM wait=TRUE kind=PALUTIL_KIND_01 frames=0 color=RGB_U32(0xFF, 0xFF, 0xFF)")
            rows.append(f"SKY_VISION_TINT on={tint}   # EoS {s.src}")
            self.vision_tint = True
            if self.chapter_n in (13, 14, 15, 16, 17) and self.screen.startswith("white"):
                # a sector-1 vision right after the scream (c00a0701 leaves every palette
                # white, the text windows' too): the fade in clears them all
                self.screen = "white_all"
            return
        rows.append(f"FLASH_TO wait={'TRUE' if w else 'FALSE'} kind=PALUTIL_KIND_05 frames={f} color=RGB_U32({col})")

    def c_screen_FlushIn(self, s, a, me, rows, nxt):
        if all(ival(x) == 0 for x in a[3:6]):
            # the tint's end (also a FlushIn met before its FlushOut in the text, as
            # m15b0904's sector-1 end above the sector-1 start, m05a0606's)
            rows.append(f"SKY_VISION_TINT on=FALSE   # EoS {s.src}")
            self.vision_tint = False
            return
        w, f = ival(a[0]), ival(a[2])
        col = ", ".join(f"0x{ival(x):02X}" for x in a[3:6])
        rows.append(f"FLASH_FROM wait={'TRUE' if w else 'FALSE'} kind=PALUTIL_KIND_05 frames={f} color=RGB_U32({col})")

    def c_screen2_FadeIn(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src} (the top screen)")

    def c_screen2_FadeOut(self, s, a, me, rows, nxt):
        # A scene-start top-screen picture that fades back out before the main
        # scene shows is a brief insert (the night sky over the guild): show
        # it as a cutaway. One that stays up is the scene's base picture,
        # discarded by flush_cg when the main scene begins.
        if self.cg_open and len(self.cg_open) > 4 and self.cg_open[4]:
            self.flush_cg(rows, brief=True)
        rows.append(f"# eos: {s.src} (the top screen)")

    c_screen2_FlushOut = c_screen2_FlushIn = c_back2_SetMode = c_screen2_FadeIn

    def c_camera2_SetPositionMark(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src} (the top screen's view)")

    def c_back2_SetGround(self, s, a, me, rows, nxt):
        """A picture on EoS's top screen. Before the scene shows: a pan from it (if there is one) or
        the picture; in the middle of a scene: the scene fades out, the CG shows, the scene fades in."""
        still, pan = self.cg_of(a[0][1])
        if not self.faded_in or (self.screen == "black" and not self.cg_open):   # a scene starts
            self.base_cg = still
            if pan:
                self.pending_pan = pan
            else:
                # Defer: if screen2_FadeOut follows before the main scene
                # shows, this is a brief insert (e.g. the night sky); flush_cg
                # turns it into a cutaway then. A still that stays up for the
                # whole scene is chapter 1's base picture (m01a0301, m01a0702)
                # and is discarded back to this comment when the scene begins.
                # The 60 initial frames are its FadeIn; flush_cg adds FadeOut's.
                rows.append(None)
                self.cg_open = [still, len(rows) - 1, rows, 60, True,
                                f"# eos: {s.src} (the top screen's picture: {still}; left out as in chapter 1)"]
            return
        self.flush_cg(rows)
        if still == getattr(self, "base_cg", None):
            rows.append(f"# eos: {s.src} (the top screen's picture again)")
            return
        rows.append("FADE_OUT wait=TRUE frames=20   # fade the scene out and back in around the CG")
        rows.append(None)          # the SKY_CUTAWAY, once its frames are known
        self.cg_open = [still, len(rows) - 1, rows, 0]

    def flush_cg(self, rows, brief=False):
        if not self.cg_open:
            return
        still, idx, rr, frames = self.cg_open[:4]
        if len(self.cg_open) > 4 and self.cg_open[4] and not brief:
            rr[idx] = self.cg_open[5]
            self.cg_open = None
            return
        rr[idx] = f"SKY_CUTAWAY cg={still} frames={max(60, frames + 60)}   # EoS: the top screen's picture"
        if not brief:
            rr.insert(idx + 1, "FADE_IN wait=TRUE frames=20")
        self.cg_open = None

    def c_back_SetGround(self, s, a, me, rows, nxt):
        lv = re.sub(r"^LEVEL_", "", a[0][1])
        if lv in MAIN_CGS:
            rows.append(None)      # the SKY_CUTAWAY, once its frames are known (screen_FadeOut)
            self.main_cg = [MAIN_CGS[lv], 0, rows, len(rows) - 1]
            return
        if lv == "S14P01A" and self.chapter_n == CAFE_CHAPTER:
            # Project P's slides (s30a0303): a level with no picture, its objects
            # (SKY_OBJ_S14P01A*) on black: the café's map hidden, the sprites shown
            rows += [f"SELECT_MAP {BLACK_MAPS[CAFE_CHAPTER]}   # EoS LEVEL_S14P01A: no picture, the slides (objects) on black",
                     "SKY_SHOW_MAP SKY_MAP_ONLY_HIDDEN"]
            self.hidden_map = True
            return
        if lv == "S04P01A":     # EoS's black level (voices in the dark): chapter 1's storm map, hidden
            black = ("SKY_GUILD_B1F" if self.chapter2 else "SKY_GUILD_DUSK_CH4" if self.chapter4
                     else "SKY_WATERFALL" if self.chapter5
                     else "SKY_GUILD_B2F_CH6" if self.chapter6
                     else "SKY_GUILD_B2F_CH6B" if self.chapter6b
                     else "SKY_GUILD_B2F_CH7" if self.chapter7
                     else "SKY_FOGBOUND_LAKE_VIEW" if self.chapter8
                     else BLACK_MAPS[self.chapter_n] if self.chapter_n in BLACK_MAPS
                     else "SKY_MT_BRISTLE_PEAK" if self.chapter3
                     else "SKY_STORM_SEA")   # a map of the scene's station
            rows += [f"SELECT_MAP {black}   # EoS LEVEL_S04P01A: a black screen", "SKY_SHOW_MAP FALSE"]
            self.hidden_map = True
            return
        if getattr(self, "hidden_map", False):
            rows.append("SKY_SHOW_MAP TRUE")
            self.hidden_map = False
        if me is None:
            # SELECT_MAP deletes every actor and object: what is on the map is gone
            # (supervision_RemoveActing after it has nothing to remove)
            self.close_batches()
            for e in self.ents:
                if e.spawned and not e.destroyed:
                    e.destroyed = True
        rows.append(f"SELECT_MAP {self.map_of(lv)}")

    def c_back_SetBackEffect(self, s, a, me, rows, nxt):
        # EoS's background effects (SkyChapter3.md, "The visions"): 3 the lightning in the crew
        # room at night (one run of g01p07c's palette animation), 1 back to the plain map, 2
        # v03p09a's two layers blended; SKY_BACK_EFFECT plays them (src/sky_back_effect.c)
        n = ival(a[0])
        if n in (1, 2, 3):
            rows.append(f"SKY_BACK_EFFECT {n}   # EoS {s.src}")
            return
        return False

    def c_back_SetEffect(self, s, a, me, rows, nxt):
        if tuple(ival(x) for x in a) == (5, 0):
            rows.append(f"# eos: {s.src} (with back_SetBackEffect(2): SKY_BACK_EFFECT 2 blends the layers)")
            return
        return False

    def c_back_SetBackScrollSpeed(self, s, a, me, rows, nxt):
        # the command's operands are s16 (1/256 units): clamp EoS's fastest
        # scrolls (-200 px/s at the crossing) instead of wrapping around
        clamp = lambda v: max(-32768, min(32767, speed256(v)))
        rows.append(f"SKY_BACK_SCROLL dx={clamp(a[0][1])} dy={clamp(a[1][1])}   # EoS {s.src}")

    def c_bgm2_ChangeVolume(self, s, a, me, rows, nxt):
        rows.append(f"SKY_AMBIENCE_VOLUME frames={ival(a[0])} volume={ival(a[1])}   # EoS {s.src}")

    def c_back_ChangeGround(self, s, a, me, rows, nxt):
        lv = re.sub(r"^LEVEL_", "", a[0][1])
        rows.append(f"SKY_CHANGE_GROUND map={self.map_of(lv)}   # EoS {s.src.rstrip(';')}: the actors stay")

    def c_back_SetBanner2(self, s, a, me, rows, nxt):
        title = self.text(a[-1]).replace("\\n", " ")
        if self.chapter2 and "New Guild" in title:
            # chapter 2's card (src/chapter_titles.c): EVENT_DIVIDE queues it as the scenario goes
            # from (3, 0) to (3, 1) and it shows at the next SELECT_MAP, as chapter 1's does
            rows.append(f"# eos: chapter card \"{title}\" ({s.src.split('{')[0].strip()}): shown at the next "
                        "SELECT_MAP (src/chapter_titles.c, queued by EVENT_DIVIDE)")
            rows.append(f"SELECT_MAP {self.map_of(self.level)}   # the chapter card, before the scene's pictures")
            self.banner = True
            return
        if self.chapter3 and " ".join(title.split()) == CARDS.get(self.chapter_n):
            # chapter 3's / 4's card (src/chapter_titles.c): SKY_CHAPTER_CARD queues it, the next map load shows it;
            # the card's number is EoS's own (back_SetBanner2's fifth argument)
            num = ival(a[4]) if len(a) > 5 and ival(a[4]) else self.chapter_n
            rows.append(f"SKY_CHAPTER_CARD {num}   # EoS chapter card \"{title}\" ({s.src.split('{')[0].strip()})")
            rows.append(f"SELECT_MAP {self.map_of(self.level)}   # the chapter card shows at this map load")
            self.banner = True
            return
        if self.chapter3:
            rows.append(f"# eos: a later chapter's card \"{title}\" ({s.src.split('{')[0].strip()}): "
                        f"not this chapter's ({self.chapter_n})")
            return
        rows.append(f"# TODO eos: chapter card \"{title}\" ({s.src.split('{')[0].strip()}): "
                    "sky_chapter_card / chapter_titles.h")
        self.todo += 1

    def c_supervision_Acting(self, s, a, me, rows, nxt):
        n = ival(a[0])
        if n is None or n >= len(self.layers):
            return False
        layer = self.layers[n]
        acts = [e for e in layer if not e.is_object]
        objs = [e for e in layer if e.is_object]
        for e in layer:
            e.spawned, e.destroyed = True, False
            e.px, e.py = e.d["x"] * 8, e.d["y"] * 8
            e.facing = DIRS.get(e.d.get("dir") or "", "SOUTH")
        self.acting = getattr(self, "acting", []) + [n]
        if me is None and objs and (self.chapter_n or 0) >= 24 and any(e.is_object and e.destroyed for e in self.ents):
            # a deleted object goes a frame later: until then it holds one of the two object palettes
            rows.append("WAIT 2   # (the deleted objects are gone)")
        if acts and (self.chapter_n or 0) >= 16:
            # an actor that names itself again (UPDATE_NAME ACTOR_SELF) loses its face's
            # place: the next PORTRAIT gives it in full
            self.placed.clear()
        if self.perf_layers[n]:
            self.perf_pos = {i: (p["x"] * 8 + (4 if p["xo"] >= 2 else 0), p["y"] * 8 + (4 if p["yo"] >= 2 else 0))
                             for i, p in enumerate(self.perf_layers[n])}
        if (acts and objs) or (n == 0 and acts):    # sector 0: SELECT_ENTITIES, as chapter 1
            rows.append(f"SELECT_ENTITIES group=-1 sector={n}   # EoS supervision_Acting({n})")
        elif acts:
            rows.append(f"SELECT_LIVES group=-1 sector={n}   # EoS supervision_Acting({n})")
        elif objs:
            rows.append(f"SELECT_OBJECTS group=-1 sector={n}   # EoS supervision_Acting({n})")
        else:
            rows.append(f"# eos: {s.src} (only the camera's performer)")
        if n == 0 and getattr(self, "pending_fade_in", False) and me is None:
            # the scene went on on the map as it was: it shows once its actors are back
            rows += ["FADE_IN wait=TRUE frames=0   # (the map as it was)", "SET_PLACE_MODE 4"]
            self.pending_fade_in = False
            self.faded_in, self.screen = True, "shown"

    def c_supervision_RemoveActing(self, s, a, me, rows, nxt):
        n = ival(a[0])
        if n is None or n >= len(self.layers):
            return False
        for e in self.layers[n]:
            if e.spawned and not e.destroyed:
                self.emit(e, me, rows, f"END_DELETE   # EoS supervision_RemoveActing({n})")
                e.destroyed = True
                if e.batches:
                    e.batches[-1].open = False
        rows.append(f"# eos: {s.src}")

    def c_supervision_SpecialActing(self, s, a, me, rows, nxt):
        k = tuple(ival(x) for x in a)
        mode = {(4, -4, 8): "KRABBY_SAND", (5, -2, 4): "KRABBY_SUNSET"}.get(k)   # chapter 1
        if mode is None and k == (7, 0, 0) and self.chapter5:
            # chapter 5's flood in the depths (m05d0616): src/sky_flood.c. EoS's crest is 55 px
            # down its 192-px screen; the GBA's view of the same camera is 16 px lower
            rows.append(f"SKY_FLOOD top=38   # EoS {s.src}: the flood")
            return
        if mode is None and k == (3, 0, 0) and self.chapter5:
            rows.append(f"SKY_FLOOD top=0   # EoS {s.src}: the screen effect ends")
            return
        if mode is None:
            return False
        rows.append(f"SKY_BUBBLES {mode}   # EoS {s.src}")

    def c_supervision2_SpecialActing(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src} (the top screen)")

    def c_supervision_StationCommon(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src} (the map's own NPCs: none in a scene)")

    def c_supervision_Station(self, s, a, me, rows, nxt):
        return self.c_supervision_StationCommon(s, a, me, rows, nxt)

    def c_debug_Print(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src}")

    # ---- camera
    def c_camera_SetMyself(self, s, a, me, rows, nxt):
        t = self.target(s, me)
        self.end_pan(me, rows)
        if isinstance(t, tuple):
            pos = self.perf_pos.get(t[1])
            if pos is None:
                return False
            self.camera = ("perf", t[1])
            if self.main_cg:
                rows.append(f"# eos: {s.src} (the CG's view, as cropped)")
                return
            rows.append(f"SKY_CAMERA_SET x={pos[0] + 4 - 120} y={pos[1] + 4 - 80}   # EoS camera_SetMyself<performer {t[1]}>")
            return
        if isinstance(t, Entity):
            self.camera = ("ent", t)
            self.emit(t, me, rows, "CAMERA_INIT_PAN   # the camera follows")
            return
        return False

    def end_pan(self, me, rows):
        if self.camera and self.camera[0] == "ent":
            self.emit(self.camera[1], me, rows, "CAMERA_END_PAN")
        self.camera = None

    # -- EoS's world map (S01P01A: MAP_SKY_WORLD_MAP, the level-1 panel; chapter 5)
    def wm_view(self, a):
        m = WORLD_MAP_MARKS.get(ival(a[0]))
        if m is None:
            return None
        # EoS centres its view 11 px above the mark (melonDS); inside the 504x336 map
        return (max(0, min(504 - 240, m[0] - 120)), max(0, min(336 - 160, m[1] - 11 - 80)))

    def c_worldmap_SetCamera(self, s, a, me, rows, nxt):
        v = self.wm_view(a)
        if v is None:
            return False
        self.wm_cam = v
        rows.append(f"SKY_CAMERA_SET x={v[0]} y={v[1]}   # EoS {s.src}")

    def c_worldmap_MoveCamera(self, s, a, me, rows, nxt):
        v, old = self.wm_view(a), getattr(self, "wm_cam", None)
        if v is None or old is None:
            return False
        self.wm_cam = v
        dx, dy = v[0] - old[0], v[1] - old[1]
        if dy:
            rows.append(f"SKY_CAMERA_MOVE dy={dy} speed=512   # EoS {s.src}")
        if dx:
            rows.append(f"SKY_CAMERA_MOVE_X dx={dx} speed=512" + ("" if dy else f"   # EoS {s.src}"))

    def c_worldmap_SetMessagePlace(self, s, a, me, rows, nxt):
        # EoS places the message window on a mark; no message shows over the
        # GBA's world map here (m23a0101: no line follows before the fade out)
        rows.append(f"# eos: {s.src} (no message shows)")

    def c_worldmap_SetMode(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src} (MAP_SKY_WORLD_MAP is the level-1 panel: S01P01A's first)")

    def c_worldmap_SetLevel(self, s, a, me, rows, nxt):
        # EoS's world map levels are S01P01A's panels (fewer clouds each):
        # MAP_SKY_WORLD_MAP is level 1, WORLD_MAP_LEVELS the later ones
        n = ival(a[0])
        if n not in WORLD_MAP_LEVELS:
            rows.append(f"# eos: {s.src} (MAP_SKY_WORLD_MAP is the level-1 panel: S01P01A's first)")
            return
        rows.append(f"SKY_CHANGE_GROUND map={WORLD_MAP_LEVELS[n]}   # EoS {s.src}: S01P01A's level-{n} panel")

    def c_worldmap_ChangeLevel(self, s, a, me, rows, nxt):
        # the clouds part: they dissolve over the old panel, the next one's edges form
        n = ival(a[0])
        if n not in WORLD_MAP_LEVELS:
            rows.append(f"# eos: {s.src} (no panel of the GBA's for level {n})")
            return
        rows += [f"SKY_CLOUDS_PART level={n}   # EoS {s.src}",
                 "WAIT 40",
                 f"SKY_CHANGE_GROUND map={WORLD_MAP_LEVELS[n]}   # S01P01A's level-{n} panel",
                 "WAIT 40"]

    def c_worldmap_SetMark(self, s, a, me, rows, nxt):
        m = WORLD_MAP_MARKS.get(ival(a[0]))
        if m is None:
            return False
        rows.append(f"SKY_WORLD_MARK what=1 x={m[0]} y={m[1]}   # EoS {s.src}")

    def c_worldmap_SetArrow(self, s, a, me, rows, nxt):
        m = WORLD_MAP_MARKS.get(ival(a[0]))
        if m is None:
            return False
        rows.append(f"SKY_WORLD_MARK what=2 x={m[0]} y={m[1]}   # EoS {s.src}")

    def c_worldmap_DeleteArrow(self, s, a, me, rows, nxt):
        rows.append(f"SKY_WORLD_MARK what=3 x=0 y=0   # EoS {s.src}")

    def c_camera_SetMyPosition(self, s, a, me, rows, nxt):
        t = self.target(s, me)
        if not isinstance(t, Entity):
            return False
        self.end_pan(me, rows)
        rows.append(f"SKY_CAMERA_SET x={t.px + 4 - 120} y={t.py + 4 - 80}   # EoS {s.src}")

    def c_camera_SetPositionMark(self, s, a, me, rows, nxt):
        p = a[0]
        self.end_pan(me, rows)
        rows.append(f"SKY_CAMERA_SET x={int(p[2] * 8) + 4 - 120} y={int(p[3] * 8) + 4 - 80}   # EoS {s.src}")

    def perf_move_to(self, s, a, rows, mode, idx):
        spd = float(a[0][1])
        pos = self.perf_pos.get(idx)
        if pos is None:
            return False
        if mode == "offset":
            dx, dy = ival(a[1]), ival(a[2])
        elif mode == "lives":
            o = self.ent(a[1][1])
            if o is None:
                return False
            dx, dy = o.px + 4 - pos[0], o.py + 4 - pos[1]
        else:
            p = a[1]
            dx, dy = int(p[2] * 8 + 4) - pos[0], int(p[3] * 8 + 4) - pos[1]
        self.perf_pos[idx] = (pos[0] + dx, pos[1] + dy)
        if self.main_cg:
            frames = int(math.ceil(math.hypot(dx, dy) / spd)) if spd else 0
            self.perf_move = (idx, self.now + frames)
            rows.append(f"# eos: {s.src} (the CG's view, as cropped)")
            return
        if self.camera != ("perf", idx):
            rows.append(f"# eos: {s.src} (the camera's performer, not followed now)")
            return
        frames = int(math.ceil(math.hypot(dx, dy) / spd)) if spd else 0
        self.perf_move = (idx, self.now + frames)
        if dy:
            rows.append(f"SKY_CAMERA_MOVE dy={dy} speed={speed256(spd)}   # EoS {s.src}")
        if dx:
            rows.append(f"SKY_CAMERA_MOVE_X dx={dx} speed={speed256(spd)}" + ("" if dy else f"   # EoS {s.src}"))

    def c_camera_SetEffect(self, s, a, me, rows, nxt):
        mode, amp, per = ival(a[0]), ival(a[1]), a[2][1]
        if mode == 0:
            rows.append("CAMERA_SHAKE mode=OFF amp=0 period=0")
        else:
            rows.append(f"CAMERA_SHAKE mode=CUSTOM amp={amp} period={int(per)}   # EoS {s.src}")

    # ---- items, flow
    def c_item_Set(self, s, a, me, rows, nxt):
        self.items[ival(a[0])] = ival(a[1])
        rows.append(f"# eos: {s.src} (item slot {ival(a[0])}: {self.item_name(ival(a[1]))})")

    def flow(self, s, a, me, rows, nxt):
        rows.append(f"# eos: {s.src.rstrip(';')}: the GBA's event scripts chain the scenes "
                    "(src/data/ground/sky/sky_ch2_events.h)")

    def c_supervision_ExecuteCommon(self, s, a, me, rows, nxt):
        # a free-roam script starts the next story coroutine (chapter 3: sky_ch3_events.h)
        ev = CH3_EVENTS.get(a[0][1]) if self.chapter3 and a else None
        if ev is None:
            return False
        rows.append(f"EXECUTE_FUNCTION {ev}   # EoS {s.src}")

    c_supervision_ExecuteStationCommon = c_supervision_LoadStation = c_supervision_ExecuteActing = flow
    c_main_SetGround = c_back_SetDungeonBanner = flow

    def c_main_EnterDungeon(self, s, a, me, rows, nxt):
        d = ival(a[0])
        if self.chapter3:
            if d == -1:      # EoS enters the dungeon set just before, after its team set-up menu
                rows.append(f"# eos: {s.src} (the dungeon entered above)")
                return
            if d in DUNGEONS_CH3:
                rows.append(f"NEXT_DUNGEON frames={ival(a[1]) or 30} dungeon={DUNGEONS_CH3[d]}   # EoS main_EnterDungeon({d})")
                return
        if d not in DUNGEONS:
            return False
        name = DUNGEONS[d]
        if name.startswith("SKY_"):
            self.use("dungeon", "SCRIPT_DUNGEON_" + name)
        rows.append(f"NEXT_DUNGEON frames={ival(a[1]) or 30} dungeon={name}   # EoS main_EnterDungeon({d})")


def est_frames(line) -> int:
    """About how long an actor's command takes (for the station's sense of time)."""
    if not isinstance(line, str):
        return 0
    m = re.match(r"(WALK_RELATIVE|MOVE_RELATIVE) speed=(\d+) dx=(-?\d+) dy=(-?\d+)", line)
    if m:
        spd = int(m.group(2)) or 256
        return int(math.ceil(math.hypot(int(m.group(3)), int(m.group(4))) * 256 / spd))
    m = re.match(r"WAIT (\d+)", line)
    if m:
        return int(m.group(1))
    m = re.match(r"ROTATE_\w+ (?:speed=)?(\d+)", line)
    if m:
        return 2 * int(m.group(1))
    if line.startswith("CALL_SCRIPT"):
        return 45 if "LOOK_AROUND" in line or "WAKEUP" in line else (6 if "JUMP" in line else 30)
    if line.startswith("STOP_ANIMATION"):
        return 20
    return 0


def without_preloads(stmts):
    """EoS preloads a scene's layers before it opens: supervision_Acting(n) and at
    once supervision_RemoveActing(n). Translated, the object script's one batch
    became that END_DELETE, so the later Acting(n) deleted the object at its first
    cue (the station then waits for it for ever), and several layers at once need
    more object palettes than Red has. So both calls of such a pair are dropped."""
    lead = re.compile(r"supervision_(Remove)?Acting\((\d+)\)")
    out = list(stmts)
    calls = [(i, lead.match(x.src.strip())) for i, x in enumerate(out)]
    first = next((i for i, m in calls if m), None)
    if first is None:
        return out
    run = []
    for i, m in calls[first:]:
        if not m:
            break
        run.append((i, bool(m.group(1)), int(m.group(2))))
    gone = {n for _, removed, n in run if removed} & {n for _, removed, n in run if not removed}
    drop = {i for i, _, n in run if n in gone}
    return [x for i, x in enumerate(out) if i not in drop]


def walk(stmts):
    for s in stmts:
        yield s
        yield from walk(s.body)
        for _, b in s.cases:
            if isinstance(b, list):
                yield from walk(b)
        for _, b in s.elifs:
            yield from walk(b)
        if s.orelse:
            yield from walk(s.orelse)


def ends(body) -> bool:
    if not body or not isinstance(body, list):
        return False
    last = body[-1]
    return last.kind == "jump" or (last.kind == "ctrl" and last.name in ("end", "return", "hold"))


# ---------------------------------------------------------------- writing the scene file

def render_rows(rows, labels_seen=None) -> list:
    out = []
    for r in rows:
        if r is None:
            continue
        if isinstance(r, Dispatch):
            out.append("    " + r.render())
        elif isinstance(r, tuple) and r[0] == "LABEL":
            out.append(f"  LABEL {r[1]}")
        elif r.startswith("#"):
            out.append("    " + r)
        else:
            out.append("    " + r)
    return out


def entity_script(e: Entity) -> list:
    """An actor's or object's script: init, its own coroutine, then the station's commands."""
    out = [f"script {e.sname}   # EoS {'object' if e.is_object else 'actor'} {e.eos}, layer {e.layer}", "    DEBUGINFO"]
    if not e.is_object:
        out += ["    SELECT_ANIMATION 2", f"    UPDATE_NAME kind=ACTOR_SELF who={e.npc} id=0x0"]
    out.append("    CLEAR_OBJ_FLAGS INTERACT_MASK   # scripted: no collision")
    if e.own:
        out.append(f"    # EoS: its own coroutine (def ... for {'object' if e.is_object else 'actor'} {e.eos})")
        out += render_rows(e.own)
        if e.batches and getattr(e, "handed_over", False):
            out.append("    # (then the station's commands, below)")
        elif e.batches:
            out.append("    # TODO eos: the station also sends this one commands (below), which its own coroutine never reaches")
    if not e.batches:
        if not e.own:
            out.append("    HALT")
        out.append("end")
        return out
    if not e.table:
        for b in e.batches:
            out.append(f"    AWAIT_CUE {e.cmd_cue}")
            out += deleting(render_rows(b.rows), b, e)
            if b.rows and b.rows[-1].startswith("END_DELETE"):
                break
            if b.waited:
                out.append(f"    AWAIT_CUE_COND {e.done_cue} 0   # done: the station waits for this")
        else:
            out.append("    HALT")
        out.append("end")
        return out
    top = 3000
    out.append(f"  LABEL {top}")
    out.append(f"    AWAIT_CUE {e.cmd_cue}")
    for b in e.batches:
        out.append(f"    COND_EQUAL {b.k} {top + b.k}")
    out.append(f"    JUMP_LABEL {top}")
    for b in e.batches:
        out.append(f"  LABEL {top + b.k}")
        out += deleting(render_rows(b.rows), b, e)
        if b.rows and b.rows[-1].startswith("END_DELETE"):
            continue
        if b.waited:
            out.append(f"    AWAIT_CUE_COND {e.done_cue} 0   # done: the station waits for this")
        out.append(f"    JUMP_LABEL {top}")
    out.append("end")
    return out


def deleting(rows, b, e):
    """A batch that ends with the actor deleted (EoS Destroy) and that the station
    waits for (WaitExecuteLives: EoS returns once the actor is gone) reports done
    just before it goes: a deleted actor never reports."""
    if b.waited and b.rows and b.rows[-1].startswith("END_DELETE"):
        i = max(i for i, r in enumerate(rows) if r.strip().startswith("END_DELETE"))
        rows = rows[:i] + [f"    AWAIT_CUE_COND {e.done_cue} 0   # done: the station waits for this (it goes)"] + rows[i:]
    return rows


# the label argument of each command that jumps (a label is the argByte: under 256)
LABEL_ARGS = {"LABEL": "label", "JUMP_LABEL": "label", "CHOICE": "label", "COND": "t", "COND_EQUAL": "t",
              "COND_VAR": "t", "CJUMP_DIR_TO_LINK": "l"}


def renumber_labels(model) -> dict:
    """Each script's labels as 0, 1, 2... in the order they appear: the translator's (EoS's
    label numbers, its own from 1000) do not fit the byte a label is."""
    known = scenes.cmds.all_commands()
    for b in model["blocks"]:
        if b["type"] != "script":
            continue
        rows = [r for r in b["rows"] if r.get("type") == "cmd"]
        new = {}

        def arg(r):
            op = r["op"]
            name = LABEL_ARGS.get(op) or ("l" if op.startswith("JUMPIF") else None)
            names = [a["name"] for a in known[op]["args"]]
            return names.index(name) if name in names else None
        for r in rows:
            if r["op"] == "LABEL" and r["args"][0] not in new:
                new[r["args"][0]] = str(len(new))
        for r in rows:
            j = arg(r)
            if j is not None and re.fullmatch(r"\d+", r["args"][j]):
                if r["args"][j] not in new:
                    new[r["args"][j]] = str(len(new))
                r["args"][j] = new[r["args"][j]]
    return model


class SceneFile:
    """The scripts of one map: one group each."""

    def __init__(self, level, rom=None, prefix=None, debug_file=None, first_group=0, chapter=None):
        self.level = level
        self.chapter = chapter
        self.rom = rom
        self.prefix, self.debug_file, self.first_group = prefix, debug_file, first_group
        self.groups = []      # (Translator, eos script name)
        self.slots = {"PLAYER": 0, "PARTNER": 1}
        self.notes = []
        self.item_names, self.item_consts = {}, {}

    def add(self, text, ssa, sector=None):
        tr = Translator(text, ssa, group=self.first_group + len(self.groups), rom=self.rom, notes=self.notes,
                        chapter=self.chapter, sector=sector)
        tr.slots = self.slots
        tr.item_names, tr.item_consts = self.item_names, self.item_consts
        for e in tr.ents:
            if e.npc:
                tr.npc_slot(e.npc)
        tr.prev_screen = self.groups[-1].screen if self.groups else ""
        tr.run()
        self.groups.append(tr)
        return tr

    def text(self, header=()) -> str:
        lvl = self.level.lower()
        out = [f"prefix {self.prefix or f's_sky_{lvl}_'}",
               f"debug_file {self.debug_file or f'src/data/ground/sky/sky_{lvl}_scenes.h'}", ""]
        out += [f"# {h}" if h else "#" for h in header]
        out.append("#")
        for tr in self.groups:
            out.append(f"#   group {tr.group}  {tr.name}  (EoS SCRIPT/{tr.level}/{tr.name}.ssb)")
        out += ["", "```c", '#include "sky_story.h"', "```", ""]
        defines_at = len(out)
        out += ["", "# ROTATE_TO_LIVES takes a lives kind, not an NPC slot.", "```c",
                "#define LIVES_KIND_PLAYER 0", "#define LIVES_KIND_PARTNER 34", "```"]
        refs = []             # per group: the NPC names its text, portraits and speakers use
        stations, sectors = [], []
        for g in range(self.first_group):    # groups made by hand (gs180's free roam): a placeholder
            out += ["", f"script g{g}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # placeholder (made by hand)",
                    "    DEBUGINFO", "    SELECT_MAP SKY_GUILD_B2F", "    JUMP_SCRIPT COMMON_ENTER", "end"]
            stations.append(f"g{g}_s0_station")
            sectors.append((g, [f"    sector station={g}"]))
        for tr in self.groups:
            out += ["", "# " + "-" * 72, f"# group {tr.group}: EoS {tr.name} ({tr.level})", "# " + "-" * 72, ""]
            st = tr.station
            # every name the group's text uses or speaks with, bound at the start: an actor may
            # speak before its layer is on the map (off screen, in the dark)
            named = sorted(getattr(tr, "named", set()))
            rows = list(st.rows)
            # names the text uses for actors not on the map (chapter 1's g3 station)
            for n in named:
                if n in ("PLAYER", "PARTNER"):
                    rows.insert(2, f"UPDATE_NAME kind=ACTOR_TYPE who={n} id={'0x21' if n == 'PLAYER' else '0x22'}")
                else:
                    kind = next((k for _, (npc, k) in ACTORS.items() if npc == n), f"SKY_LIVES_{n}")
                    rows.insert(2, f"UPDATE_NAME kind=ACTOR_TYPE who={n} id={kind}   # the text names it")
            gl = [f"script {st.name} control=EVENT_CONTROL type=SCRIPT_TYPE_07", "    DEBUGINFO"]
            gl += render_rows(rows)
            gl.append("end")
            stations.append(st.name)
            ents = []
            for e in tr.ents:
                ents.append(entity_script(e))
            used = set()
            for ln in gl + [x for el in ents for x in el]:
                if ln.lstrip().startswith("UPDATE_NAME kind=ACTOR_SELF"):
                    continue
                used.update(re.findall(r"\bwho=([A-Z]\w*)", ln))
                used.update(re.findall(r"@([A-Z]\w*)@", ln))
                used.update(re.findall(r"^\s*PORTRAIT_POS NPC_([A-Z]\w*)", ln))
            refs.append(used)
            for el in ents:        # an actor nobody names or shows needs no name slot (there are 10)
                npc = re.search(r"UPDATE_NAME kind=ACTOR_SELF who=(\w+)", "\n".join(el))
                if npc and npc.group(1) not in used:
                    el[:] = [x for x in el if not x.lstrip().startswith("UPDATE_NAME kind=ACTOR_SELF")]
                gl += [""] + el
            out += gl
            secs = []
            for li, layer in enumerate(tr.layers):
                acts = [e for e in layer if not e.is_object]
                objs = [e for e in layer if e.is_object]
                if acts:
                    out += ["", f"actors g{tr.group}_s{li}_lives"]
                    for e in acts:
                        d = e.d
                        out.append(f"    actor kind={e.kind} facing={DIRS.get(d.get('dir') or '', 'SOUTH')} "
                                   f"x={tiles(d['x'], d['xo'])} y={tiles(d['y'], d['yo'])} script={e.sname}   # EoS {e.eos}")
                    out.append("end")
                if objs:
                    out += ["", f"objects g{tr.group}_s{li}_objs"]
                    for e in objs:
                        d = e.d
                        out.append(f"    object kind={e.kind} w={d['w']} h={d['h']} "
                                   f"x={tiles(d['x'], d['xo'])} y={tiles(d['y'], d['yo'])} script={e.sname}   # EoS {e.eos}")
                    out.append("end")
                sec = "    sector"
                if acts:
                    sec += f" actors=g{tr.group}_s{li}_lives"
                if objs:
                    sec += f" objects=g{tr.group}_s{li}_objs"
                if li == 0:
                    sec += f" station={tr.group}"
                secs.append(sec)
            if not secs:
                secs.append(f"    sector station={tr.group}")
            sectors.append((tr.group, secs))
        # name slots: the hero 0, the partner 1, the others 2..9 so that no two names one
        # group uses share a slot (the GBA has 10: gFormatBuffer_Names, MAX_TEXTBOX_PORTRAITS)
        slot = {"PLAYER": 0, "PARTNER": 1}
        rebind = set()
        names = sorted({n for u in refs for n in u} | set(self.slots), key=lambda n: (
            -sum(n in u for u in refs), n))
        for n in names:
            if n in slot:
                continue
            taken = {slot[m] for u in refs if n in u for m in u if m in slot}
            free = [k for k in range(2, 10) if k not in taken]
            if not free:
                # more than 10 names in one scene (chapter 7's whole guild): the extra names
                # share slot 9 with its holder, each bound again right before it is used
                holder = next((m for m in slot if slot[m] == 9 and any(n in u and m in u for u in refs)), None)
                rebind.add(n)
                if holder:
                    rebind.add(holder)
                slot[n] = 9
                continue
            slot[n] = free[0]
        if rebind:
            fixed = []
            for ln in out:
                hit = [m for m in rebind if re.search(rf"\bwho={m}\b|@{m}@", ln)
                       and re.match(r"\s*(PORTRAIT|MSG_|ASK)", ln.lstrip() and ln)]
                for m in hit:
                    kind = next((k for _, (npc, k) in ACTORS.items() if npc == m), f"SKY_LIVES_{m}")
                    ind = re.match(r"\s*", ln).group(0)
                    fixed.append(f"{ind}UPDATE_NAME kind=ACTOR_TYPE who={m} id={kind}   # slot 9 is shared (more than 10 names)")
                fixed.append(ln)
            out = fixed
        out[defines_at:defines_at] = ["```c"] + [f"#define NPC_{n} {k}" for n, k in sorted(
            slot.items(), key=lambda x: (x[1], x[0]))] + ["```"]
        out = [re.sub(r"@([A-Z]\w*)@", lambda m: str(slot.get(m.group(1), 0)), ln) for ln in out]
        out += ["", "stations"] + [f"    {s}" for s in stations] + ["end"]
        for g, secs in sectors:
            out += ["", f"sectors g{g}"] + secs + ["end"]
        out += ["", "groups"] + [f"    g{g}" for g, _ in sectors] + ["end"]
        text = "\n".join(out) + "\n"
        # the canonical layout (and a check that it reads back)
        return scenes.serialize(renumber_labels(scenes.parse(text)))

    def unknown(self) -> dict:
        """Identifiers the file uses that do not exist yet, by kind."""
        out = {}
        for tr in self.groups:
            for k, n in tr.used:
                out.setdefault(k, set()).add(n)
        return out

    def stats(self) -> dict:
        return dict(translated=sum(t.translated for t in self.groups), todo=sum(t.todo for t in self.groups))


# ---------------------------------------------------------------- items (EoS ids -> names / Red ids)

def load_items(rom, sf: SceneFile):
    """EoS item names (for [s_item:N] and SKY_GIVE_ITEM), and Red's ITEM_* where the name is Red's too."""
    if rom is None:
        return
    try:
        from skytemple_files.data.str.handler import StrHandler
        cfg = rom.cfg
        st = StrHandler.deserialize(rom.rom.getFileByName("MESSAGE/text_e.str"), string_encoding=cfg.string_encoding)
        block = cfg.string_index_data.string_blocks["Item Names"]
        names = st.strings[block.begin:block.end]
    except Exception:
        return
    red = {}
    for line in (ROOT / "include" / "constants" / "item.h").read_text().splitlines():
        m = re.match(r"\s*(?:#define\s+)?(ITEM_[A-Z0-9_]+)\s*(=|,|\s+\d)", line)
        if m:
            red[m.group(1)] = True
    for i, nm in enumerate(names):
        clean = re.sub(r"\[[^\]]*\]", "", nm)
        sf.item_names[i] = clean
        const = "ITEM_" + re.sub(r"[^A-Z0-9]+", "_", clean.upper().replace("É", "E")).strip("_")
        if const in red:
            sf.item_consts[i] = const


# ---------------------------------------------------------------- comparing with a hand-made scene

def group_scripts(model, group: str) -> list:
    """The scripts of group `gN` of a scene model: its station(s), then its actors' and objects'."""
    blocks = {b.get("name"): b for b in model["blocks"] if b["type"] in ("script", "actors", "objects")}
    stations = [r["name"] for b in model["blocks"] if b["type"] == "stations" for r in b["rows"] if r["type"] == "station"]
    sec = next((b for b in model["blocks"] if b["type"] == "sectors" and b["name"] == group), None)
    if sec is None:
        raise SystemExit(f"no sectors {group}")
    out = []
    for r in sec["rows"]:
        if r.get("type") != "sector":
            continue
        if r.get("station") is not None:
            out.append(blocks[stations[int(r["station"])]])
        for k in ("actors", "objects"):
            if r.get(k):
                for row in blocks[r[k]]["rows"]:
                    for j in ("script", "script1", "script2", "script3"):
                        if row.get(j) and blocks[row[j]] not in out:
                            out.append(blocks[row[j]])
    return out


def cue_problems(model) -> list:
    """Cues that would leave a script waiting for ever, group by group: a station's
    ALERT_CUE / AWAIT_CUE_COND nobody waits for, an AWAIT_CUE nobody meets, and (in a station
    without labels) a different number of "done" meetings on the two sides."""
    out = []
    for b in model["blocks"]:
        if b["type"] != "sectors":
            continue
        scripts = group_scripts(model, b["name"])
        st, ents = scripts[0], scripts[1:]

        def cmds_of(blk, op):
            return [int(r["args"][0]) for r in blk["rows"] if r.get("type") == "cmd" and r["op"] == op
                    and re.fullmatch(r"\d+", r["args"][0])]
        labels = any(r.get("op") == "LABEL" for r in st["rows"])
        ent_await = [c for e in ents for c in cmds_of(e, "AWAIT_CUE")]
        ent_cond = [c for e in ents for c in cmds_of(e, "AWAIT_CUE_COND")]
        for c in set(cmds_of(st, "ALERT_CUE") + cmds_of(st, "AWAIT_CUE_COND")):
            if c >= 64 and c not in ent_await:
                out.append(f"{b['name']}: the station sends cue {c}, no script waits for it")
        for c in set(cmds_of(st, "AWAIT_CUE")):
            if c >= 64 and c not in ent_cond:
                out.append(f"{b['name']}: the station waits for cue {c}, no script sends it")
            if c >= 64 and not labels and cmds_of(st, "AWAIT_CUE").count(c) != ent_cond.count(c):
                out.append(f"{b['name']}: cue {c}: the station waits {cmds_of(st, 'AWAIT_CUE').count(c)} times, "
                           f"it is met {ent_cond.count(c)} times")
    return out


EMOTE_FUNCS = {"NOTICE_FUNC": "NOTICE", "QUESTION_FUNC": "QUESTION", "SWEAT_FUNC": "SWEAT", "SHOCK_FUNC": "SHOCK",
               "ANGRY_START_FUNC": "ANGRY", "SMILE_START_FUNC": "SMILE", "ANGRY_END_FUNC": "NONE", "SMILE_END_FUNC": "NONE"}
CATEGORIES = ("text", "portrait", "wait", "sound", "move", "turn", "emote/anim", "screen/camera/scene")


def features(scripts) -> dict:
    """What a group does, by category, for comparing two versions of a scene
    (cue plumbing, labels and per-actor setup left out)."""
    out = {c: [] for c in CATEGORIES}
    place = {}
    for b in scripts:
        for r in b["rows"]:
            if r.get("type") != "cmd":
                continue
            op, a = r["op"], [re.sub(r"^(EMOTION_|PLACEMENT_|DIRECTION_|DIR_TRANS_|MUS_|EMOTION_EFFECT_)", "", str(x)) for x in r["args"]]
            if op in ("MSG_NPC", "MSG_QUIET", "MSG_INSTANT", "MSG_OVERHEARD", "MSG_ON_BG_AUTO", "ASK2", "CHOICE"):
                t = re.sub(r"\s+", " ", a[-1].replace("\\n", " ")).strip()
                out["text"].append(t)
            elif op == "PORTRAIT":
                p = place.get(a[1]) if a[0] == "KEEP" else a[0]
                place[a[1]] = p
                out["portrait"].append(f"{a[1]} {a[2]} {p}")
            elif op in ("WAIT", "WAIT_RANDOM"):
                out["wait"].append(" ".join(a))
            elif op in ("FANFARE_PLAY2", "FANFARE_PLAY", "BGM_SWITCH", "BGM_FADEIN", "BGM_FADEOUT", "BGM_STOP",
                        "SKY_AMBIENCE", "SKY_AMBIENCE_FADEOUT", "WAIT_FANFARE2", "WAIT_FANFARE1"):
                out["sound"].append(f"{op} {' '.join(a)}")
            elif op in ("WALK_RELATIVE", "MOVE_RELATIVE", "MOVE_RELATIVE_POS", "HEIGHT_TO"):
                out["move"].append(f"{op} {' '.join(a)}")
            elif op.startswith("ROTATE_") or op == "SET_DIR_WAIT":
                out["turn"].append(f"{op} {' '.join(a)}")
            elif op == "EMOTION_EFFECT":
                out["emote/anim"].append(f"emote {a[0]}")
            elif op == "CALL_SCRIPT" and a[0] in EMOTE_FUNCS:
                out["emote/anim"].append(f"emote {EMOTE_FUNCS[a[0]]}")
            elif op == "CALL_SCRIPT" or op in ("SELECT_ANIMATION", "STOP_ANIMATION_ON_CURRENT_FRAME"):
                if not (op == "SELECT_ANIMATION" and a[0] == "2"):
                    out["emote/anim"].append(f"{op} {' '.join(a)}")
            elif op in ("FADE_IN", "FADE_OUT", "FADE2_IN", "FADE2_OUT", "FLASH_TO", "FLASH_FROM", "SELECT_MAP",
                        "SELECT_ENTITIES", "SELECT_LIVES", "SELECT_OBJECTS", "SKY_CUTAWAY", "SKY_CAMERA_SET",
                        "SKY_CAMERA_MOVE", "SKY_CAMERA_MOVE_X", "CAMERA_INIT_PAN", "CAMERA_END_PAN", "CAMERA_SHAKE",
                        "SKY_BUBBLES", "NEXT_DUNGEON", "SKY_SHOW_MAP", "RENAME_ALLY", "CLEAR_HERO_NAME", "SKY_CUTAWAY"):
                out["screen/camera/scene"].append(f"{op} {' '.join(a)}")
    return out


def compare(hand, made) -> dict:
    """{category: (in the hand-made group, in the translation, matched)}: multiset matches."""
    from collections import Counter
    fa, fb = features(hand), features(made)
    res = {}
    for c in CATEGORIES:
        ca, cb = Counter(fa[c]), Counter(fb[c])
        res[c] = (sum(ca.values()), sum(cb.values()), sum((ca & cb).values()))
    import difflib
    res["text order"] = difflib.SequenceMatcher(None, fa["text"], fb["text"], autojunk=False).ratio()
    res["_missing"] = {c: sorted((Counter(fa[c]) - Counter(fb[c])).elements()) for c in CATEGORIES}
    res["_extra"] = {c: sorted((Counter(fb[c]) - Counter(fa[c])).elements()) for c in CATEGORIES}
    return res


def compare_report(name, res, detail=False) -> str:
    out = [f"{name}:"]
    tot = [0, 0]
    for c in CATEGORIES:
        a, b, m = res[c]
        tot[0] += a
        tot[1] += m
        out.append(f"  {c:20} hand {a:4}  translated {b:4}  same {m:4}" + (f"  ({100 * m // a}%)" if a else ""))
    out.append(f"  {'all':20} hand {tot[0]:4}  same {tot[1]:4}  ({100 * tot[1] // max(1, tot[0])}%);"
               f" text in the same order: {res['text order']:.0%}")
    if detail:
        for c in CATEGORIES:
            if res["_missing"][c] or res["_extra"][c]:
                out.append(f"  [{c}] only hand-made: {res['_missing'][c][:12]}")
                out.append(f"  [{c}] only translated: {res['_extra'][c][:12]}")
    return "\n".join(out)


# ---------------------------------------------------------------- command line

# Chapter 2's scripts (documentation/Features/SkyChapter2.md), one scene file a map
CHAPTER2 = {
    "G01P01B": ["m02a0101", "m02a0105", "m02d0112"],
    "V02P03A": ["m02a0104"],
    "G01P02A": ["m02a0106"],
    "G01P03A": ["m02a0108", "m02a0302", "m02a0501", "m02a1001"],
    "G01P04A": ["m02a0109", "m02a0202", "m02a0301", "c00a0101", "c00a0501"],
    "G01P04C": ["m02a0602"],
    "G01P05A": ["m02a0110"],
    "G01P05C": ["m02a0603"],
    "G01P06B": ["c00a0601"],
    "G01P07A": ["m02a0111", "m02a0201", "c00a0201"],
    "G01P07C": ["m02a0113", "m02a0601", "m02a1003", "c00a0301"],
    "D02P11A": ["m02a0401", "m02a0701"],
    "D02P31A": ["m02a0801", "m02a0901"],
}

# Chapter 2 in play order (SkyChapter2.md, What plays): one group each on chapter 2's
# station gs180 (group 0 is its free roam on B2F, which no EoS acting script is).
# Not here: m02d0112 (the sentry's re-check when coming back from town) and m02a0901
# ("It's impossible to go any farther", at the bluff's end after the story): neither
# is on the story's path in the demo.
CHAPTER2_STATION = [
    ("G01P01B", "m02a0101"), ("V02P03A", "m02a0104"), ("G01P01B", "m02a0105"), ("G01P02A", "m02a0106"),
    ("G01P03A", "m02a0108"), ("G01P04A", "m02a0109"), ("G01P05A", "m02a0110"), ("G01P07A", "m02a0111"),
    ("G01P07C", "m02a0113"), ("G01P07A", "m02a0201"), ("G01P04A", "m02a0202"),
    ("G01P04A", "m02a0301"), ("G01P03A", "m02a0302"), ("D02P11A", "m02a0401"),
    ("D02P31A", "m02a0801"), ("G01P03A", "m02a1001"), ("G01P04A", "c00a0501"), ("G01P06B", "c00a0601"),
    ("G01P07C", "m02a1003"),
    ("G01P03A", "m02a0501"), ("G01P07C", "m02a0601"), ("G01P04C", "m02a0602"), ("G01P05C", "m02a0603"),
    ("G01P07C", "c00a0301"), ("G01P07A", "c00a0201"), ("G01P04A", "c00a0101"), ("D02P11A", "m02a0701"),
]


def chapter2_station(rom, out: Path) -> int:
    """All of chapter 2 as one draft of gs180's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter2-station needs the EoS ROM")
    sf = SceneFile("D02P01", rom, prefix="s_gs180_", debug_file="src/data/ground/sky/ground_data_d02p01_station.h",
                   first_group=1)
    load_items(rom, sf)
    for level, name in CHAPTER2_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"))
    out.write_text(sf.text(["Explorers of Sky chapter 2 on its station gs180 (SkyChapter2.md), in play order.",
                            "Draft: translated by tools/event_editor/eos_import.py --chapter2-station; group 0",
                            "(free roam) is hand-made. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 3 in play order (SkyChapter3.md, "What plays"): (level, script, EoS sector), one
# group each on chapter 3's station gs181 from CHAPTER3_FIRST_GROUP (the groups before it are
# its free roam, made by hand). EoS's coroutines run some scripts with a sector
# (supervision_ExecuteActingSub's third argument), which picks a `switch (sector())` case.
# Not here: m03a1101 ("It's impossible to go any farther", a later visit to the peak) and
# m03d0813 (after m03a0801's `hold`: never reached).
CHAPTER3_FIRST_GROUP = 20
CHAPTER3_STATION = [
    # the morning after chapter 2: the card (EVENT_DIVIDE at (4, 0): EVENT_HA_KI), the address
    ("G01P07A", "c00a0201", 0), ("G01P04A", "c00a0101", 2),
    # EVENT_M03_01B
    ("G01P04A", "m03a0101", 0), ("G01P03A", "m03a0102", 0), ("G01P04A", "m03a0105", 0),
    ("G01P01A", "m03a0106", 0), ("P01P01A", "m00p1101", 0), ("T01P01A", "m03a0107", 0),
    ("T01P02A", "m03a0108", 0), ("T01P01A", "m03a0109", 0),
    # EVENT_M03_02, EVENT_M03_03
    ("T01P01A", "m03a0201", 0),
    ("T01P02A", "m03a0301", 0), ("S04P01A", "c00a0701", 0), ("T01P02A", "m03d0313", 0),
    ("S04P01A", "c00a1701", 0), ("T01P02A", "m03d0314", 0),
    # EVENT_M03_04 (m03d0812 in sector 1)
    ("T01P01A", "m03a0401", 0), ("D03P41A", "m03d0812", 1), ("T01P01A", "m03a0403", 0),
    # EVENT_M03_05_06 (m03a0501, Bidoof at B1F asking, is G01P03A's free roam: made by hand)
    ("G01P03A", "m03a0502", 0), ("V03P03A", "m03a0505", 0),
    ("G01P03A", "m03a0506", 0), ("P01P01A", "m03a0511", 0), ("D03P11A", "m03a0601", 0),
    # EVENT_M03_08 and the re-fight
    ("D03P41A", "m03a0801", 0), ("D03P41A", "m03a0901", 0),
    # EVENT_M03_10_13 (c00a0501 / c00a0601: chapter 2's groups 17 and 18 on gs180)
    ("D03P41A", "m03a1001", 0), ("D03P11A", "m03a1002", 0), ("G01P03A", "m03a1201", 0),
    ("D03P41A", "m03d0812", 0), ("G01P03A", "m03a1203", 0),
    ("V03P05C", "m03a1301", 0), ("G01P07C", "m03a1302", 0), ("V03P05C", "m03a1303", 0),
    ("G01P07C", "m03a1304", 0), ("V03P06A", "m03a1305", 0), ("V03P07A", "m03a1306", 0),
    ("V03P08A", "m03a1307", 0), ("V03P09A", "m03a1308", 0), ("V03P05C", "m03a1309", 0),
    ("V03P11A", "m03a1310", 0), ("G01P07C", "m03a1311", 0), ("V03P11A", "m03a1312", 0),
    ("V03P06A", "m03a1313", 0), ("V03P12A", "m03a1314", 0),
    # EVENT_M03_07A / 07B: fainted on Mt. Bristle (c00a0201 again: the first group)
    ("G01P03A", "m03a0701", 0), ("G01P04A", "m03a0702", 0),
]


def chapter3_station(rom, out: Path) -> int:
    """All of chapter 3 as one draft of gs181's scene file (groups CHAPTER3_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter3-station needs the EoS ROM")
    sf = SceneFile("D02P02", rom, prefix="s_gs181_", debug_file="src/data/ground/sky/ground_data_d02p02_station.h",
                   first_group=CHAPTER3_FIRST_GROUP, chapter=3)
    load_items(rom, sf)
    for level, name, sector in CHAPTER3_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 3 on its station gs181 (SkyChapter3.md), in play order.",
                            f"Draft: translated by tools/event_editor/eos_import.py --chapter3-station; groups 0-"
                            f"{CHAPTER3_FIRST_GROUP - 1}",
                            "(free roam) are hand-made. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 4 in play order (SkyChapter4.md, "What plays"): (level, script, EoS sector), one
# group each on chapter 4's station gs182 from CHAPTER4_FIRST_GROUP (group 0 is a hub
# no map enters by: chapter 4's maps are only played by its scenes). Dinner, the good
# night and the free roam between the story's days are chapter 2's / 3's groups
# (gs180 17, 18, 24; gs181).
CHAPTER4_FIRST_GROUP = 1
CHAPTER4_STATION = [
    # the morning at (5, 0): the card (EVENT_DIVIDE: EVENT_HA_YU_KI after the third job), the address
    ("G01P07A", "c00a0201", 0), ("G01P04A", "c00a0101", 2),
    # EVENT_M04_01: Loudred, the sentry's flashback, the tunnel, the explanation, into the post
    ("G01P04A", "m04a0101", 0), ("G01P01B", "m02d0112", 0), ("G01P01B", "m04a0103", 0),
    ("G01P04A", "m04a0104", 0), ("V04P01A", "m04a0105", 0), ("G01P04A", "m04a0106", 0),
    # EVENT_M04_02_03: after the mini-game (QUIZ01), the results; no dinner when it failed
    ("G01P04A", "m04a0201", 0), ("G01P06B", "m04a0301", 0), ("G01P07C", "m04a0302", 0),
    # HA_MIHARIBAN (Loudred's sentry duty from (5, 5)): the results
    ("G01P04A", "c00a1701", 0),
    # EVENT_HA_CHO with $SCENARIO_MAIN_BIT_FLAG[10]: Chatot's assignment for the day, after the
    # morning address on the mornings of the days of jobs (from chapter 3's end, (4, 7) / (5, 5)+)
    ("G01P04A", "c00a1501", 0),
]


def chapter4_station(rom, out: Path) -> int:
    """All of chapter 4 as one draft of gs182's scene file (groups CHAPTER4_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter4-station needs the EoS ROM")
    sf = SceneFile("D03P01", rom, prefix="s_gs182_", debug_file="src/data/ground/sky/ground_data_d03p01_station.h",
                   first_group=CHAPTER4_FIRST_GROUP, chapter=4)
    load_items(rom, sf)
    for level, name, sector in CHAPTER4_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 4 on its station gs182 (SkyChapter4.md), in play order.",
                            "Draft: translated by tools/event_editor/eos_import.py --chapter4-station; group 0",
                            "is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 5 in play order (SkyChapter5.md, "What plays"): (level, script, EoS sector), one
# group each on chapter 5's station gs184 from CHAPTER5_FIRST_GROUP (group 0 is a hub no
# map enters by). The scream (c00a0701 / c00a1701) is chapter 3's (gs181 32 / 34), dinner
# chapter 2's (gs180 17 / 18).
CHAPTER5_FIRST_GROUP = 1
CHAPTER5_STATION = [
    # the morning at (6, 0): the card (EVENT_HA_KI after EVENT_HA_YU_KI)
    ("G01P07A", "c00a0201", 0),
    # EVENT_M05_01_02: leaving the crew room at (6, 0)
    ("G01P04A", "m05a0101", 0), ("V05P01A", "m05a0102", 0), ("V05P02A", "m05a0103", 0),
    ("G01P04A", "m05a0104", 0), ("S01P01A", "m05a0202", 0), ("G01P04A", "m05a0203", 0),
    # EVENT_M05_03: entering the dungeon at (6, 4)
    ("D04P11A", "m05a0301", 0), ("D04P11A", "m05d0314", 1), ("D04P12A", "m05a0302", 1),
    ("D04P11A", "m05a0303", 0), ("D04P12A", "m05a0304", 0),
    # EVENT_M05_04: fainted
    ("G01P07A", "m05a0401", 0),
    # EVENT_M05_05: entering again at (6, 5)
    ("D04P11A", "m05a0501", 0), ("D04P12A", "m05a0502", 0),
    # EVENT_M05_06_09: cleared
    ("D04P31A", "m05a0601", 0), ("D04P31A", "m05d0615", 0), ("D04P31A", "m05d0616", 0),
    ("V05P03A", "m05a0602", 0), ("P02P01A", "m05a0603", 0), ("S01P01A", "m05a0604", 0),
    ("P02P01A", "m05a0606", 0),
    ("G01P04A", "m05a0701", 0), ("D04P11A", "m05d0314", 0), ("D04P31A", "m05d0614", 0),
    ("S02P01A", "m05a0704", 0), ("G01P04A", "m05a0705", 0),
    ("G01P07C", "m05a0802", 0), ("D04P11A", "m05d0335", 0), ("G01P07C", "m05a0804", 0),
    ("T01P02A", "m03d0312", 0), ("G01P07C", "m05a0806", 0), ("T01P01A", "m03d0412", 0),
    ("G01P07C", "m05a0808", 0), ("D04P11A", "m05d0312", 0), ("D04P31A", "m05d0612", 0),
    ("G01P07C", "m05a0811", 0), ("G01P05C", "m05a0911", 0),
]


def chapter5_station(rom, out: Path) -> int:
    """All of chapter 5 as one draft of gs184's scene file (groups CHAPTER5_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter5-station needs the EoS ROM")
    sf = SceneFile("D04P01", rom, prefix="s_gs184_", debug_file="src/data/ground/sky/ground_data_d04p01_station.h",
                   first_group=CHAPTER5_FIRST_GROUP, chapter=5)
    load_items(rom, sf)
    for level, name, sector in CHAPTER5_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 5 on its station gs184 (SkyChapter5.md), in play order.",
                            "Draft: translated by tools/event_editor/eos_import.py --chapter5-station; group 0",
                            "is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 6 in play order (SkyChapter6.md, "What plays"): (level, script, EoS sector), one
# group each on chapter 6's station gs185 from CHAPTER6_FIRST_GROUP. The morning address
# (c00a0101, sector 2) is chapter 4's (gs182 2), sentry duty chapter 4's.
CHAPTER6_FIRST_GROUP = 1
CHAPTER6_STATION = [
    # the morning at (7, 0): the card
    ("G01P07A", "c00a0201", 0),
    # EVENT_M06_01: leaving the crew room at (7, 0)
    ("G01P04A", "m06a0101", 0),
    # EVENT_M06_02: up to B1F at (7, 1)
    ("G01P03A", "m06a0201", 0), ("D01P41A", "m01d0712", 0), ("G01P03A", "m06a0203", 0),
    # EVENT_M06_03: the next morning (after c00a0101)
    ("G01P04A", "m06a0301", 0),
    # EVENT_M06_04: the morning after (sentry duty)
    ("G01P04A", "m06a0401", 0), ("V04P01A", "m06a0402", 0), ("G01P04A", "m06a0403", 0),
    # EVENT_M06_05: Team Skull joins the guild
    ("G01P04A", "m06a0501", 0),
]


# Chapter 6b (EoS's M07 scripts: Apple Woods) in play order (SkyChapter6b.md, "What
# plays"): (level, script, EoS sector), one group each on chapter 6b's station gs186.
CHAPTER6B_FIRST_GROUP = 1
CHAPTER6B_STATION = [
    # EVENT_M07_01_02 at (8, 0): dinner with Team Skull, the night (good night: gs180),
    # Team Skull's plotting, the morning (c00a0201: gs181)
    ("G01P06B", "m07a0101", 0), ("G01P07A", "m07a0201", 0),
    # EVENT_M07_03 / EVENT_M07_14: the morning address of chapter 6b's days (c00a0801,
    # sector 2), Chatot's errand (m07a0301: (8, 1)), again after a faint (m07a1401)
    ("G01P04A", "c00a0801", 2), ("G01P04A", "m07a0301", 0), ("G01P04A", "m07a1401", 0),
    # EVENT_M07_04 / _06: into Apple Woods ((8, 2))
    ("D05P11A", "m07a0401", 0), ("D05P11A", "m07a0601", 0),
    # EVENT_M07_05: fainted; no dinner (c00a0901 sector 1)
    ("G01P03A", "m07a0501", 0), ("G01P06B", "c00a0901", 1),
    # EVENT_M07_07_12: the Perfect Apples ((8, 3)), back at the guild, the night
    ("D05P31A", "m07a0701", 0), ("G01P03A", "m07a0801", 0), ("G01P06B", "m07a0901", 0),
    ("G01P05C", "m07a1001", 0), ("G01P07A", "m07a1101", 0), ("G01P07C", "m07a1201", 0),
    # EVENT_M07_13: the next morning ((8, 4))
    ("G01P04A", "m07a1301", 0), ("G01P07A", "m07a1302", 0),
    # EoS EVENT_HA_YU_KI_DO from scenario 8: dinner with Team Skull (c00a0901 sector 0)
    ("G01P06B", "c00a0901", 0),
]


def chapter6b_station(rom, out: Path) -> int:
    """All of chapter 6b as one draft of gs186's scene file (groups CHAPTER6B_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter6b-station needs the EoS ROM")
    sf = SceneFile("D05P01", rom, prefix="s_gs186_", debug_file="src/data/ground/sky/ground_data_d05p01_station.h",
                   first_group=CHAPTER6B_FIRST_GROUP, chapter=7)
    load_items(rom, sf)
    for level, name, sector in CHAPTER6B_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 6b (EoS's M07 scripts) on its station gs186 (SkyChapter6b.md),",
                            "in play order. Draft: translated by tools/event_editor/eos_import.py --chapter6b-station;",
                            "group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 7 (EoS's M08: the expedition sets out) in play order (SkyChapter7.md).
CHAPTER7_FIRST_GROUP = 1
CHAPTER7_STATION = [
    # EVENT_M08_01_02 at (9, 0): dinner, the night, Grovyle and the second Time Gear
    ("G01P06B", "m08a0101", 0), ("G01P07C", "m08a0102", 0), ("V03P07A", "m08a0202", 0), ("V03P12A", "m08a0203", 0),
    # EVENT_M08_03: the members announced ((9, 1)); EVENT_M08_04: Chatot, "ready?"
    ("G01P04A", "m08a0301", 0), ("G01P04A", "m08a0401", 0),
    # EVENT_M08_05_06: the departure, the world map, the save; Craggy Coast (the card), the way in
    ("G01P04A", "m08a0501", 0), ("S01P01A", "m08a0502", 0), ("G01P04A", "m08a0503", 0),
    ("D06P11A", "m08a0601", 0), ("S01P01A", "m08a0602", 0), ("D06P11A", "m08a0603", 0),
    # EVENT_M08_07 / _08 / _09: Side Path the first time, a faint, the way in again
    ("D06P11A", "m08a0701", 0), ("D06P11A", "m08a0801", 0), ("D06P11A", "m08a0901", 0),
    # EVENT_M08_10 / _11 / _12 / _13: Mt. Horn's way in, Rock Path the first time, a faint, again
    ("D07P11A", "m08a1001", 0), ("S01P01A", "m08a1002", 0), ("D07P11A", "m08a1003", 0),
    ("D07P11A", "m08a1101", 0), ("D07P11A", "m08b1201", 0), ("D07P11A", "m08b1301", 0),
]


# Chapter 8 (EoS's M09: the base camp, Foggy Forest, Groudon's heart) in play order (SkyChapter8.md).
CHAPTER8_FIRST_GROUP = 1
CHAPTER8_STATION = [
    # EVENT_M09_01 at (10, 0): the card, the base camp ((10, 1))
    ("D08P11A", "m09a0101", 0),
    # EVENT_M09_02 / _05: the way on (Foggy Forest or Forest Path); EVENT_M09_03 / _04: Forest
    # Path cleared the first time, a faint
    ("D08P11A", "m09a0201", 0), ("D08P11A", "m09a0501", 0), ("D08P11A", "m09a0301", 0), ("D08P11A", "m09a0401", 0),
    # EVENT_M09_06_07: Foggy Forest cleared: where are we, the dizzy spells (between c00a0701
    # and c00a1701, gs181's), the base camp's visit, Groudon, Fogbound Lake; after the save
    ("P03P01A", "m09a0601", 0), ("P03P01A", "m09d0612", 0), ("P03P01A", "m09d0613", 0),
    ("P03P01A", "m09d0614", 0), ("P03P01A", "m09d0615", 0), ("D08P11A", "m09d0212", 0),
    ("P03P01A", "m09a0605", 0), ("P03P02A", "m09a0606", 0), ("V09P04A", "m09a0608", 0),
    ("P03P02A", "m09a0701", 0),
]


def chapter8_station(rom, out: Path) -> int:
    """All of chapter 8 as one draft of gs188's scene file (groups CHAPTER8_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter8-station needs the EoS ROM")
    sf = SceneFile("D06P01", rom, prefix="s_gs188_", debug_file="src/data/ground/sky/ground_data_d06p01_station.h",
                   first_group=CHAPTER8_FIRST_GROUP, chapter=9)
    load_items(rom, sf)
    for level, name, sector in CHAPTER8_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 8 (EoS's M09 scripts) on its station gs188 (SkyChapter8.md),",
                            "in play order. Draft: translated by tools/event_editor/eos_import.py --chapter8-station;",
                            "group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 9 (EoS's M10: Steam Cave, Groudon, Fogbound Lake) in play order (SkyChapter9.md).
CHAPTER9_FIRST_GROUP = 1
CHAPTER9_STATION = [
    # EVENT_M10_01 at (11, 0): the card, Steam Cave's way in ((11, 1))
    ("D09P11A", "m10a0101", 0),
    # EVENT_M10_02 / _03: the way on ((11, 1): the rest of the guild, (11, 2)); EVENT_M10_04: a faint
    ("D09P11A", "m10a0201", 0), ("P03P02A", "m10a0301", 0), ("D09P11A", "m10a0401", 0),
    # EVENT_M10_05: Steam Cave cleared ((11, 3)); EVENT_M10_06 / _07: the way on ((11, 4)); _08: a faint
    ("D10P21A", "m10a0501", 0), ("D10P21A", "m10a0601", 0), ("D10P21A", "m10a0701", 0), ("D10P21A", "m10a0801", 0),
    # EVENT_M10_09: Upper Steam Cave cleared: the peak, the guild at the lake, the base camp,
    # Groudon ((11, 5)); EVENT_M10_10: the peak again
    ("D10P41A", "m10a0901", 0), ("P03P02A", "m10a0902", 0), ("D10P41A", "m10a0903", 0),
    ("D09P11A", "m10a0904", 0), ("D10P41A", "m10a0905", 0), ("D10P41A", "m10a1001", 0),
    # EVENT_M10_11_12: Groudon beaten (the save), Fogbound Lake, Uxie, the Time Gear ((12, 0))
    ("D10P41A", "m10a1101", 0), ("P04P01C", "m10a1201", 0), ("V10P01C", "m10a1202", 0),
    ("P04P01C", "m10a1204", 0), ("V03P09A", "m10a1205", 0), ("P04P01C", "m10a1206", 0),
    ("V10P01C", "m10a1207", 0), ("P04P01C", "m10a1208", 0), ("V10P03C", "m10a1209", 0),
    ("P04P01C", "m10a1210", 0), ("V10P03C", "m10a1211", 0), ("V03P09A", "m10a1212", 0),
    ("P04P01C", "m10a1213", 0),
    # a flashback EoS plays in its chapter 20 (the debug menu's Scenes)
    ("D10P41A", "m10d0952", 0),
]


def chapter9_station(rom, out: Path) -> int:
    """All of chapter 9 as one draft of gs189's scene file (groups CHAPTER9_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter9-station needs the EoS ROM")
    sf = SceneFile("D06P02", rom, prefix="s_gs189_", debug_file="src/data/ground/sky/ground_data_d06p02_station.h",
                   first_group=CHAPTER9_FIRST_GROUP, chapter=10)
    load_items(rom, sf)
    for level, name, sector in CHAPTER9_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 9 (EoS's M10 scripts) on its station gs189 (SkyChapter9.md),",
                            "in play order. Draft: translated by tools/event_editor/eos_import.py --chapter9-station;",
                            "group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 10 (EoS's M11: Dusknoir comes to Treasure Town) in play order (SkyChapter10.md).
# The morning address (c00a0101), dinner (c00a0501, c00a0601) and the morning
# (c00a0201) are chapter 3's / 2's scenes (gs181, gs180).
CHAPTER10_FIRST_GROUP = 1
CHAPTER10_STATION = [
    # EVENT_M11_01 at (12, 0): the card; EVENT_M11_02: the address's news ((12, 1))
    ("G01P07A", "m11a0101", 0), ("G01P04A", "m11a0201", 0),
    # EVENT_M11_03 (the day's end at (12, 1)): the night ((12, 2)), the gate at night
    ("G01P07C", "m11a0301", 0), ("G01P01C", "m11a0303", 0),
    # EVENT_M11_04: the address ((12, 3)); EVENT_M11_05: Dusknoir in Treasure Town ((12, 4))
    ("G01P04A", "m11a0401", 0), ("T01P02A", "m11a0501", 0), ("G01P04A", "m11a0502", 0),
    # EVENT_M11_06_07 (the day's end at (12, 4)): dinner with Dusknoir, the night, the dream ((13, 0))
    ("G01P06B", "m11a0601", 0), ("G01P07C", "m11a0702", 0), ("V03P09A", "m11a0703", 0),
    ("G01P07C", "m11a0704", 0), ("D10P41A", "m11a0705", 0), ("P04P01C", "m11a0706", 0),
    ("V03P12A", "m11a0707", 0),
    # a flashback EoS plays in a later chapter (the debug menu's Scenes)
    ("T01P02A", "m11d0512", 0),
]


def chapter10_station(rom, out: Path) -> int:
    """All of chapter 10 as one draft of gs190's scene file (groups CHAPTER10_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter10-station needs the EoS ROM")
    sf = SceneFile("D06P03", rom, prefix="s_gs190_", debug_file="src/data/ground/sky/ground_data_d06p03_station.h",
                   first_group=CHAPTER10_FIRST_GROUP, chapter=11)
    load_items(rom, sf)
    for level, name, sector in CHAPTER10_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 10 (EoS's M11 scripts) on its station gs190 (SkyChapter10.md),",
                            "in play order. Draft: translated by tools/event_editor/eos_import.py --chapter10-station;",
                            "group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 10b (EoS's M12: Amp Plains, Manectric, the beach) in play order (SkyChapter10b.md).
CHAPTER10B_FIRST_GROUP = 1
CHAPTER10B_STATION = [
    # EVENT_M12_01: the address ((13, 1)), the gate
    ("G01P04A", "m12a0101", 0), ("G01P01A", "m12a0102", 0),
    # EVENT_M12_02: Amp Plains' way in ((13, 2)); EVENT_M12_03A / _03B: a faint, the next address
    ("D11P11A", "m12a0201", 0), ("G01P03A", "m12a0301", 0), ("G01P04A", "m12a0302", 0),
    # EVENT_M12_04: the way in again; EVENT_M12_05 / _06: the rest stop's way on ((13, 3)); _07: a faint
    ("D11P11A", "m12a0401", 0), ("D12P21A", "m12a0501", 0), ("D12P21A", "m12a0601", 0),
    ("T01P02A", "m12a0601", 0), ("D12P21A", "m12a0701", 0),
    # EVENT_M12_08 / _09: Manectric ((13, 4)); EVENT_M12_10_12: beaten (the save), town, the beach ((14, 0))
    ("D12P41A", "m12a0801", 0), ("D12P41A", "m12a0901", 0), ("D12P41A", "m12a1001", 0),
    ("T01P02A", "m12a1101", 0), ("D01P11A", "m12a1201", 0),
    # flashbacks EoS plays in later chapters (the debug menu's Scenes)
    ("T01P02A", "m12d1112", 0), ("D01P11A", "m12d1212", 0), ("D01P11A", "m12d1214", 0),
    ("D01P11A", "m12d1215", 0),
]


def chapter10b_station(rom, out: Path) -> int:
    """All of chapter 10b as one draft of gs191's scene file (groups CHAPTER10B_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter10b-station needs the EoS ROM")
    sf = SceneFile("D07P01", rom, prefix="s_gs191_", debug_file="src/data/ground/sky/ground_data_d07p01_station.h",
                   first_group=CHAPTER10B_FIRST_GROUP, chapter=12)
    load_items(rom, sf)
    for level, name, sector in CHAPTER10B_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 10b (EoS's M12 scripts) on its station gs191 (SkyChapter10b.md),",
                            "in play order. Draft: translated by tools/event_editor/eos_import.py --chapter10b-station;",
                            "group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 11 (EoS's M13: Amp Plains, Manectric, the beach) in play order (SkyChapter11.md).
CHAPTER11_FIRST_GROUP = 1
CHAPTER11_STATION = [
    # EVENT_M13_01: the card, the news ((14, 1)), Treasure Town; EVENT_M13_02: the crossroads at (14, 1)
    ("G01P03A", "m13a0101", 0), ("T01P01A", "m13a0104", 0), ("P01P01A", "m13a0201", 0),
    # EVENT_M13_03 (the gate at (14, 1)): the plan ((14, 2)), Chatot's map, the teams
    ("G01P03A", "m13a0301", 0), ("S01P01A", "m13a0302", 0), ("G01P03A", "m13a0303", 0),
    # EVENT_M13_04: Northern Desert's way in ((14, 4)); _05A / _05B: a faint, the next address; _06: again
    ("D13P11A", "m13a0401", 0), ("G01P03A", "m13a0501", 0), ("G01P04A", "m13a0502", 0),
    ("D13P11A", "m13a0601", 0),
    # EVENT_M13_07: the desert's end ((14, 5)), the report; EVENT_M13_09: the plan, the vision ((14, 6))
    ("D14P11A", "m13a0701", 0), ("G01P03A", "m13a0801", 0), ("G01P04A", "m13a0901", 0),
    ("D14P11A", "m13d0712", 0), ("G01P04A", "m13a0903", 0),
    # its M14 part. EVENT_M14_01 (the crossroads at (14, 6)): Quicksand Cave's way
    # ((15, 1); m05d0334 is chapter 5's), into Quicksand Cave; _02A / _02B: a faint, the next
    # address; _03: again
    ("D14P11A", "m14a0101", 0), ("D04P11A", "m05d0334", 0), ("D14P11A", "m14a0112", 0), ("D14P12A", "m14a0103", 0),
    ("G01P03A", "m14a0201", 0), ("G01P04A", "m14a0202", 0), ("D14P11A", "m14a0301", 0),
    # EVENT_M14_04 (a faint further on) / _05: the rest stop, its way on ((15, 2)) into Quicksand Pit;
    # _06 / _07: Mesprit ((15, 3)), into the depths
    ("D15P21A", "m14a0401", 0), ("D15P21A", "m14a0501", 0), ("D15P41A", "m14a0601", 0),
    ("D15P41A", "m14a0701", 0),
    # EVENT_M14_08_09, up to its save (chapter 11's end; m14a0901 shows chapter 12's card)
    ("D15P41A", "m14a0801", 0), ("V14P03A", "m14a0802", 0), ("V14P04A", "m14a0803", 0),
    ("D15P41A", "m14a0804", 0),
    # a flashback EoS plays later (the debug menu's Scenes)
    ("D14P11A", "m14d0122", 0),
]


CHAPTER12_FIRST_GROUP = 1
CHAPTER12_STATION = [
    # EVENT_M14_08_09 after its save (chapter 12's card in m14a0901; c00a0701 / c00a1701 are
    # gs181's): the vision of Crystal Lake (m15b0904's sector 1), the plan, Mesprit's
    # flashback (m14d0812), the teams ((15, 4))
    ("G01P04A", "m14a0901", 0), ("D17P34A", "m15b0904", 1), ("G01P04A", "m14a0903", 0),
    ("D15P41A", "m14d0812", 0), ("G01P04A", "m14a0905", 0),
    # EVENT_M15_01 (the crossroads at (15, 4)): Crystal Cave's way ((16, 1)); _02: a faint;
    # _03: again
    ("D16P11A", "m15a0101", 0), ("G01P03A", "m15a0201", 0), ("D16P11A", "m15a0301", 0),
    # EVENT_M15_04 (Crystal Cave cleared): the crystals ((16, 2)), the rune stone's flashback
    # (m09d0652: gs188's), m14d0122 (gs192's), the vision (c00a0701 / c00a1701: gs181's)
    ("D16P31A", "m15a0401", 0), ("D16P31A", "m15a0403", 0),
    ("D16P31A", "m15a0405", 0), ("D16P31A", "m15d0452", 0), ("D16P31A", "m15d0453", 0),
    # EVENT_M15_05 (the partner's hint); _06 (the crystals right): the way on, into Crystal Crossing
    ("D16P31A", "m15a0501", 0), ("D16P31A", "m15a0601", 0), ("V15P01A", "m15a0602", 0),
    ("D17P11A", "m15b0603", 0),
    # EVENT_M15_07: a faint in Crystal Crossing; _08: the crossroads at (16, 2)
    ("G01P03A", "m15b0701", 0), ("D17P11A", "m15b0801", 0),
    # EVENT_M15_09 (Crystal Crossing cleared): to Crystal Lake, Azelf, into it
    ("D17P31A", "m15b0901", 0), ("V15P02A", "m15b0902", 0), ("D17P32A", "m15b0903", 0),
    ("D17P34A", "m15b0904", 0), ("D17P32A", "m15b0905", 0), ("D17P34A", "m15b0906", 0),
    ("D17P33A", "m15b0907", 0), ("V15P03A", "m15b0908", 0), ("D17P45A", "m15b0909", 0),
    # EVENT_M15_10_12: Grovyle (m15b1001, its save: chapter 12's end), the guild ((17, 0))
    ("D17P45A", "m15b1001", 0), ("G01P07A", "m15b1101", 0), ("G01P04A", "m15b1201", 0),
]


CHAPTER13_FIRST_GROUP = 1
CHAPTER13_STATION = [
    # EVENT_M16_01: the card (m16a0101), the town's news, the guild's meeting ((17, 1))
    ("P01P01A", "m16a0101", 0), ("T01P01A", "m16a0102", 0), ("V17P03A", "m16a0103", 0),
    ("T01P01A", "m16a0104", 0), ("G01P04A", "m16a0105", 0),
    # EVENT_M16_02: Crystal Cave chosen at the crossroads
    ("D16P11A", "m16a0201", 0),
    # EVENT_M16_03 (that night, (17, 2)), _04 (the morning, (17, 3)), _05 (the night, (17, 4))
    ("G01P07C", "m16a0302", 0), ("G01P04A", "m16a0401", 0), ("G01P07C", "m16a0502", 0),
    # EVENT_M16_06_07: the capture ((18, 0): chapter 14 next)
    ("G01P04A", "m16a0601", 0), ("T01P01A", "m16a0701", 0), ("V16P02A", "m16a0702", 0),
]


def chapter13_station(rom, out: Path) -> int:
    """All of chapter 13 as one draft of gs195's scene file (groups CHAPTER13_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter13-station needs the EoS ROM")
    sf = SceneFile("D09P01", rom, prefix="s_gs195_", debug_file="src/data/ground/sky/ground_data_d09p01_station.h",
                   first_group=CHAPTER13_FIRST_GROUP, chapter=15)
    load_items(rom, sf)
    for level, name, sector in CHAPTER13_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 13 (EoS's M16 scripts) on its station gs195",
                            "(SkyChapter13.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter13-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


CHAPTER14_FIRST_GROUP = 1
CHAPTER14_STATION = [
    # EVENT_M17_01: the card ((18, 1)), the paralyzed future, Dusknoir's report, the jail
    ("V17P03A", "m17a0101", 0), ("V17P02A", "m17a0102", 0), ("P05P01A", "m17a0103", 0), ("P05P02A", "m17a0104", 0),
    # EVENT_M17_02 (the jail's doors touched): (18, 2)
    ("P05P02A", "m17a0201", 0),
    # EVENT_M17_03_05: the Sableye, the stockade with Grovyle, the way out
    ("P05P02A", "m17a0301", 0), ("P05P03A", "m17a0302", 0), ("P05P04A", "m17a0401", 0), ("V17P03A", "m17a0402", 0),
    ("P05P04A", "m17a0403", 0), ("D18P11A", "m17a0501", 0), ("T01P01A", "m16d0122", 0),
    ("D18P11A", "m17a0504", 0),
    # EVENT_M17_06: into Chasm Cave; EVENT_M17_07: after fainting in it
    ("D18P11A", "m17a0601", 0), ("D18P11A", "m17a0701", 0),
]


def chapter14_station(rom, out: Path) -> int:
    """All of chapter 14 as one draft of its station's scene file (groups CHAPTER14_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter14-station needs the EoS ROM")
    sf = SceneFile("D09P02", rom, prefix="s_gs196_", debug_file="src/data/ground/sky/ground_data_d09p02_station.h",
                   first_group=CHAPTER14_FIRST_GROUP, chapter=16)
    load_items(rom, sf)
    for level, name, sector in CHAPTER14_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 14 (EoS's M17 scripts) on its station gs196",
                            "(SkyChapter14.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter14-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Chapter 14's second half (EoS's m17a0701 is on gs196 with its first): the M18 scripts
# from the way up to Dark Hill to the Sealed Ruin's pit (m18b1401 is chapter 15's card)
CHAPTER14B_STATION = [
    # EVENT_M18_01: Chasm Cave behind them, the way up to Dark Hill ((19, 1)); _02: its way on; _03: a faint
    ("D19P11A", "m18a0101", 0), ("D19P11A", "m18a0201", 0), ("D19P11A", "m18a0301", 0),
    # EVENT_M18_04_05 ((19, 2)): the captives, the Sealed Ruin's way in; _06, _07
    ("P06P01A", "m18a0401", 0), ("D20P11A", "m18b0501", 0), ("D20P11A", "m18b0601", 0), ("D20P11A", "m18b0701", 0),
    # EVENT_M18_08 / _09: the hall, Spiritomb's ruin ((19, 3)); _10: a faint
    ("D21P21A", "m18b0801", 0), ("D21P21A", "m18b0901", 0), ("D21P41A", "m18b0902", 0), ("D21P21A", "m18b1002", 0),
    # EVENT_M18_11 / _12: Spiritomb ((19, 4)); _13_14: after it
    ("D21P41A", "m18b1101", 0), ("D21P41A", "m18b1201", 0), ("D21P41A", "m18b1301", 0),
]


def chapter14b_station(rom, out: Path) -> int:
    """Chapter 14's M18 scenes as one draft of gs198's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter14b-station needs the EoS ROM")
    sf = SceneFile("D10P01", rom, prefix="s_gs198_", debug_file="src/data/ground/sky/ground_data_d10p01_station.h",
                   first_group=CHAPTER14_FIRST_GROUP, chapter=16)
    load_items(rom, sf)
    for level, name, sector in CHAPTER14B_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 14, second half (EoS's M18 scripts) on its station gs198",
                            "(SkyChapter14.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter14b-station; group 0 is a placeholder."]))


CHAPTER15_FIRST_GROUP = 1
# m19b1001 and m19b1007 show Primal Dialga on the top screen between two parts on the bottom one: those
# pictures are groups of their own, on the GBA's one screen (chapter15_station)
CHAPTER15_STATION = [
    ("P07P01A", "m18b1401", 0),
    ("V17P03A", "m19a0101", 0), ("P05P01A", "m19a0102", 0),
    ("D22P11A", "m19a0201", 0), ("D22P11A", "m19a0301", 0), ("D22P11A", "m19a0401", 0),
    ("D22P11A", "m19a0403", 0), ("D22P11A", "m19a0501", 0),
    ("P08P01A", "m19a0601", 0),
    ("D23P11A", "m19b0701", 0), ("D23P11A", "m19b0801", 0), ("D23P11A", "m19b0901", 0),
    ("P09P01A", "m19b1001", 0), ("P09P01A", "m19b1007", 0), ("V19P06A", "m19b1008", 0),
    ("P09P01A", "m19b1009", 0), ("V16P02A", "m19b1014", 0),
]
CH15_PICTURES = "    back2_SetMode(4);\n"      # the top screen's pictures start here
CH15_AFTER_PICTURES = "    camera_SetEffect(2, 1, 1.0);\n"     # m19b1001 is back on the bottom screen


def ch15_one_screen(body):
    """The top screen's calls as the main one's (its sprite and window layers' effects dropped)."""
    body = re.sub(r"    back2_Set(?:Mode|Effect)\([^\n]*\n", "", body)
    body = re.sub(r"\b(back|camera|screen)2_", r"\1_", body)
    # Dialga comes back closer for its blast: a second copy of it (layer 4), at its mark
    again = body.rfind("    supervision_Acting(3);")
    if again != body.find("    supervision_Acting(3);"):
        tail = body[again:].replace("supervision_Acting(3)", "supervision_Acting(4)", 1)
        tail = tail.replace("OBJECT_V19P02A1_265", "OBJECT_V19P02A1_266")
        tail = re.sub(r"    (?:SetOutputAttribute|SetPositionMark|WaitExecuteObject)[<(][^\n]*\n", "", tail, count=3)
        body = body[:again] + tail
    return body


def ch15_split(text, ssa):
    """(text, ssa) of a scene's parts: the bottom screen's, the pictures', the bottom screen's again (m19b1001)."""
    a = text.index(CH15_PICTURES)
    b = text.index(CH15_AFTER_PICTURES, a) if CH15_AFTER_PICTURES in text[a:] else None
    first = text[:a] + "    end;\n}\n"
    pics = text[a:b].split("    screen_FadeOutAll(1, 15);")[0]
    pics = "def 0 {\n" + ch15_one_screen(pics) + "    end;\n}\n"
    layers = copy.deepcopy(ssa["layers"])
    for i, layer in enumerate(layers):
        layer["actors"], layer["performers"] = [], []
        if i < 2:
            layer["objects"] = []
    if "OBJECT_V19P02A1_266" in pics:
        d = copy.deepcopy(layers[3]["objects"][0])
        d.update(name="V19P02A1_266", x=16, xo=0, y=14, yo=2)
        layers.append({"actors": [], "objects": [d], "performers": []})
    parts = [(first, ssa), (pics, {**ssa, "layers": layers})]
    if b is not None:
        head = ("def 0 {\n    back_SetGround(LEVEL_P09P01A);\n    supervision_Acting(0);\n"
                "    camera_SetMyself<performer 0>();\n    SetAnimation<object OBJECT_P09P01A1_141>(1);\n")
        parts.append((head + text[b:], ssa))
    return parts


def ch15_carry_on(ssa, tr):
    """`ssa` with every actor where the part `tr` left it, all in layer 0 (the camera's performer too)."""
    ssa = copy.deepcopy(ssa)
    names = {v: k for k, v in DIRS.items()}
    ends = {e.eos: e for e in tr.ents if not e.is_object}
    actors = [d for layer in ssa["layers"] for d in layer["actors"]]
    for d in actors:
        e = ends[d["name"]]
        for px, k, half in ((e.px, "x", "xo"), (e.py, "y", "yo")):
            px += 4 if d[half] else 0      # (the walks leave the first half tile out)
            d[k], d[half] = px // 8, 2 if px % 8 >= 4 else 0
        d["dir"] = names[e.facing]
    for layer in ssa["layers"]:
        layer["actors"] = []
    ssa["layers"][0]["actors"] = actors
    for d in ssa["layers"][0]["performers"]:
        if d["type"] == 0:
            d.update(x=37, xo=2, y=52, yo=0)       # m19b1001's last mark (m6)
    del ssa["layers"][3:]
    return ssa


CHAPTER16_FIRST_GROUP = 1
# EVENT_M20_01_04, _05, _06, _07_09 in play order
CHAPTER16_STATION = [
    ("D01P11A", "m20a0101", 0),
    ("V21P01A", "m20a0201", 0), ("H01P99A", "m20a0202", 0), ("H02P99A", "m20a0203", 0), ("H02P99C", "m20a0205", 0),
    ("D19P11A", "m18d0112", 0), ("H02P99C", "m20a0207", 0), ("H02P99C", "m20a0301", 0), ("H01P99D", "m20a0302", 0),
    ("P09P01A", "m19d1072", 0), ("H01P99E", "m20a0305", 0), ("D04P11A", "m05d0332", 0), ("H01P99E", "m20a0307", 0),
    ("D10P41A", "m10d0952", 0), ("H01P99E", "m20a0309", 0), ("H02P99A", "m20a0310", 0), ("S01P01A", "m20a0311", 0),
    ("H02P99A", "m20a0312", 0), ("D24P11A", "m20a0401", 0), ("D24P11A", "m20a0501", 0), ("D24P11A", "m20a0601", 0),
    ("D24P31A", "m20a0701", 0), ("V05P01A", "m20a0702", 0), ("V05P02A", "m20a0703", 0), ("D24P31A", "m20a0704", 0),
    ("T01P01A", "m16d0712", 0), ("D24P31A", "m20a0706", 0), ("V03P06A", "m20a0707", 0), ("H02P99A", "m20a0801", 0),
    ("D01P11A", "m20a0901", 0),
]


def chapter16_station(rom, out: Path) -> int:
    """All of chapter 16 as one draft of gs199's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter16-station needs the EoS ROM")
    sf = SceneFile("D10P02", rom, prefix="s_gs199_", debug_file="src/data/ground/sky/ground_data_d10p02_station.h",
                   first_group=CHAPTER16_FIRST_GROUP, chapter=18)
    load_items(rom, sf)
    for level, name, sector in CHAPTER16_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky chapter 16 (EoS's M20 scripts) on its station gs199",
                            "(SkyChapter16.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter16-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


CHAPTER17_FIRST_GROUP = 1
CHAPTER17_STATION = [
    ("G01P01B", "m21a0101", 0), ("G01P04A", "m21a0201", 0), ("T01P01A", "m16d0714", 0), ("G01P04A", "m21a0203", 0),
    ("P02P01A", "m05a0606", 1), ("G01P04A", "m21a0205", 0), ("G01P07C", "m21a0302", 0), ("G01P04A", "m21a0410", 0),
    ("G01P04A", "m21a0520", 0), ("P02P01A", "m21a0601", 0), ("G01P04A", "m21a0701", 0), ("G01P07C", "m21a0802", 0),
]


def chapter17_station(rom, out: Path) -> int:
    """All of chapter 17 as one draft of gs200's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter17-station needs the EoS ROM")
    sf = SceneFile("D10P03", rom, prefix="s_gs200_", debug_file="src/data/ground/sky/ground_data_d10p03_station.h",
                   first_group=CHAPTER17_FIRST_GROUP, chapter=19)
    load_items(rom, sf)
    for level, name, sector in CHAPTER17_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky chapter 17 (EoS's M21 scripts) on its station gs200",
                            "(SkyChapter17.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter17-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


CHAPTER17B_FIRST_GROUP = 1
CHAPTER18_FIRST_GROUP = 1
CHAPTER17B_STATION = [
    ("G01P04A", "m22a0101", 0), ("G01P04A", "m22a0201", 0), ("D01P11B", "m01d0722", 0), ("D01P11B", "m01a0703", 0),
    ("G01P04A", "m22a0204", 0), ("P01P01A", "m22a0302", 0), ("P01P01A", "m22a0401", 0), ("T01P01A", "m22a0501", 0),
    ("H01P99A", "m22a0601", 0), ("H02P99A", "m22a0602", 0), ("H02P99A", "m22a0701", 0), ("P01P01A", "m22a0801", 0),
]


def chapter17b_station(rom, out: Path) -> int:
    """All of chapter 17 (second half) and 18's start as one draft of gs201's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter17b-station needs the EoS ROM")
    sf = SceneFile("D11P01", rom, prefix="s_gs201_", debug_file="src/data/ground/sky/ground_data_d11p01_station.h",
                   first_group=CHAPTER17B_FIRST_GROUP, chapter=20)
    load_items(rom, sf)
    for level, name, sector in CHAPTER17B_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky chapter 17 (second half) and 18's start (EoS's M22 scripts) on its station gs201",
                            "(SkyChapter17.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter17b-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


CHAPTER18_STATION = [
    ("D01P11B", "m22a0901", 0), ("D01P11B", "m01d0284", 0), ("D01P11B", "m22a0903", 0),
    ("G01P07C", "m22a1002", 0), ("V22P03A", "m22a1003", 0), ("P10P01A", "m22a1004", 0),
]


def chapter18_station(rom, out: Path) -> int:
    """All of chapter 17 (second half) and 18's start as one draft of gs202's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter18-station needs the EoS ROM")
    sf = SceneFile("D11P02", rom, prefix="s_gs202_", debug_file="src/data/ground/sky/ground_data_d11p02_station.h",
                   first_group=CHAPTER18_FIRST_GROUP, chapter=21)
    load_items(rom, sf)
    for level, name, sector in CHAPTER18_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky chapter 18, from the beach to the Hidden Land's shore (EoS's m22a0901-1004) on its station gs202",
                            "(SkyChapter18.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter18-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


CHAPTER18B_STATION = [
    ("G01P04A", "m23a0101", 0),
    ("D25P11A", "m23a0201", 0),
    ("D25P11A", "m23a0301", 0),
    ("D25P11A", "m23a0302", 0),
    ("D25P11A", "m23a0401", 0),
    ("D25P11A", "m23a0403", 0),
    ("D26P21A", "m23a0402", 0),
    ("D26P21A", "m23a0501", 0),
    ("D26P21A", "m23a0601", 0),
    ("D26P31A", "m23a0701", 0),
    ("D26P43A", "m23a0703", 0),
    ("V23P01A", "m23a0704", 0),
    ("D26P43A", "m23a0706", 0),
    ("D26P43A", "m23a0801", 0),
    ("D26P43A", "m23a0901", 0),
    ("P11P01A", "m23a1001", 0),
    ("V23P04A", "m23a1002", 0),
    ("P11P01A", "m23a1003", 0),
    ("V23P04A", "m23a1007", 0),
    ("P11P01A", "m23a1008", 0),
]


def chapter18b_station(rom, out: Path) -> int:
    """All of chapter 17 (second half) and 18's start as one draft of gs203's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter18b-station needs the EoS ROM")
    sf = SceneFile("D11P03", rom, prefix="s_gs203_", debug_file="src/data/ground/sky/ground_data_d11p03_station.h",
                   first_group=CHAPTER18_FIRST_GROUP, chapter=22)
    load_items(rom, sf)
    for level, name, sector in CHAPTER18B_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky chapter 18, the guild's Brine Cave expedition (EoS's M23 scripts) on its station gs203",
                            "(SkyChapter18.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter18b-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


CHAPTER19_STATION = [
    ("G01P01C", "m24a0102", 0), ("G01P04C", "m24a0103", 0), ("V23P01A", "m24a0104", 0),
    ("G01P04C", "m24a0105", 0), ("V24P01A", "m24a0106", 0), ("G01P04C", "m24a0107", 0),
    ("V24P01A", "m24a0108", 0), ("G01P04C", "m24a0109", 0), ("P10P01A", "m24a0110", 0),
    ("G01P04C", "m24a0111", 0),
    ("V24P09A", "m24a0201", 0), ("V24P02A", "m24a0202", 0), ("V24P04A", "m24a0204", 0),
    ("V24P03A", "m24a0205", 0), ("V24P05A", "m24a0206", 0), ("V24P06A", "m24a0207", 0),
    ("D27P11A", "m24a0301", 0),
    ("D27P11A", "m24a0401", 0), ("D27P11A", "m24a0501", 0),
    ("D28P21A", "m24a0601", 0), ("D28P21A", "m24a0701", 0),
    ("D28P31A", "m24a0801", 0), ("D28P32A", "m24a0802", 0), ("D28P33A", "m24a0803", 0),
    ("D28P44A", "m24a0804", 0),
    ("D28P21A", "m24a0901", 0), ("D28P44A", "m24a1001", 0),
    ("D27P11A", "m24a1201", 0), ("D01P11A", "m24p1101", 0),
]


def chapter19_station(rom, out: Path) -> int:
    """All of chapter 19 as one draft of gs204's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter19-station needs the EoS ROM")
    sf = SceneFile("D12P01", rom, prefix="s_gs204_", debug_file="src/data/ground/sky/ground_data_d12p01_station.h",
                   first_group=1, chapter=23)
    load_items(rom, sf)
    for level, name, sector in CHAPTER19_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky chapter 19 (EoS's M24 scripts) on its station gs204",
                            "(SkyChapter19.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter19-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


CHAPTER20_STATION = [
    ("D28P44A", "m25a0101", 0), ("D28P44A", "m25a0201", 0), ("P08P01A", "m19d0612", 0),
    ("D28P44A", "m25a0203", 0),
    ("D28P33A", "m25a0301", 0), ("D28P44A", "m25a0302", 0), ("D28P44A", "m25d0212", 0),
    ("D28P44A", "m25a0304", 0), ("D28P44A", "m25d0322", 0), ("D28P44A", "m25a0306", 0),
    ("D28P33A", "m25a0401", 0), ("P12P01A", "m25a0402", 0), ("P12P02A", "m25a0404", 0),
    ("P13P01A", "m25a0405", 0), ("D29P11A", "m25a0501", 0),
    ("D29P11A", "m25a0601", 0), ("D29P11A", "m25a0701", 0),
    ("D30P21A", "m25a0801", 0), ("D30P21A", "m25a0901", 0), ("D30P21A", "m25a1001", 0),
    ("D30P41A", "m25a1101", 0), ("D30P41A", "m25a1201", 0),
]


def chapter20_station(rom, out: Path) -> int:
    """All of chapter 20 as one draft of gs205's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter20-station needs the EoS ROM")
    sf = SceneFile("D12P02", rom, prefix="s_gs205_", debug_file="src/data/ground/sky/ground_data_d12p02_station.h",
                   first_group=1, chapter=24)
    load_items(rom, sf)
    for level, name, sector in CHAPTER20_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky chapter 20 (EoS's M25 scripts) on its station gs205",
                            "(SkyChapter20.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter20-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


CHAPTER21_STATION = [
    ("D30P41A", "m26a0101", 0), ("D30P33A", "m26a0102", 0), ("D30P34A", "m26a0103", 0),
    ("D30P32A", "m26a0201", 0), ("V26P09A", "m26a0301", 0), ("V26P10A", "m26a0302", 0),
    ("T01P01A", "m26a0304", 0), ("T01P02A", "m26a0305", 0), ("V26P02A", "m26a0306", 0),
    ("V26P03A", "m26a0307", 0), ("D30P32A", "m26a0308", 0),
    ("P13P01A", "m26a0401", 0), ("P13P01A", "m26a0501", 0), ("P12P02A", "m26a0502", 0),
    ("P12P01A", "m26a0503", 0), ("G01P01A", "m26a0505", 0), ("T01P01A", "m26a0506", 0),
    ("G01P01B", "m26a0601", 0), ("D01P11B", "m26a0602", 0), ("V01P04B", "m26a0603", 0),
    ("V01P05B", "m26a0604", 0), ("D01P11B", "m26a0605", 0), ("V26P05A", "m26a0606", 0),
    ("D01P11B", "m26a0607", 0), ("D01P11B", "m01d0282", 0), ("D01P11B", "m26a0609", 0),
    ("D01P11B", "m26a0610", 0), ("G01P03A", "m26a0611", 0), ("D04P11A", "m26a0612", 0),
    ("G01P07C", "m26a06c2", 0), ("D10P41A", "m10d0952", 1), ("V10P03C", "m26a0613", 0),
    ("P05P03A", "m26a06d3", 0), ("P06P01A", "m26a0614", 0), ("G01P05A", "m26a06e3", 0),
    ("D14P11A", "m26a06e4", 0), ("D17P11A", "m26a06e5", 0), ("P07P01A", "m26a06e6", 0),
    ("D28P44A", "m26a06e2", 0), ("D01P11B", "m26a0615", 0), ("V26P05A", "m26a0701", 0),
    ("V26P02A", "m26a0801", 0), ("V26P03A", "m26a0802", 0), ("D30P32A", "m26a0803", 0),
    ("V26P07A", "m26a0804", 0), ("D01P11B", "m26a0805", 0), ("V26P11A", "m26a0806", 0),
]


def chapter21_station(rom, out: Path) -> int:
    """All of chapter 21 as one draft of gs206's scene file (groups 1.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter21-station needs the EoS ROM")
    sf = SceneFile("D12P04", rom, prefix="s_gs206_", debug_file="src/data/ground/sky/ground_data_d12p04_station.h",
                   first_group=1, chapter=25)
    load_items(rom, sf)
    for level, name, sector in CHAPTER21_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky chapter 21 (EoS's M26 scripts) on its station gs206",
                            "(SkyChapter21.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter21-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


GRAD_STATION = [(lv, f"s01p{n}", 0) for n, lv in (
    ("0101", "G01P04A"), ("0201", "T01P01A"), ("0301", "D31P11A"), ("0401", "D31P11A"),
    ("0501", "D31P11A"), ("0601", "D31P31A"), ("0602", "D31P41A"), ("0603", "D31P31A"),
    ("0604", "D31P41A"), ("0701", "D31P11A"), ("0801", "D31P31A"), ("0802", "D31P41A"),
    ("0901", "D31P31A"), ("1001", "P14P01A"), ("1002", "P14P01A"), ("1003", "P14P01A"),
    ("1004", "G01P04A"), ("1005", "P14P01A"), ("1101", "G01P04A"), ("1102", "V21P01A"),
    ("1103", "H02P99A"), ("1201", "G01P04A"))]


def sky_peak_station(rom, out: Path) -> int:
    """Sky Peak's scripts (EoS S31) as a draft of gs208's scene file, in play order."""
    if rom is None:
        raise SystemExit("--sky-peak-station needs the EoS ROM")
    sf = SceneFile("D13P02", rom, prefix="s_gs208_", debug_file="src/data/ground/sky/ground_data_d13p02_station.h",
                   first_group=1, chapter=SKY_PEAK_CHAPTER)
    load_items(rom, sf)
    scripts = dict(rom.rom.filenames.subfolder("SCRIPT").folders)
    names = sorted((f[:-4], level) for level, folder in scripts.items() for f in folder.files
                   if re.fullmatch(r"s31a\d{4}\.ssb", f))
    for name, level in names:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=0)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky's Sky Peak (EoS's S31 scripts) on its station gs208",
                            "(SkyPeak.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--sky-peak-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


def graduation_station(rom, out: Path) -> int:
    """The graduation exam's scripts (EoS S01) as a draft of gs207's scene file."""
    if rom is None:
        raise SystemExit("--graduation-station needs the EoS ROM")
    sf = SceneFile("D13P01", rom, prefix="s_gs207_", debug_file="src/data/ground/sky/ground_data_d13p01_station.h",
                   first_group=1, chapter=GRAD_CHAPTER)
    load_items(rom, sf)
    for level, name, sector in GRAD_STATION:
        try:
            sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
        except Exception as ex:
            print(f"FAILED {level}/{name}: {ex!r}", file=sys.stderr)
    out.write_text(sf.text(["Explorers of Sky's graduation exam (EoS's S01 scripts) on its station gs207",
                            "(SkyGraduation.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--graduation-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


def chapter15_station(rom, out: Path) -> int:
    """All of chapter 15 as one draft of its station's scene file (groups CHAPTER15_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter15-station needs the EoS ROM")
    sf = SceneFile("D09P03", rom, prefix="s_gs197_", debug_file="src/data/ground/sky/ground_data_d09p03_station.h",
                   first_group=CHAPTER15_FIRST_GROUP, chapter=17)
    load_items(rom, sf)
    for level, name, sector in CHAPTER15_STATION:
        text, ssa = rom.load(f"SCRIPT/{level}/{name}")
        if name not in ("m19b1001", "m19b1007"):
            sf.add(text, ssa, sector=sector)
            continue
        parts = ch15_split(text, ssa)
        first = sf.add(*parts[0], sector=sector)
        sf.add(*parts[1], sector=sector)
        if len(parts) == 3:
            sf.add(parts[2][0], ch15_carry_on(ssa, first), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 15 (EoS's m18b1401 and M19 scripts) on its station gs197",
                            "(SkyChapter15.md), in play order. Translated by tools/event_editor/eos_import.py",
                            "--chapter15-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


def chapter12_station(rom, out: Path) -> int:
    """All of chapter 12 as one draft of gs193's scene file (groups CHAPTER12_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter12-station needs the EoS ROM")
    sf = SceneFile("D08P01", rom, prefix="s_gs193_", debug_file="src/data/ground/sky/ground_data_d08p01_station.h",
                   first_group=CHAPTER12_FIRST_GROUP, chapter=14)
    load_items(rom, sf)
    for level, name, sector in CHAPTER12_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 12 (m14a0901 on, EoS's M15 scripts) on its station gs193",
                            "(SkyChapter12.md), in play order. Draft: translated by tools/event_editor/eos_import.py",
                            "--chapter12-station; group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was",
                            "not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


# Spinda's Café's story in play order: EVENT_S30_01 (the crossroads at (6, 3): the sign),
# EVENT_S30_02 (at (7, 2): Wynaut and Wobbuffet, the café), EVENT_S30_03 (at (8, 4): Project P)
CAFE_FIRST_GROUP = 1
CAFE_STATION = [
    ("P01P01A", "s30a0101", 0),
    ("P01P01A", "s30a0201", 0), ("P01P04A", "s30a0202", 0),
    ("P01P01A", "s30a0301", 0), ("P01P04A", "s30a0302", 0), ("S14P01A", "s30a0303", 0),
    ("P01P04A", "s30a0304", 0),
]


def cafe_station(rom, out: Path) -> int:
    """Spinda's Café's story (EoS S30) as one draft of gs194's scene file."""
    if rom is None:
        raise SystemExit("--cafe-station needs the EoS ROM")
    sf = SceneFile("D08P02", rom, prefix="s_gs194_", debug_file="src/data/ground/sky/ground_data_d08p02_station.h",
                   first_group=CAFE_FIRST_GROUP, chapter=CAFE_CHAPTER)
    load_items(rom, sf)
    for level, name, sector in CAFE_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky's Spinda's Café story (EoS's S30 scripts) on its station gs194",
                            "(SpindaCafe.md, \"Explorers of Sky demake\"), in play order. Draft: translated by",
                            "tools/event_editor/eos_import.py --cafe-station; group 0 is a placeholder."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


def chapter11_station(rom, out: Path) -> int:
    """All of chapter 11 as one draft of gs192's scene file (groups CHAPTER11_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter11-station needs the EoS ROM")
    sf = SceneFile("D07P02", rom, prefix="s_gs192_", debug_file="src/data/ground/sky/ground_data_d07p02_station.h",
                   first_group=CHAPTER11_FIRST_GROUP, chapter=13)
    load_items(rom, sf)
    for level, name, sector in CHAPTER11_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 11 (EoS's M13 scripts) on its station gs192 (SkyChapter11.md),",
                            "in play order. Draft: translated by tools/event_editor/eos_import.py --chapter11-station;",
                            "group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


def chapter7_station(rom, out: Path) -> int:
    """All of chapter 7 as one draft of gs187's scene file (groups CHAPTER7_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter7-station needs the EoS ROM")
    sf = SceneFile("D05P02", rom, prefix="s_gs187_", debug_file="src/data/ground/sky/ground_data_d05p02_station.h",
                   first_group=CHAPTER7_FIRST_GROUP, chapter=8)
    load_items(rom, sf)
    for level, name, sector in CHAPTER7_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 7 (EoS's M08 scripts) on its station gs187 (SkyChapter7.md),",
                            "in play order. Draft: translated by tools/event_editor/eos_import.py --chapter7-station;",
                            "group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


def chapter6_station(rom, out: Path) -> int:
    """All of chapter 6 as one draft of gs185's scene file (groups CHAPTER6_FIRST_GROUP.., in play order)."""
    if rom is None:
        raise SystemExit("--chapter6-station needs the EoS ROM")
    sf = SceneFile("D04P02", rom, prefix="s_gs185_", debug_file="src/data/ground/sky/ground_data_d04p02_station.h",
                   first_group=CHAPTER6_FIRST_GROUP, chapter=6)
    load_items(rom, sf)
    for level, name, sector in CHAPTER6_STATION:
        sf.add(*rom.load(f"SCRIPT/{level}/{name}"), sector=sector)
    out.write_text(sf.text(["Explorers of Sky chapter 6 on its station gs185 (SkyChapter6.md), in play order.",
                            "Draft: translated by tools/event_editor/eos_import.py --chapter6-station; group 0",
                            "is a placeholder. Hand-tune it; `TODO eos` marks what was not translated."]))
    st = sf.stats()
    print(f"{out}: {len(sf.groups)} groups, {st['translated']} commands translated, {st['todo']} TODO")
    for n in sf.notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


NEEDS_KINDS = {"map": "Ground maps (MAP_*)", "lives": "Actors (SKY_LIVES_*)", "object": "Objects (SKY_OBJ_*)",
               "music": "Music (MUS_SKY_*)", "cg": "Story CGs (SKY_CUTAWAY_*)",
               "se": "Sound effects (SE_SKY_*: convert_eos_se.py)", "item": "Items (ITEM_*)",
               "dungeon": "Dungeons (SCRIPT_DUNGEON_*)", "var": "Script variables",
               "name": "Other names no header defines yet"}


def chapter2(rom, out: Path) -> int:
    """DIR/sky_<level>_scenes.scene, a file a map, and DIR/needs.txt: the names they use that do not exist yet."""
    if rom is None:
        raise SystemExit("--chapter2 needs the EoS ROM")
    out.mkdir(parents=True, exist_ok=True)
    needs, totals, notes, lines = {}, [0, 0], [], []
    for level, names in CHAPTER2.items():
        sf = SceneFile(level, rom)
        load_items(rom, sf)
        for n in names:
            sf.add(*rom.load(f"SCRIPT/{level}/{n}"))
        path = out / f"sky_{level.lower()}_scenes.scene"
        path.write_text(sf.text([f"Explorers of Sky chapter 2 ({', '.join(names)}), on {level}.",
                                 "Draft: translated by tools/event_editor/eos_import.py --chapter2; not built yet.",
                                 "Hand-tune it; lines marked `TODO eos` are what the translator could not do."]))
        st = sf.stats()
        totals[0] += st["translated"]
        totals[1] += st["todo"]
        lines.append(f"{path.name}: {', '.join(names)}: {st['translated']} commands translated, {st['todo']} TODO")
        defined = scenes.known_names() | set(scenes.cg_extra_names().get("cg", []))
        for k, v in sf.unknown().items():
            needs.setdefault(k, set()).update(n for n in v if n not in defined)
        model = scenes.parse(path.read_text(), str(path))
        for _, w in scenes.unknown_names(model, scenes.cg_extra_names()):
            needs.setdefault("name", set()).add(w)
        notes += sf.notes
    for e in sorted(needs.get("name", set())):
        k = next((k for pre, k in (("SKY_LIVES_", "lives"), ("SKY_OBJ_", "object"), ("MAP_", "map"),
                                   ("MUS_", "music"), ("SKY_CUTAWAY_", "cg"), ("SE_SKY_", "se"), ("ITEM_", "item"),
                                   ("SCRIPT_DUNGEON_", "dungeon")) if e.startswith(pre)), None)
        known = set().union(*(v for kk, v in needs.items() if kk != "name"))
        if k or e in known:
            needs["name"].discard(e)
            if k:
                needs.setdefault(k, set()).add(e)
    txt = ["# The names chapter 2's draft scenes use that do not exist in this branch yet.",
           "# Written by tools/event_editor/eos_import.py --chapter2. Check the drafts with",
           "#   python3 tools/event_editor/scenes.py check --allow-unknown events/sky/draft/ch2/*.scene", ""]
    for k, title in NEEDS_KINDS.items():
        if needs.get(k):
            txt.append(f"[{title}]")
            txt += [f"    {n}" for n in sorted(needs[k])]
            txt.append("")
    txt.append("[Files]")
    txt += [f"    {ln}" for ln in lines]
    txt.append(f"    total: {totals[0]} commands translated, {totals[1]} TODO")
    (out / "needs.txt").write_text("\n".join(txt) + "\n")
    print("\n".join(lines))
    print(f"total: {totals[0]} translated, {totals[1]} TODO")
    for n in notes:
        print(f"note: {n}", file=sys.stderr)
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("rom", nargs="?", help="the EoS ROM (only read)")
    ap.add_argument("scripts", nargs="*", help="SCRIPT/<LEVEL>/<name> or <name> (one group each)")
    ap.add_argument("--exps", action="append", default=[], help="an ExplorerScript file instead of the ROM")
    ap.add_argument("--ssa", action="append", default=[], help="its SSA as JSON (--dump writes one)")
    ap.add_argument("-o", "--out", help="the .scene file to write (default: print it)")
    ap.add_argument("--dump", help="write each script's .exps and .ssa.json to this folder")
    ap.add_argument("--level", help="the map's level (default: the first script's)")
    ap.add_argument("--title", default="", help="a line for the file's header comment")
    ap.add_argument("--compare", metavar="SCENE:gN[,gM]", help="compare the translation with hand-made groups")
    ap.add_argument("--detail", action="store_true", help="with --compare: list what differs")
    ap.add_argument("--chapter2", metavar="DIR", help="translate all of chapter 2's scripts (CHAPTER2) into DIR")
    ap.add_argument("--chapter2-station", metavar="FILE",
                    help="all of chapter 2 in play order as one draft of gs180's scene file (CHAPTER2_STATION)")
    ap.add_argument("--chapter3-station", metavar="FILE",
                    help="all of chapter 3 in play order as one draft of gs181's scene file (CHAPTER3_STATION)")
    ap.add_argument("--chapter4-station", metavar="FILE",
                    help="all of chapter 4 in play order as one draft of gs182's scene file (CHAPTER4_STATION)")
    ap.add_argument("--chapter5-station", metavar="FILE",
                    help="all of chapter 5 in play order as one draft of gs184's scene file (CHAPTER5_STATION)")
    ap.add_argument("--chapter6-station", metavar="FILE",
                    help="all of chapter 6 in play order as one draft of gs185's scene file (CHAPTER6_STATION)")
    ap.add_argument("--chapter7-station", metavar="FILE",
                    help="all of chapter 7 in play order as one draft of gs187's scene file (CHAPTER7_STATION)")
    ap.add_argument("--chapter8-station", metavar="FILE",
                    help="all of chapter 8 in play order as one draft of gs188's scene file (CHAPTER8_STATION)")
    ap.add_argument("--chapter9-station", metavar="FILE",
                    help="all of chapter 9 in play order as one draft of gs189's scene file (CHAPTER9_STATION)")
    ap.add_argument("--chapter10-station", metavar="FILE",
                    help="all of chapter 10 in play order as one draft of gs190's scene file (CHAPTER10_STATION)")
    ap.add_argument("--chapter16-station", metavar="FILE",
                    help="write chapter 16's station scenes (SkyChapter16.md) as a draft of its station's file")
    ap.add_argument("--chapter17-station", metavar="FILE",
                    help="write chapter 17's station scenes (SkyChapter17.md) as a draft of its station's file")
    ap.add_argument("--chapter17b-station", metavar="FILE",
                    help="write chapter 17's second half's station scenes (SkyChapter17.md)")
    ap.add_argument("--chapter18-station", metavar="FILE",
                    help="write chapter 18's station scenes (SkyChapter18.md) as a draft of its station's file")
    ap.add_argument("--chapter18b-station", metavar="FILE",
                    help="write chapter 18's M23's station scenes (SkyChapter18.md) as a draft of its station's file")
    ap.add_argument("--chapter19-station", metavar="FILE",
                    help="write chapter 19's station scenes (SkyChapter19.md) as a draft of its station's file")
    ap.add_argument("--chapter20-station", metavar="FILE",
                    help="write chapter 20's station scenes (SkyChapter20.md) as a draft of its station's file")
    ap.add_argument("--chapter21-station", metavar="FILE",
                    help="write chapter 21's station scenes (SkyChapter21.md) as a draft of its station's file")
    ap.add_argument("--sky-peak-station", metavar="FILE", help="write Sky Peak's station scenes")
    ap.add_argument("--graduation-station", metavar="FILE", help="write the graduation exam's station scenes")
    ap.add_argument("--chapter15-station", metavar="FILE",
                    help="write chapter 15's station scenes (SkyChapter15.md) as a draft of its station's file")
    ap.add_argument("--chapter14-station", metavar="FILE",
                    help="write chapter 14's station scenes (SkyChapter14.md) as a draft of its station's file")
    ap.add_argument("--chapter14b-station", metavar="FILE",
                    help="write chapter 14's station scenes (SkyChapter14.md) as a draft of its station's file")
    ap.add_argument("--chapter13-station", metavar="FILE",
                    help="all of chapter 13 in play order as one draft of gs195's scene file (CHAPTER13_STATION)")
    ap.add_argument("--chapter12-station", metavar="FILE",
                    help="all of chapter 12 in play order as one draft of gs193's scene file (CHAPTER12_STATION)")
    ap.add_argument("--chapter11-station", metavar="FILE",
                    help="all of chapter 11 in play order as one draft of gs192's scene file (CHAPTER11_STATION)")
    ap.add_argument("--chapter10b-station", metavar="FILE",
                    help="all of chapter 10b in play order as one draft of gs191's scene file (CHAPTER10B_STATION)")
    ap.add_argument("--cafe-station", metavar="FILE",
                    help="Spinda's Café's story (EoS S30) as one draft of gs194's scene file (CAFE_STATION)")
    ap.add_argument("--chapter6b-station", metavar="FILE",
                    help="all of chapter 6b in play order as one draft of gs186's scene file (CHAPTER6B_STATION)")
    args = ap.parse_args(argv)
    rom = Rom(args.rom) if args.rom else None
    if args.cafe_station:
        return cafe_station(rom, Path(args.cafe_station))
    if args.chapter4_station:
        return chapter4_station(rom, Path(args.chapter4_station))
    if args.chapter5_station:
        return chapter5_station(rom, Path(args.chapter5_station))
    if args.chapter6_station:
        return chapter6_station(rom, Path(args.chapter6_station))
    if args.chapter6b_station:
        return chapter6b_station(rom, Path(args.chapter6b_station))
    if args.chapter7_station:
        return chapter7_station(rom, Path(args.chapter7_station))
    if args.chapter8_station:
        return chapter8_station(rom, Path(args.chapter8_station))
    if args.chapter9_station:
        return chapter9_station(rom, Path(args.chapter9_station))
    if args.chapter10_station:
        return chapter10_station(rom, Path(args.chapter10_station))
    if args.chapter16_station:
        return chapter16_station(rom, Path(args.chapter16_station))
    if args.chapter17_station:
        return chapter17_station(rom, Path(args.chapter17_station))
    if args.chapter17b_station:
        return chapter17b_station(rom, Path(args.chapter17b_station))
    if args.chapter18_station:
        return chapter18_station(rom, Path(args.chapter18_station))
    if args.chapter18b_station:
        return chapter18b_station(rom, Path(args.chapter18b_station))
    if args.chapter19_station:
        return chapter19_station(rom, Path(args.chapter19_station))
    if args.chapter20_station:
        return chapter20_station(rom, Path(args.chapter20_station))
    if args.chapter21_station:
        return chapter21_station(rom, Path(args.chapter21_station))
    if args.sky_peak_station:
        return sky_peak_station(rom, Path(args.sky_peak_station))
    if args.graduation_station:
        return graduation_station(rom, Path(args.graduation_station))
    if args.chapter15_station:
        return chapter15_station(rom, Path(args.chapter15_station))
    if args.chapter14_station:
        return chapter14_station(rom, Path(args.chapter14_station))
    if args.chapter14b_station:
        return chapter14b_station(rom, Path(args.chapter14b_station))
    if args.chapter13_station:
        return chapter13_station(rom, Path(args.chapter13_station))
    if args.chapter12_station:
        return chapter12_station(rom, Path(args.chapter12_station))
    if args.chapter11_station:
        return chapter11_station(rom, Path(args.chapter11_station))
    if args.chapter10b_station:
        return chapter10b_station(rom, Path(args.chapter10b_station))
    if args.chapter3_station:
        return chapter3_station(rom, Path(args.chapter3_station))
    if args.chapter2:
        return chapter2(rom, Path(args.chapter2))
    if args.chapter2_station:
        return chapter2_station(rom, Path(args.chapter2_station))
    inputs = []
    for name in args.scripts:
        text, ssa = rom.load(name)
        inputs.append((text, ssa))
        if args.dump:
            d = Path(args.dump)
            d.mkdir(parents=True, exist_ok=True)
            (d / f"{ssa['script']}__{ssa['level']}.exps").write_text(text)
            (d / f"{ssa['script']}__{ssa['level']}.ssa.json").write_text(json.dumps(ssa, indent=1))
    for e, s in zip(args.exps, args.ssa):
        inputs.append((Path(e).read_text(), json.loads(Path(s).read_text())))
    if args.dump and not args.out:
        return 0
    if not inputs:
        ap.error("no scripts")
    sf = SceneFile(args.level or inputs[0][1]["level"], rom)
    load_items(rom, sf)
    for text, ssa in inputs:
        sf.add(text, ssa)
    header = ["Draft: translated from Explorers of Sky by tools/event_editor/eos_import.py.",
              "Hand-tune it; lines marked `TODO eos` are what the translator could not do."]
    if args.title:
        header.insert(0, args.title)
    text = sf.text(header)
    if args.compare:
        path, groups = args.compare.rsplit(":", 1)
        hand_model = scenes.parse(Path(path).read_text(), path)
        hand = [b for g in groups.split(",") for b in group_scripts(hand_model, g)]
        made_model = scenes.parse(text)
        made = [b for g in range(len(sf.groups)) for b in group_scripts(made_model, f"g{g}")]
        print(compare_report(f"{', '.join(t.name for t in sf.groups)} vs {args.compare}", compare(hand, made), args.detail))
        if not args.out:
            return 0
    if args.out:
        Path(args.out).write_text(text)
    else:
        sys.stdout.write(text)
    st = sf.stats()
    unk = sf.unknown()
    print(f"{args.out or '-'}: {st['translated']} commands translated, {st['todo']} TODO", file=sys.stderr)
    for k, v in sorted(unk.items()):
        print(f"  needs {k}: {', '.join(sorted(v))}", file=sys.stderr)
    for n in sf.notes:
        print(f"  note: {n}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
