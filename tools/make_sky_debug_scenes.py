#!/usr/bin/env python3
"""Explorers of Sky demake: the debug menu's scene list (Start in free roam,
Scenes; src/sky_debug_scene.c).

    tools/make_sky_debug_scenes.py OUT.h   (the build: build/.../sky_debug_scenes.h)

Every EoS scene the demo plays is an EXECUTE_SUBSTATION line in one of the
story's event lists (the EoS coroutines EVENT_M0x_*: chapter 1's opening,
chapter 2's and chapter 3's events, the dungeons' after-events). For each such
line this writes a script that starts the story there:

  SCENARIO_CALC(the scenario the scene starts at), then the rest of its event
  list, from that scene on (so the story goes on as it would: the next scenes,
  free roam, the next dungeon).

The scenario a scene starts at is the list's entry scenario (LISTS below,
from the events' own documentation) carried through the scenario changes of
the scenes before it in the list (SCENARIO_CALC in their scene scripts,
events/sky/scenes/*.scene) and of the list itself. A chapter's first scene
goes through EVENT_DIVIDE instead (it queues the chapter card), as the
make DEBUG_BOOT_EVENT=SKY_CH2_START / SKY_CH3_START test boots do. Each
scene's name is its EoS script (the scene file's "# group N: EoS ..." header
or the list's comment). The dungeons are entries too, by their debug events.

Generated at build time; not in git.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EVENT_DATA = "src/data/ground/ground_event_data.h"
CH2 = "src/data/ground/sky/sky_ch2_events.h"
CH3 = "src/data/ground/sky/sky_ch3_events.h"
CH4 = "src/data/ground/sky/sky_ch4_events.h"
CH5 = "src/data/ground/sky/sky_ch5_events.h"
CH6 = "src/data/ground/sky/sky_ch6_events.h"
CH6B = "src/data/ground/sky/sky_ch6b_events.h"
CH7 = "src/data/ground/sky/sky_ch7_events.h"
CH8 = "src/data/ground/sky/sky_ch8_events.h"
CH9 = "src/data/ground/sky/sky_ch9_events.h"
CH10 = "src/data/ground/sky/sky_ch10_events.h"
CH10B = "src/data/ground/sky/sky_ch10b_events.h"
CH11 = "src/data/ground/sky/sky_ch11_events.h"
CH12 = "src/data/ground/sky/sky_ch12_events.h"
CH13 = "src/data/ground/sky/sky_ch13_events.h"
CH14 = "src/data/ground/sky/sky_ch14_events.h"
CH14B = "src/data/ground/sky/sky_ch14b_events.h"
CH15 = "src/data/ground/sky/sky_ch15_events.h"
CH16 = "src/data/ground/sky/sky_ch16_events.h"
CH17 = "src/data/ground/sky/sky_ch17_events.h"
CH17B = "src/data/ground/sky/sky_ch17b_events.h"
CH18 = "src/data/ground/sky/sky_ch18_events.h"
CH19 = "src/data/ground/sky/sky_ch19_events.h"
CH20 = "src/data/ground/sky/sky_ch20_events.h"
CH21 = "src/data/ground/sky/sky_ch21_events.h"
CAFE = "src/data/ground/sky/sky_cafe_events.h"
PEAK = "src/data/ground/sky/sky_peak_events.h"
SCENES = {
    "d01p01": "events/sky/scenes/sky_d01p01_scenes.scene",   # gs178, chapter 1
    "d01p02": "events/sky/scenes/sky_d01p02_scenes.scene",   # gs179, Beach Cave's pit
    "d02p01": "events/sky/scenes/sky_d02p01_scenes.scene",   # gs180, chapter 2
    "d02p02": "events/sky/scenes/sky_d02p02_scenes.scene",   # gs181, chapter 3
    "d03p01": "events/sky/scenes/sky_d03p01_scenes.scene",   # gs182, chapter 4
    "d04p01": "events/sky/scenes/sky_d04p01_scenes.scene",   # gs184, chapter 5
    "d04p02": "events/sky/scenes/sky_d04p02_scenes.scene",   # gs185, chapter 6
    "d05p01": "events/sky/scenes/sky_d05p01_scenes.scene",   # gs186, chapter 6b
    "d05p02": "events/sky/scenes/sky_d05p02_scenes.scene",   # gs187, chapter 7
    "d06p01": "events/sky/scenes/sky_d06p01_scenes.scene",   # gs188, chapter 8
    "d06p02": "events/sky/scenes/sky_d06p02_scenes.scene",   # gs189, chapter 9
    "d06p03": "events/sky/scenes/sky_d06p03_scenes.scene",   # gs190, chapter 10
    "d07p01": "events/sky/scenes/sky_d07p01_scenes.scene",   # gs191, chapter 10b
    "d07p02": "events/sky/scenes/sky_d07p02_scenes.scene",   # gs192, chapter 11
    "d08p01": "events/sky/scenes/sky_d08p01_scenes.scene",   # gs193, chapter 12
    "d09p01": "events/sky/scenes/sky_d09p01_scenes.scene",   # gs195, chapter 13
    "d09p02": "events/sky/scenes/sky_d09p02_scenes.scene",   # gs196, chapter 14
    "d10p01": "events/sky/scenes/sky_d10p01_scenes.scene",   # gs198, chapter 14 after Chasm Cave's way in
    "d09p03": "events/sky/scenes/sky_d09p03_scenes.scene",   # gs197, chapter 15
    "d10p02": "events/sky/scenes/sky_d10p02_scenes.scene",   # gs199, chapter 16
    "d10p03": "events/sky/scenes/sky_d10p03_scenes.scene",   # gs200, chapter 17
    "d11p01": "events/sky/scenes/sky_d11p01_scenes.scene",   # gs201, chapter 17's second half
    "d11p02": "events/sky/scenes/sky_d11p02_scenes.scene",   # gs202, chapter 18
    "d11p03": "events/sky/scenes/sky_d11p03_scenes.scene",   # gs203, chapter 18's Brine Cave
    "d12p01": "events/sky/scenes/sky_d12p01_scenes.scene",   # gs204, chapter 19
    "d12p02": "events/sky/scenes/sky_d12p02_scenes.scene",   # gs205, chapter 20
    "d12p04": "events/sky/scenes/sky_d12p04_scenes.scene",   # gs206, chapter 21
    "d08p02": "events/sky/scenes/sky_d08p02_scenes.scene",   # gs194, Spinda's Café's story
    "d13p02": "events/sky/scenes/sky_d13p02_scenes.scene",   # gs208, Sky Peak
}
STATION_FILE = {"gs178": "d01p01", "gs179": "d01p02", "gs180": "d02p01", "gs181": "d02p02",
                "gs182": "d03p01", "gs184": "d04p01", "gs185": "d04p02",
                "gs186": "d05p01", "gs187": "d05p02", "gs188": "d06p01", "gs189": "d06p02", "gs190": "d06p03",
                "gs191": "d07p01", "gs192": "d07p02", "gs193": "d08p01", "gs194": "d08p02", "gs195": "d09p01", "gs196": "d09p02",
                "gs197": "d09p03", "gs198": "d10p01",
                "gs199": "d10p02", "gs200": "d10p03", "gs201": "d11p01",
                "gs202": "d11p02",
                "gs203": "d11p03", "gs204": "d12p01", "gs205": "d12p02", "gs206": "d12p04", "gs208": "d13p02"}
# chapter 1's scene names (its scene file lists them in a header table)
CH1_NAMES = {
    ("d01p01", 4): ("m01a0101", "Storm at sea"), ("d01p01", 5): ("m01a0103", "Washed ashore"),
    ("d01p01", 6): ("m01a0104", "The guild at dusk"), ("d01p01", 7): ("m01a0202", "Krabby's bubbles"),
    ("d01p01", 8): ("m01a0203", "Krabby at sunset"), ("d01p01", 1): ("m01a0204", "The beach: the hero wakes"),
    ("d01p02", 1): ("m01a0701", "Beach Cave's pit"), ("d01p01", 3): ("m01a0702", "A team"),
}

# names for scenes whose list comment gives none (EoS script: what happens)
NAMES = {
    "m02a0301": "Chatot: the job board", "m02a0601": "the night: the hero's past",
    "m02a0602": "the night: B2F", "m03a0201": "Kecleon's shop first", "m03a0301": "Marill and Azurill",
    "m03d0314": "after the scream", "m03a0401": "Drowzee bumps the hero", "c00a0701": "the scream",
    "c00a1701": "out of the vision", "m03a0403": "after the vision", "m03a0502": "Chatot: the outlaw",
    "m03a1203": "after the reward", "m03a1302": "the storm: awake", "m03a1303": "lightning",
    "m03a1305": "the forest's Time Gear", "m03a1306": "the lake's Time Gear",
    "m03a1307": "the volcano's Time Gear", "m03a1308": "the flow of time", "m03a1309": "the storm again",
    "m03a1311": "awake again", "m03a1312": "the dream: the forest", "m03a1314": "Grovyle",
    "m03a0701": "That didn't end well...",
    "m04a0101": "Loudred: sentry duty", "m02d0112": "the footprint, remembered",
    "m04a0103": "the hole at the gate", "m04a0104": "the hole", "m04a0105": "the tunnel",
    "m04a0106": "to the sentry post", "m04a0201": "the results", "m04a0301": "no dinner",
    "m04a0302": "the night, hungry",
    "m05a0103": "the vision: the leaves", "m05a0104": "the waterfall's secret", "m05a0202": "the world map",
    "m05a0203": "Understood?", "m05a0302": "the vision in the cave", "m05a0501": "the waterfall again",
    "m05d0314": "the vision at the falls", "m05d0614": "the vision in the depths", "m05a0705": "That shape...",
    "m05d0335": "the night: the falls", "m05a0804": "the night", "m05a0806": "the night",
    "m03d0412": "the night: the square", "m05a0808": "the night", "m05d0312": "the night: the falls",
    "m05d0612": "the night: the depths", "m05a0811": "the night", "m05a0401": "That didn't end well...",
    "m09d0612": "the voices: That's it!", "m09d0613": "Whose voice was that?",
    "m09d0614": "the voices: the Drought Stone", "m09d0615": "only a voice",
    "m09d0212": "the camp: the red stone", "m09a0606": "Fogbound Lake", "m09a0701": "Team Skull's apples",
    "m10a0201": "Are you ready?", "m10a0904": "the base camp in the rain", "m10a0905": "Groudon",
    "m10a1101": "Uxie", "m10a1202": "the lake's lights", "m10a1205": "the flow of time",
    "m10a1209": "the Time Gear", "m10a0901": "the peak", "m10a0902": "the guild at the lake",
    "m10a0903": "Groudon", "m10a1201": "Uxie's lake at night", "m10a1204": "Behold!",
    "m10a1206": "Uxie's story", "m10a1207": "the lights", "m10a1208": "the guild arrives",
    "m10a1210": "the lake's glow", "m11a0201": "Dusknoir's coming!", "m11a0301": "the night",
    "m11a0303": "the gate at night", "m11a0401": "Dusknoir in town?", "m11a0501": "Dusknoir",
    "m11a0502": "the guild's welcome", "m11a0601": "dinner with Dusknoir", "m11a0702": "the night",
    "m11a0703": "time's flow", "m11a0704": "the hero's doubts", "m11a0705": "Groudon, remembered",
    "m11a0706": "Uxie, remembered", "m11a0707": "the dream: Grovyle", "s30a0101": "Spinda's plan", "s30a0201": "the café opens", "s30a0202": "the café",
    "s30a0301": "the grand opening", "s30a0304": "after Project P", "m11d0512": "Dusknoir, remembered", "m10a1211": "the Time Gear's glow", "m10a1212": "time restored", "m10d0952": "Groudon's heart, remembered",
}
NAMES.update({
    "m23a0401": "Brine Cave: ready?", "m23a0402": "Lower Brine Cave: go on?",
    "m23a0301": "beaten back", "m23a0501": "the rest stop", "m23a0601": "beaten back again",
    "m23a0701": "into the pit", "m23a0703": "the pit's end", "m23a0704": "the pattern on the wall",
    "m23a0706": "Team Skull: the fight", "m23a0801": "back into the pit", "m23a0901": "Kabutops is down",
    "m23a1001": "the shore", "m23a1002": "the sea outside", "m23a1003": "the carving lights up",
    "m23a1007": "the beam of light", "m23a1008": "Lapras",
    "m06a0201": "Chimecho at the boards", "m06a0401": "Loudred's sentry duty",
    "m07a0501": "back empty-handed", "m07a1101": "the crew room",
    "m08a0102": "the crew room at night", "m08a0203": "Grovyle at the Time Gear",
    "m08a0301": "the day to get ready", "m08a0502": "the way on the map", "m08a0602": "the world map",
    "m08a0801": "fainted at the coast", "m08a0901": "which way?", "m08a1001": "Craggy Coast cleared",
    "m08a1002": "the world map", "m08a1003": "Mt. Horn's camp", "m08a0701": "Side Path cleared",
    "m08b1201": "fainted on Mt. Horn", "m08a1101": "Rock Path cleared", "m08b1301": "which way?",
})
# scenes that start at another scenario than the one carried to them
# ((list, group) or (list, EoS script) or (list, EoS script, its nth time in
# the list): scenario): the faint path's first night back (m02a0601-0603);
# the scenes of lists that branch on the scenario (each branch's scenario)
SCENARIO_AT = {("SKY_DRENCHED_BLUFF_FAINTED", 21): (3, 4), ("SKY_DRENCHED_BLUFF_FAINTED", 22): (3, 4),
               ("SKY_DRENCHED_BLUFF_FAINTED", 23): (3, 4),
               # chapter 6's mornings: any other day, EVENT_M06_01 (7, 0), _03 and _04 (7, 2), _05 (7, 5)
               ("SKY_CH6_ADDRESS", "c00a0101", 1): (7, 1), ("SKY_CH6_ADDRESS", "m06a0101"): (7, 0),
               ("SKY_CH6_ADDRESS", "c00a0101", 2): (7, 2), ("SKY_CH6_ADDRESS", "m06a0301"): (7, 2),
               ("SKY_CH6_ADDRESS", "c00a0101", 3): (7, 2), ("SKY_CH6_ADDRESS", "m06a0401"): (7, 2),
               ("SKY_CH6_ADDRESS", "m06a0402"): (7, 4), ("SKY_CH6_ADDRESS", "m06a0403"): (7, 4),
               ("SKY_CH6_ADDRESS", "m06a0501"): (7, 5),
               # chapter 6b's mornings: EVENT_M07_13 at (8, 3)
               ("SKY_CH6B_ADDRESS", "m07a1301"): (8, 3), ("SKY_CH6B_ADDRESS", "m07a1302"): (8, 3),
               # chapter 7's dungeons: each branch's scenario
               ("SKY_CH7_GETOUT", "m08a0701"): (9, 2), ("SKY_CH7_GETOUT", "m08b1201"): (9, 4),
               ("SKY_CH7_GETOUT", "m08a1101"): (9, 5),
               # chapter 18's way out of the three parts of Brine Cave
               ("SKY_CH18_GETOUT", "m23a0301"): (24, 1), ("SKY_CH18_GETOUT", "m23a0501"): (24, 1),
               ("SKY_CH18_GETOUT", "m23a0601"): (24, 2), ("SKY_CH18_GETOUT", "m23a0701"): (24, 2),
               ("SKY_CH18_GETOUT", "m23a0801"): (24, 3), ("SKY_CH18_GETOUT", "m23a0901"): (24, 3),
               # Spinda's Café's story: one event, three of EoS's coroutines (S30_01 .. _03)
               ("SKY_CAFE_STORY", 2): (7, 2), ("SKY_CAFE_STORY", 4): (8, 4),
               # Sky Peak's branches: the summit way's first way on (s31a3401 at
               # (29, 29)), the village's climb prompt (at the village), the
               # summit way's way back
               ("SKY_CH19_TOWER_ON", 27): (25, 4),
               ("SKY_PEAK_CLIMB", 39): (29, 29), ("SKY_PEAK_CLIMB", 65): (29, 10),
               ("SKY_PEAK_RETURN", 75): (29, 29)}
# scenes listed under another chapter than their list's ((list, group): chapter)
CHAPTER_AT = {("SKY_CAFE_STORY", g): 6 for g in range(2, 8)}

# (chapter, title, source file, script array, entry scenario or None (carried
# from the list before), default scene file, first scene through EVENT_DIVIDE)
LISTS = [
    (1, "Opening", EVENT_DATA, "EVENT_M01E01A_L001", (2, 0), "d01p01", False),
    (1, "After Beach Cave", EVENT_DATA, "EVENT_M01E01A_L003", (2, 0), "d01p01", False),
    (2, "Joining the guild", CH2, "SKY_CH2", (3, 0), "d02p01", True),
    (2, "The first job", CH2, "SKY_CH2_JOB", None, "d02p01", False),
    (2, "Drenched Bluff cleared", CH2, "SKY_DRENCHED_BLUFF_CLEARED", (3, 3), "d02p01", False),
    (2, "Fainted in Drenched Bluff", CH2, "SKY_DRENCHED_BLUFF_FAINTED", (3, 3), "d02p01", False),
    (3, "The morning", CH3, "SKY_CH3_MORNING", (4, 0), "d02p02", True),
    (3, "The address", CH3, "SKY_CH3_ADDRESS", (4, 0), "d02p02", False),
    (3, "Treasure Town", CH3, "SKY_CH3_TOWN", (4, 0), "d02p02", False),
    (3, "The square's edge", CH3, "SKY_CH3_DETOUR", (4, 1), "d02p02", False),
    (3, "The Kecleon brothers", CH3, "SKY_CH3_KECLEON", (4, 1), "d02p02", False),
    (3, "The vision", CH3, "SKY_CH3_VISION", (4, 2), "d02p02", False),
    (3, "The outlaw", CH3, "SKY_CH3_OUTLAW", (4, 3), "d02p02", False),
    (3, "Mt. Bristle cleared", EVENT_DATA, "SKY_MT_BRISTLE_CLEARED", (4, 5), "d02p02", False),
    (3, "Drowzee beaten", EVENT_DATA, "SKY_MT_BRISTLE_PEAK_CLEARED", (4, 6), "d02p02", False),
    (3, "Fainted on Mt. Bristle", EVENT_DATA, "SKY_MT_BRISTLE_FAINTED", (4, 5), "d02p02", False),
    (4, "The card", CH4, "SKY_CH4_MORNING", (5, 0), "d03p01", True),
    (4, "Sentry duty", CH4, "SKY_CH4_SENTRY", (5, 0), "d03p01", False),
    (5, "The card", CH5, "SKY_CH5_MORNING", (6, 0), "d04p01", False),
    (5, "The briefing", CH5, "SKY_CH5_BRIEFING", (6, 0), "d04p01", False),
    (5, "To Waterfall Cave", CH5, "SKY_WATERFALL_CAVE_ENTER", (6, 2), "d04p01", False),
    (5, "Waterfall Cave cleared", CH5, "SKY_WATERFALL_CAVE_CLEARED", (6, 5), "d04p01", False),
    (5, "The night", CH5, "SKY_CH5_NIGHT", (6, 6), "d04p01", False),
    (5, "Fainted in Waterfall Cave", CH5, "SKY_WATERFALL_CAVE_FAINTED", (6, 5), "d04p01", False),
    (5, "Spinda's Café", CAFE, "SKY_CAFE_STORY", (6, 2), "d08p02", False),
    (6, "The card", CH6, "SKY_CH6_MORNING", (7, 0), "d04p02", False),
    (6, "The address", CH6, "SKY_CH6_ADDRESS", (7, 0), "d04p02", False),
    (6, "The way up to B1F", CH6, "SKY_CH6_B1F", (7, 1), "d04p02", False),
    (6, "Dinner with Team Skull", CH6B, "SKY_CH6B_EVENING", (8, 0), "d05p01", False),
    (6, "The address: Perfect Apples", CH6B, "SKY_CH6B_ADDRESS", (8, 0), "d05p01", False),
    (6, "To Apple Woods", CH6B, "SKY_APPLE_WOODS_ENTER", (8, 1), "d05p01", False),
    (6, "Apple Woods cleared", CH6B, "SKY_APPLE_WOODS_CLEARED", (8, 2), "d05p01", False),
    (6, "Back without the apples", CH6B, "SKY_CH6B_RETURN", (8, 3), "d05p01", False),
    (6, "Fainted in Apple Woods", CH6B, "SKY_APPLE_WOODS_FAINTED", (8, 2), "d05p01", False),
    (7, "The expedition's members", CH7, "SKY_CH7_EVENING", (9, 0), "d05p02", False),
    (7, "The address", CH7, "SKY_CH7_ADDRESS", (9, 0), "d05p02", False),
    (7, "The briefing", CH7, "SKY_CH7_DEPART", (9, 1), "d05p02", False),
    (7, "Setting out", CH7, "SKY_CH7_SET_OUT", (9, 1), "d05p02", False),
    (7, "The coast camp: which way?", CH7, "SKY_COAST_CHOICE", (9, 2), "d05p02", False),
    (7, "After the dungeons", CH7, "SKY_CH7_GETOUT", (9, 2), "d05p02", False),
    (7, "Mt. Horn's camp: which way?", CH7, "SKY_HORN_CHOICE", (9, 4), "d05p02", False),
    (8, "The base camp", CH8, "SKY_CH8_ARRIVAL", (10, 0), "d06p01", True),
    (8, "Foggy Forest cleared", CH8, "SKY_FOGGY_FOREST_CLEARED", (10, 2), "d06p01", False),
    (8, "After the save", CH8, "SKY_CH8_AFTER_SAVE", (10, 2), "d06p01", False),
    # EoS plays these two in its chapters 15 and 19 (not in the demo's story)
    (8, "Flashbacks (EoS chapters 15, 19)", CH8, "SKY_CH8_FLASHBACKS", (10, 2), "d06p01", False),
    (9, "Steam Cave", CH9, "SKY_CH9_ARRIVAL", (11, 0), "d06p02", True),
    (9, "The guild at the lake", CH9, "SKY_CH9_LAKESHORE", (11, 1), "d06p02", False),
    (9, "The vision", CH9, "SKY_CH9_VISION", (11, 3), "d06p02", False),
    (9, "The peak: Groudon", CH9, "SKY_STEAM_CAVE_PEAK", (11, 4), "d06p02", False),
    (9, "Groudon beaten", CH9, "SKY_GROUDON_BEATEN", (11, 5), "d06p02", False),
    (9, "Fogbound Lake", CH9, "SKY_CH9_AFTER_SAVE", (11, 5), "d06p02", False),
    # EoS plays this one in its chapter 20 (not in the demo's story)
    (9, "Flashback (EoS chapter 20)", CH9, "SKY_CH9_FLASHBACKS", (11, 5), "d06p02", False),
    (10, "The morning: Dusknoir", CH10, "SKY_CH10_ARRIVAL", (12, 0), "d06p03", True),
    (10, "The address", CH10, "SKY_CH10_ADDRESS", (12, 0), "d06p03", False),
    (10, "Dusknoir in town", CH10, "SKY_CH10_TOWN", (12, 3), "d06p03", False),
    (10, "The night", CH10, "SKY_CH10_DAY_END", (12, 1), "d06p03", False),
    (10, "Flashback (a later chapter)", CH10, "SKY_CH10_FLASHBACKS", (12, 4), "d06p03", False),
    (10, "To Amp Plains", CH10B, "SKY_AMP_PLAINS_ENTER", (13, 1), "d07p01", True),
    (10, "Far Amp Plains: the way on", CH10B, "SKY_FAR_AMP_WAY_ON", (13, 2), "d07p01", False),
    (10, "Treasure Town", CH10B, "SKY_CH10B_TOWN", (13, 2), "d07p01", False),
    (10, "After the dungeons", CH10B, "SKY_CH10B_GETOUT", (13, 3), "d07p01", False),
    (10, "The beach", CH10B, "SKY_CH10B_AFTER_SAVE", (13, 4), "d07p01", False),
    (10, "Flashbacks (later chapters)", CH10B, "SKY_CH10B_FLASHBACKS", (13, 4), "d07p01", False),
    (11, "The news: Grovyle", CH11, "SKY_CH11_ARRIVAL", (14, 0), "d07p02", True),
    (11, "The plan", CH11, "SKY_CH11_GUILD", (14, 1), "d07p02", False),
    (11, "To Northern Desert", CH11, "SKY_NORTHERN_DESERT_ENTER", (14, 2), "d07p02", False),
    (11, "After Northern Desert", CH11, "SKY_CH11_GETOUT", (14, 4), "d07p02", False),
    (11, "The vision", CH11, "SKY_CH11_VISION", (14, 5), "d07p02", False),
    (11, "To Quicksand Cave", CH11, "SKY_QUICKSAND_CAVE_ENTER", (14, 6), "d07p02", False),
    (11, "Quicksand Pit: the way on", CH11, "SKY_QUICKSAND_WAY_ON", (15, 1), "d07p02", False),
    (12, "The card: the plan", CH12, "SKY_CH12_MORNING", (15, 3), "d08p01", True),
    (12, "To Crystal Cave", CH12, "SKY_CRYSTAL_CAVE_ENTER", (15, 4), "d08p01", False),
    (12, "After the dungeons", CH12, "SKY_CH12_GETOUT", (16, 1), "d08p01", False),
    (12, "The crystals' hint", CH12, "SKY_CRYSTAL_HINT", (16, 2), "d08p01", False),
    (12, "The crystals all blue", CH12, "SKY_CRYSTALS_SOLVED", (16, 2), "d08p01", False),
    (12, "The guild: Grovyle won", CH12, "SKY_CH12_AFTER_SAVE", (16, 2), "d08p01", False),
    (13, "The card: Dusknoir's news", CH13, "SKY_CH13_START", (17, 0), "d09p01", True),
    (13, "The first night", CH13, "SKY_CH13_NIGHT", (17, 1), "d09p01", False),
    (13, "The capture", CH13, "SKY_CH13_CAPTURE", (17, 3), "d09p01", False),
    (14, "The card: the paralyzed future", CH14, "SKY_CH14_START", (18, 0), "d09p02", True),
    (14, "The stockade", CH14, "SKY_CH14_JAILERS", (18, 2), "d09p02", False),
    (14, "The way out", CH14, "SKY_CH14_AFTER_SAVE", (18, 2), "d09p02", False),
    (14, "After Chasm Cave", CH14B, "SKY_CH14_GETOUT", (18, 3), "d10p01", False),
    (14, "The Sealed Ruin's pit", CH14B, "SKY_SEALED_HALL_WAY_ON", (19, 2), "d10p01", False),
    (15, "The card: the hideout", CH15, "SKY_CH15_START", (20, 0), "d09p03", True),
    (15, "To Dusk Forest", CH15, "SKY_DUSK_FOREST_WAY_ON", (20, 1), "d09p03", False),
    (15, "To Deep Dusk Forest", CH15, "SKY_DEEP_DUSK_FOREST_WAY_ON", (20, 3), "d09p03", False),
    (15, "After the forests", CH15, "SKY_CH15_GETOUT", (20, 2), "d09p03", False),
    (15, "The Passage of Time", CH15, "SKY_CH15_PASSAGE", (20, 4), "d09p03", False),
    (16, "The card: the beach", CH16, "SKY_CH16_START", (21, 0), "d10p02", True),
    (16, "Sharpedo Bluff", CH16, "SKY_CH16_AFTER_SAVE", (21, 1), "d10p02", False),
    (16, "Into Brine Cave", CH16, "SKY_BRINE_CAVE_WAY_ON", (21, 1), "d10p02", False),
    (16, "After Brine Cave", CH16, "SKY_CH16_GETOUT", (21, 2), "d10p02", False),
    (17, "The card: the news", CH17, "SKY_CH17_START", (22, 0), "d10p03", True),
    (17, "The second morning", CH17, "SKY_CH17_NIGHT", (22, 2), "d10p03", False),
    (17, "Torkoal's news", CH17, "SKY_CH17_SPRING", (22, 2), "d10p03", False),
    (17, "The morning after", CH17B, "SKY_CH17B_START", (23, 0), "d11p01", False),
    (17, "Out of the guild", CH17B, "SKY_CH17B_LEAVE", (23, 1), "d11p01", False),
    (17, "Sharpedo Bluff: the letter", CH17B, "SKY_CH17B_BLUFF", (23, 2), "d11p01", False),
    (18, "Lapras: the beach", CH18, "SKY_CH18_START", (23, 4), "d11p02", False),
    (18, "Brine Cave: the way in", CH18, "SKY_CH18_CAVE", (24, 0), "d11p03", False),
    (18, "Brine Cave: ready?", CH18, "SKY_CH18_CAVE_ON", (24, 1), "d11p03", False),
    (18, "Lower Brine Cave: go on?", CH18, "SKY_CH18_LOWER_ON", (24, 2), "d11p03", False),
    (18, "After the dungeons", CH18, "SKY_CH18_GETOUT", (24, 1), "d11p03", False),
    (19, "The Hidden Land: the farewell", CH19, "SKY_CH19_START", (24, 0), "d12p01", True),
    (19, "Out of the Hidden Land", CH19, "SKY_CH19_GETOUT", (24, 1), "d12p01", False),
    (19, "The Hidden Land: the way on", CH19, "SKY_CH19_ON", (25, 1), "d12p01", False),
    (19, "The tower entrance: the way on", CH19, "SKY_CH19_TOWER_ON", (25, 2), "d12p01", False),
    (20, "The summit: Dialga", CH20, "SKY_CH20_START", (26, 0), "d12p02", False),
    (20, "The Stoneship: the way on", CH20, "SKY_CH20_ON", (26, 2), "d12p02", False),
    (20, "The tower approach: the way on", CH20, "SKY_CH20_TOWER_ON", (26, 4), "d12p02", False),
    (20, "Out of the Temporal Tower", CH20, "SKY_CH20_GETOUT", (26, 2), "d12p02", False),
    (21, "The flight home", CH21, "SKY_CH21_START", (27, 0), "d12p04", False),
    (29, "Sky Peak: the café", PEAK, "SKY_PEAK_START", (29, 5), "d13p02", False),
    (29, "Sky Peak: the way on", PEAK, "SKY_PEAK_CLIMB", None, "d13p02", False),
    (29, "Sky Peak: the way back", PEAK, "SKY_PEAK_RETURN", None, "d13p02", False),
    (29, "Sky Peak: the gondola", PEAK, "SKY_PEAK_GONDOLA", None, "d13p02", False),
]
# the dungeons, by their debug events: (chapter, name, script id, before which list)
DUNGEONS = [
    (2, "Drenched Bluff (dungeon)", "SKY_DRENCHED_BLUFF_DEBUG_EVENT", "SKY_DRENCHED_BLUFF_CLEARED"),
    (3, "Mt. Bristle (dungeon)", "SKY_MT_BRISTLE_DEBUG_EVENT", "SKY_MT_BRISTLE_CLEARED"),
    (3, "Mt. Bristle's peak: Drowzee", "SKY_MT_BRISTLE_PEAK_DEBUG_EVENT", "SKY_MT_BRISTLE_PEAK_CLEARED"),
    (5, "Waterfall Cave (dungeon)", "SKY_WATERFALL_CAVE_DEBUG_EVENT", "SKY_WATERFALL_CAVE_CLEARED"),
    (6, "Apple Woods (dungeon)", "SKY_APPLE_WOODS_DEBUG_EVENT", "SKY_APPLE_WOODS_CLEARED"),
    (7, "Craggy Coast's camp", "SKY_COAST_CAMP_DEBUG_EVENT", "SKY_COAST_CHOICE"),
    (7, "Mt. Horn's camp", "SKY_HORN_CAMP_DEBUG_EVENT", "SKY_HORN_CHOICE"),
    (8, "Foggy Forest (dungeon)", "SKY_FOGGY_FOREST_DEBUG_EVENT", "SKY_FOGGY_FOREST_CLEARED"),
    (9, "Upper Steam Cave's rest stop", "SKY_REST_STOP_DEBUG_EVENT", "SKY_STEAM_CAVE_PEAK"),
]
LABEL_MAX = 30   # what fits the list window after the chapter (src/custom_debug_menu.c)
MAP_SCENE_FILE = {"MAP_TINY_WOODS_END": "d01p02", "MAP_TINY_WOODS_ENTRY": "d01p01"}

SUB = re.compile(r"EXECUTE_SUBSTATION\(\s*([\w-]+)\s*,\s*(\d+)\s*,\s*(\d+)\s*\)")
CALC = re.compile(r"SCENARIO_CALC\(\s*SCENARIO_MAIN\s*,\s*(\d+)\s*,\s*(\d+)\s*\)")


def map_stations() -> dict[str, str]:
    """MAP_* -> its station's scene file key (src/map_script_table.c)"""
    out = {}
    for m in re.finditer(r"\[(MAP_\w+)\] = &gGroundScript_(gs\d+)", (ROOT / "src/map_script_table.c").read_text()):
        if m.group(2) in STATION_FILE:
            out[m.group(1)] = STATION_FILE[m.group(2)]
    return out


def script_body(path: str, name: str) -> list[str]:
    """the lines of `s_script_<name>[]` (its first definition: the sky one)"""
    text = (ROOT / path).read_text(encoding="utf-8").split("\n")
    start = next(i for i, l in enumerate(text)
                 if re.match(rf"(?:UNUSED )?static const struct ScriptCommand s_script_{name}\[\] = \{{", l))
    body = []
    for l in text[start + 1:]:
        if l.startswith("};"):
            return body
        s = l.strip()
        if not s or s.startswith("#") or s.startswith("/*") or s.startswith("*") or s.startswith("DEBUGINFO"):
            continue
        body.append(l.rstrip())
    raise SystemExit(f"{name}: no end")


def scene_info(key: str, group: int) -> tuple[str | None, str | None, list[tuple[int, int]]]:
    """(EoS name, the header's note, its scenario changes in order) for a scene group"""
    lines = (ROOT / SCENES[key]).read_text(encoding="utf-8").split("\n")
    name = note = None
    for l in lines:
        m = re.match(rf"# group {group}: EoS (\w+)", l)
        if m:
            name = m.group(1)
            break
    calcs, inside = [], False
    for l in lines:
        if re.match(rf"script g{group}_", l):
            inside = True
        elif re.match(r"script |actors |objects |# group ", l):
            inside = False if not re.match(rf"script g{group}_", l) else inside
        if inside:
            m = re.match(r"\s*SCENARIO_CALC SCENARIO_MAIN (\d+) (\d+)", l)
            if m:
                calcs.append((int(m.group(1)), int(m.group(2))))
    return name, note, calcs


# set-up rows that belong to the scene after them (where the free roam after it
# starts, the dungeons it opens)
PRELUDE = re.compile(r"UPDATE_VARINT\(CALC_SET, GROUND_ENTER(?:_LINK)?,|SET_RESCUE_CONQUERED\(|CMD_UNK_AF\(")
ENTRY_LABEL = 250   # the label a scene's script jumps to in its list (no list uses it)
# the lists whose scenes after a jump back are played by jumping into the whole
# list (their scenarios checked in SCENARIO_AT); the others skip those scenes
JUMP_IN = {"SKY_CH6_ADDRESS", "SKY_CH6B_ADDRESS", "SKY_CH7_GETOUT", "SKY_CH19_GETOUT", "SKY_CH20_GETOUT"}


def labels_ok(tail: list[str]) -> bool:
    """every label the tail jumps to is in the tail"""
    defined = {int(m) for l in tail for m in re.findall(r"LABEL\((\d+)\)", l) if "JUMP_LABEL" not in l}
    used = {int(m) for l in tail for m in re.findall(r"JUMP_LABEL\((\d+)\)", l)}
    used |= {int(m) for l in tail for m in re.findall(r"/\* to label \*/\s*(\d+)", l)}
    return used <= defined


def c_string(s: str) -> str:
    return s.replace("\\", "\\\\").replace('"', '\\"')


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("out")
    ap.add_argument("--list", action="store_true", help="print the scenes")
    args = ap.parse_args()

    stations = map_stations()
    entries = []   # (chapter, label, description, scenario, script lines or None, jump id)
    scenario = None
    for chapter, title, path, name, entry, default_file, divide in LISTS:
        for dch, dname, dscript, before in DUNGEONS:
            if before == name:
                entries.append((dch, dname, f"Into the dungeon ({dscript})", None, None, dscript))
        if entry is not None:
            scenario = entry
        body = script_body(path, name)
        first = True
        seen: dict[str | None, int] = {}
        for k, line in enumerate(body):
            m = CALC.search(line)
            if m and not SUB.search(line):
                scenario = (int(m.group(1)), int(m.group(2)))
                continue
            m = SUB.search(line)
            if not m:
                continue
            map_name, group = m.group(1), int(m.group(2))
            key = MAP_SCENE_FILE.get(map_name) or stations.get(map_name, default_file)
            comment = re.search(r"/\*\s*(.*?)\s*\*/", line)
            comment = comment.group(1) if comment else ""
            if "(gs180)" in comment:
                key = "d02p01"
            eos, _, calcs = scene_info(key, group)
            desc = ""
            cm = re.match(r"(\w+)(?:\s*\([^)]*\))?\s*:?\s*(.*)", comment)
            if (key, group) in CH1_NAMES:
                eos, desc = CH1_NAMES[(key, group)]
            elif cm:
                if re.match(r"[cm]\d\d[ad]\d{4}", cm.group(1)):
                    eos = eos or cm.group(1)
                desc = cm.group(2)
            desc = re.sub(r"^/\s*\([^)]*\)\s*:?\s*", "", desc)   # "m06a0401 (7, 4) / (7, 5): ..."
            desc = re.sub(r"\s*\(gs18[01]\)", "", desc).strip(' :"')
            if eos in NAMES and (not desc or desc == title):
                desc = NAMES[eos]
            desc = desc or title
            seen[eos] = seen.get(eos, 0) + 1
            at = SCENARIO_AT.get((name, eos, seen[eos]),
                                 SCENARIO_AT.get((name, eos), SCENARIO_AT.get((name, group), scenario)))
            start = k   # the set-up rows right before the scene go with it
            while start > 0 and PRELUDE.search(body[start - 1]):
                start -= 1
            tail = body[start:]
            if not labels_ok(tail) and name in JUMP_IN:
                # a jump back before this scene (a list that branches on the
                # scenario, its branches meeting again): jump into the whole list
                tail = [f"    JUMP_LABEL({ENTRY_LABEL}),"] + body[:start] + [f"  LABEL({ENTRY_LABEL}),"] + tail
            if not labels_ok(tail):
                print(f"skipped {name} line {k}: a jump back before this scene", file=sys.stderr)
            elif first and divide:
                entries.append((chapter, f"{eos} {desc}", f"Chapter {chapter} from its start: {title}",
                                (entry[0], 0) if entry else (chapter + 1, 0), None, "EVENT_DIVIDE"))
            else:
                entries.append((CHAPTER_AT.get((name, group), chapter), f"{eos} {desc}", title, at, tail, None))
            first = False
            for c in calcs:   # the scene's own scenario changes, for the next one
                scenario = c

    out = ["/* Generated by tools/make_sky_debug_scenes.py from the story's event lists and",
           " * scene files: the debug menu's scenes (src/sky_debug_scene.c). Do not edit. */",
           ""]
    for i, (ch, label, desc, scn, tail, jump) in enumerate(entries):
        out.append(f"static const struct ScriptCommand s_script_SKY_DEBUG_SCENE_{i}[] = {{")
        out.append("    DEBUGINFO_O(0),")
        if scn is not None:
            out.append(f"    SCENARIO_CALC(SCENARIO_MAIN, {scn[0]}, {scn[1]}),")
        if tail is not None:
            out += tail
        else:
            out.append(f"    JUMP_SCRIPT({jump}),")
        out.append("};")
    out.append("")
    out.append("const struct SkyDebugScene gSkyDebugScenes[] = {")
    for i, (ch, label, desc, scn, tail, jump) in enumerate(entries):
        s = f"({scn[0]}, {scn[1]})" if scn else "-"
        short = label if len(label) <= LABEL_MAX else label[:LABEL_MAX - 3].rstrip(" ,:") + "..."
        out.append(f'    {{ {ch}, _("{c_string(short)}"), _("{c_string(label)}\\n{c_string(desc)}\\nScenario {s}"), '
                   f"s_script_SKY_DEBUG_SCENE_{i} }},")
    out.append("};")
    out.append(f"const s32 gSkyDebugSceneCount = {len(entries)};")
    Path(args.out).write_text("\n".join(out) + "\n", encoding="utf-8")
    print(f"wrote {args.out}: {len(entries)} scenes")
    if args.list:
        for ch, label, desc, scn, tail, jump in entries:
            print(f"  ch{ch} {label:44s} {scn}  [{desc}]")
    return 0


if __name__ == "__main__":
    sys.exit(main())
