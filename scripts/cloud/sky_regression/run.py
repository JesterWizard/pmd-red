#!/usr/bin/env python3
"""Sky demake regression suite: build the test ROMs, play them headless, check.

Usage: scripts/cloud/sky_regression.sh [options]   (see --help)

Each test ROM is played once (build/tools/mgba_rpc) and every check on that
ROM watches the same run. Checks live in checks/*.py; see harness.py for how
to write one.
"""

import argparse
import multiprocessing
import os
import shutil
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ProcessPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import drivers  # noqa: E402
import boot  # noqa: E402
import checks  # noqa: E402,F401  (registers the checks)
from harness import (ERROR, FAIL, PASS, REGISTRY, SKIP, XFAIL, XPASS, Result, Run,  # noqa: E402
                     run_task, tree_stamp)

ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
OUT = os.path.join(ROOT, "build", "sky_tests")
# Screenshots never live in the repository's build/: keep them with the other
# run artifacts (override with PMD_RED_ARTIFACTS).
ARTIFACTS = os.environ.get("PMD_RED_ARTIFACTS", os.path.join(tempfile.gettempdir(), "pmd-red"))
SHOTS = os.path.join(ARTIFACTS, "sky_tests", "shots")
TOOL = os.path.join(ROOT, "build", "tools", "mgba_rpc")

# Every dungeon floor of the perf ROM comes from this seed, so Beach Cave B1F
# is the same floor in every run (the perf checks' limits are for this floor).
PERF_SEED = 7
# Drenched Bluff's floors come from this seed; the debug team starts at level 8
# (EoS's team reaches the bluff at about L5-8; Red's starters start at L1),
# so the walk to B6F's stairs survives.
BLUFF_SEED = 7
BLUFF_LEVEL = 8
# Mt. Bristle's floors come from this seed; the debug team starts at level 15
# (EoS's team reaches Mt. Bristle at about L10-12, with IQ and four members;
# a level-12 Red pair walks the nine floors but loses to Drowzee when the
# partner falls). The peak's lose test boots straight into the fight at level 1.
BRISTLE_SEED = 7
BRISTLE_LEVEL = 15
# Waterfall Cave's floors come from this seed; EoS's team reaches it at about L15.
WATERFALL_SEED = 7
WATERFALL_LEVEL = 15
APPLE_WOODS_LEVEL = 18   # EoS's Apple Woods is harder than Waterfall Cave (12 floors)
GROUDON_LEVEL = 45   # Steam Cave Peak: Groudon (L30, EoS's boss stats) with A-press attacks
# Chapter 2's run: the level-1 debug team faints in Drenched Bluff on this seed's floor.
CH2_SEED = 7
ROCK_PATH_SEED = 11   # seed 7's Rock Path B5F stops the stairs walker

# Test ROMs: make variables, the input driver and how many frames to play.
# "sky" (the plain build) is built last so pmd_red.gba is the normal ROM again.
ROMS = {
    # One runtime debug-boot ROM serves every DEBUG_BOOT_* run below: the
    # harness writes the event / floor / seed / level / scenario into
    # gDebugBootConfig (include/debug_boot.h) before New Game. Runs that
    # change code (DEBUG_SKY_TREASURE / DEBUG_EOS_ITEMS) get their own build.
    "debugboot": dict(vars=["DEBUG_BOOT_RUNTIME=1"], driver=drivers.story, frames=1,
                      what="the runtime debug boot (every DEBUG_BOOT_* run plays this ROM)"),
    "divide": dict(vars=["DEBUG_BOOT_EVENT=EVENT_DIVIDE"], driver=drivers.divide, frames=23000,
                   what="chapter 1 from the storm to Beach Cave B1F"),
    "objectives": dict(vars=["DEBUG_BOOT_EVENT=EVENT_DIVIDE"], driver=drivers.objectives,
                       frames=21000, what="Beach Cave B1F: the Others menu's Mission objectives with a job accepted"),
    "pit": dict(vars=["DEBUG_BOOT_EVENT=EVENT_DIVIDE", "DEBUG_BOOT_FLOOR=5"], driver=drivers.pit,
                frames=21000, what="chapter 1, then Beach Cave Pit (B5F) and the boss fight"),
    "perf": dict(vars=["DEBUG_BOOT_EVENT=EVENT_DIVIDE", f"DEBUG_BOOT_SEED={PERF_SEED}"], driver=drivers.perf,
                 frames=40000, what="Beach Cave B1F on a fixed floor: walking and dashing, CPU load measured"),
    "after": dict(vars=["DEBUG_BOOT_EVENT=EVENT_M01E01A_L003"], driver=drivers.after, frames=15000,
                  what="the scenes after the Pit (m01a0701, m01a0702), the save prompt, Continue: chapter 2's start"),
    "bluff": dict(vars=["DEBUG_BOOT_EVENT=SKY_DRENCHED_BLUFF_DEBUG_EVENT", f"DEBUG_BOOT_SEED={BLUFF_SEED}",
                        f"DEBUG_BOOT_LEVEL={BLUFF_LEVEL}"], driver=drivers.bluff, frames=42000,
                  what="Drenched Bluff (chapter 2) from B1F to B6F's stairs, the cleared scenes, chapter 3's "
                       "morning, Continue"),
    "bristle": dict(vars=["DEBUG_BOOT_EVENT=SKY_MT_BRISTLE_DEBUG_EVENT", f"DEBUG_BOOT_SEED={BRISTLE_SEED}",
                          f"DEBUG_BOOT_LEVEL={BRISTLE_LEVEL}"], driver=drivers.bristle, frames=54000,
                    what="Mt. Bristle (chapter 3) 1F to 9F's stairs, then the peak: Drowzee's cutscene and fight; "
                         "EVENT_M03_10_13 to the next morning (4, 7), Continue"),
    "peak": dict(vars=["DEBUG_BOOT_EVENT=SKY_MT_BRISTLE_PEAK_DEBUG_EVENT", f"DEBUG_BOOT_SEED={BRISTLE_SEED}"],
                 driver=drivers.peak, frames=20000,
                 what="Mt. Bristle Peak from its debug boot, a level-1 team: the fight lost; the faint path, "
                      "Continue"),
    "waterfall": dict(vars=["DEBUG_BOOT_EVENT=SKY_WATERFALL_CAVE_DEBUG_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                            f"DEBUG_BOOT_LEVEL={WATERFALL_LEVEL}"], driver=drivers.waterfall, frames=40000,
                      what="Waterfall Cave (chapter 5) B1F to B8F's stairs, the cleared event"),
    "applewoods": dict(vars=["DEBUG_BOOT_EVENT=SKY_APPLE_WOODS_DEBUG_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                             f"DEBUG_BOOT_LEVEL={APPLE_WOODS_LEVEL}"], driver=drivers.waterfall, frames=60000,
                       what="Apple Woods (chapter 6b) 1F to 12F's stairs, the cleared event"),
    "boards": dict(vars=["DEBUG_BOOT_EVENT=SKY_BOARDS_DEBUG_EVENT"], driver=drivers.boards, frames=14000,
                   what="the guild's boards: a job taken from each (the Job Bulletin Board, the Outlaw Notice Board)"),
    "jobrun": dict(vars=["DEBUG_BOOT_EVENT=SKY_BOARDS_DEBUG_EVENT"], driver=drivers.jobrun, frames=12000,
                   what="a dungeon entered with a taken job there"),
    "jobreward": dict(vars=["DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT"], driver=drivers.story, frames=5000,
                      what="back from a job run with two jobs done (an outlaw, a rescue): the rewards at the guild's B1F, "
                           "then the day's end"),
    "jobtreasure": dict(vars=["DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT", "DEBUG_SKY_TREASURE=2"],
                        driver=drivers.story, frames=5000,
                        what="the jobreward run with a Sinister Box and an Egg as the two jobs' rewards"),
    "dojo": dict(vars=["DEBUG_BOOT_EVENT=SKY_DOJO_DEBUG_EVENT"], driver=drivers.dojo, frames=16000,
                 what="Marowak Dojo's first visit at (6, 2): m00p0501, the hall's free roam, the Normal Maze's B1F "
                      "(EoS's floor) and a faint: m00p0901"),
    "ch5": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH5_START"], driver=drivers.ch5, frames=30000,
                what="chapter 5 from its card: the morning, Continue, EVENT_M05_01_02 (the vision, the world map) "
                     "to free roam at (6, 2)"),
    "ch5cave": dict(vars=["DEBUG_BOOT_EVENT=SKY_WATERFALL_CAVE_ENTER_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                          f"DEBUG_BOOT_LEVEL={WATERFALL_LEVEL}"], driver=drivers.ch5cave, frames=90000,
                    what="chapter 5's expedition: EVENT_M05_03, Waterfall Cave B1F-B8F, EVENT_M05_06_09 to "
                         "the Hot Spring's save, the night, the demo's end (7, 0)"),
    "sceneskip": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH6_START"], driver=drivers.sceneskip, frames=20000,
                 what="chapter 6's morning skipped with START"),
    "ch6": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH6_START"], driver=drivers.ch6, frames=40000,
                what="chapter 6 from its card: the morning, Continue, EVENT_M06_01 to free roam on B2F (7, 1), "
                     "up to B1F: EVENT_M06_02 (Team Skull) to free roam at (7, 2)"),
    "ch6sentry": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH6_SENTRY_START"], driver=drivers.ch6sentry, frames=60000,
                      what="chapter 6's last days: EVENT_M06_04 (sentry duty), the morning at (7, 5), "
                           "EVENT_M06_05 (Team Skull joins) to free roam at (7, 6)"),
    "ch6b": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH6B_START"], driver=drivers.ch6b, frames=40000,
                what="chapter 6b from its evening (8, 0): dinner, the night, the morning, Continue, EVENT_M07_03 "
                     "to the guild's gate (8, 1), the crossroads' Apple Woods: EVENT_M07_04 into the dungeon"),
    "ch6b_cleared": dict(vars=["DEBUG_BOOT_EVENT=SKY_APPLE_WOODS_DEBUG_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                             f"DEBUG_BOOT_LEVEL={APPLE_WOODS_LEVEL}"], driver=drivers.ch6b_cleared, frames=90000,
                       what="Apple Woods cleared: EVENT_M07_07_12 (the Perfect Apples, Wigglytuff) to (8, 3)'s "
                            "morning, EVENT_M07_13 to free roam at (8, 4)"),
    "ch7": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH7_START"], driver=drivers.ch7, frames=60000,
                what="chapter 7 from its evening (9, 0): the announcement, Grovyle, the morning, Continue, "
                     "EVENT_M08_03 to B2F (9, 1), Chatot's question, EVENT_M08_05_06 to its save, Continue: "
                     "the card, Craggy Coast"),
    "ch7coast": dict(vars=["DEBUG_BOOT_EVENT=SKY_COAST_CAMP_DEBUG_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                           f"DEBUG_BOOT_LEVEL={APPLE_WOODS_LEVEL}"], driver=drivers.ch7coast, frames=90000,
                     what="Craggy Coast's camp at (9, 2): Bidoof, the rock, the way on, Craggy Coast 1F-9F, "
                          "EVENT_M08_10 to Mt. Horn's camp, its way on into Mt. Horn"),
    "ch7paths": dict(vars=["DEBUG_BOOT_EVENT=SKY_COAST_CAMP_DEBUG_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                           f"DEBUG_BOOT_LEVEL={APPLE_WOODS_LEVEL}"], driver=drivers.ch7paths, frames=40000,
                     what="Craggy Coast's camp at (9, 2): Side Path 1F-5F, EVENT_M08_07 back to the camp (9, 3)"),
    "ch7rock": dict(vars=["DEBUG_BOOT_EVENT=SKY_HORN_CAMP_DEBUG_EVENT", f"DEBUG_BOOT_SEED={ROCK_PATH_SEED}",
                          f"DEBUG_BOOT_LEVEL={APPLE_WOODS_LEVEL}"], driver=drivers.ch7rock, frames=70000,
                    what="Mt. Horn's camp at (9, 4): Rock Path 1F-5F, EVENT_M08_11 back to the camp (9, 6)"),
    "ch8": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH8_START"], driver=drivers.ch8, frames=30000,
                what="chapter 8 from (10, 0): the card, the base camp, Chatot, the way on into Foggy Forest"),
    "ch8forest": dict(vars=["DEBUG_BOOT_EVENT=SKY_FOGGY_FOREST_DEBUG_EVENT", f"DEBUG_BOOT_SEED={ROCK_PATH_SEED}",
                            f"DEBUG_BOOT_LEVEL={APPLE_WOODS_LEVEL}"], driver=drivers.ch8forest, frames=110000,
                      what="Foggy Forest 1F-11F, EVENT_M09_06_07 to its save, Continue: m09a0701, (11, 0): chapter 9's arrival"),
    "ch8path": dict(vars=["DEBUG_BOOT_EVENT=SKY_BASE_CAMP_DEBUG_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                          f"DEBUG_BOOT_LEVEL={APPLE_WOODS_LEVEL}"], driver=drivers.ch8path, frames=40000,
                    what="the base camp at (10, 2): Forest Path 1F-5F, EVENT_M09_03 back to the camp (10, 3)"),
    "ch10": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH10_START"], driver=drivers.ch10, frames=20000,
                 what="chapter 10 from (12, 0): the card, the crew room, the address and m11a0201 to B2F (12, 1)"),
    "ch10night": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH10_DAY_END_EVENT", "DEBUG_BOOT_SCENARIO=12,1"],
                      driver=drivers.ch10night, frames=30000,
                      what="(12, 1)'s end: EVENT_M11_03 to the morning (12, 2), EVENT_M11_04 to B2F (12, 3)"),
    "ch10town": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=12,3"],
                     driver=drivers.ch10town, frames=30000,
                     what="(12, 3): the square's west exit plays EVENT_M11_05 (Dusknoir in town) to B2F (12, 4)"),
    "town7": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=7,2"],
                  driver=drivers.town, frames=20000,
                  what="Treasure Town at (7, 2) (chapter 6): the square, Kecleon Market, the green brother's shop"),
    "town13": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=13,1"],
                   driver=drivers.town, frames=20000,
                   what="Treasure Town at (13, 1) (chapter 10b): Electivire, Chansey, Xatu, the Kecleon shop"),
    "town17": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=17,0"],
                   driver=drivers.town, frames=20000,
                   what="Treasure Town at (17, 0), past the demo's end: the free roam's square, Kecleon Market, the shop"),
    "beachcave": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=7,2"],
                      driver=drivers.beachcave, frames=15000,
                      what="the beach at (7, 2): its cave mouth asks, Yes goes into Beach Cave"),
    "bluffbush": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=7,2"],
                      driver=drivers.bluffbush, frames=12000,
                      what="Sharpedo Bluff at (7, 2): the greenery over the cave's mouth stops the team, A does nothing"),
    "treasure": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=12,5", "DEBUG_SKY_TREASURE=1"],
                     driver=drivers.treasure, frames=30000,
                     what="(12, 5) with a Gorgeous Box and an Egg due to hatch: Chansey hatches it, Xatu opens the box"),
    "swap": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH11_START", "DEBUG_BOOT_SCENARIO=14,1", "DEBUG_SKY_TREASURE=1"],
                 driver=drivers.swapshop, frames=20000,
                 what="(14, 1): Croagunk's Swap Shop takes 1-star Exclusive Items and 200 Poké for a rarer one"),
    "shops": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=12,5"],
                  driver=drivers.town_shops, frames=20000,
                  what="(12, 5): Treasure Town's Electivire Link Shop, Chansey Day Care and Xatu Appraisal"),
    "ch10dusk": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH10_DAY_END_EVENT", "DEBUG_BOOT_SCENARIO=12,4"],
                     driver=drivers.ch10dusk, frames=30000,
                     what="(12, 4)'s end: EVENT_M11_06_07 (dinner with Dusknoir, the dream) to (13, 0)'s morning"),
    "ch10b": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH10B_START", "DEBUG_BOOT_SCENARIO=13,0"],
                  driver=drivers.ch10b, frames=40000,
                 what="chapter 10b from (13, 0): the address, the gate (13, 1), the crossroads' Amp Plains: "
                      "EVENT_M12_02 into the dungeon (13, 2)"),
    "ch10b_rest": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH10B_START", "DEBUG_BOOT_SCENARIO=13,2"],
                     driver=drivers.ch10b_rest, frames=30000,
                     what="Far Amp Plains' rest stop at (13, 2): the way on, EVENT_M12_06 (Treasure Town) into "
                          "Far Amp Plains (13, 3)"),
    "ch10b_clearing": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH10B_START", "DEBUG_BOOT_SCENARIO=13,3",
                               f"DEBUG_BOOT_SEED={WATERFALL_SEED}", f"DEBUG_BOOT_LEVEL={GROUDON_LEVEL}"],
                         driver=drivers.ch10b_clearing, frames=70000,
                         what="Far Amp Plains cleared (13, 3): EVENT_M12_08, the Manectric fight, m12a1001's "
                              "save, Continue: Treasure Town, the beach (14, 0), chapter 11's start"),
    "ch11gate": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH11_START", "DEBUG_BOOT_SCENARIO=14,1"],
                     driver=drivers.ch11gate, frames=30000,
                     what="(14, 1): the gate's way into the guild plays EVENT_M13_03 (the plan) to B1F (14, 2)"),
    "ch11desert": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH11_START", "DEBUG_BOOT_SCENARIO=14,2"],
                       driver=drivers.ch11desert, frames=70000,
                       what="(14, 2): the crossroads' Northern Desert: EVENT_M13_04 into the dungeon (14, 4)"),
    "ch11end": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH11_START", "DEBUG_BOOT_SCENARIO=14,5"],
                    driver=drivers.ch11end, frames=40000,
                    what="Northern Desert cleared: EVENT_M13_07 to the morning (14, 5), EVENT_M13_09 to B2F "
                         "(14, 6)"),
    "ch11quick": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH11_START", "DEBUG_BOOT_SCENARIO=14,6"],
                      driver=drivers.ch11quick, frames=60000,
                      what="(14, 6): the crossroads' Quicksand Cave: EVENT_M14_01 into the dungeon (15, 1)"),
    "ch11rest": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH11_START", "DEBUG_BOOT_SCENARIO=15,2"],
                     driver=drivers.ch11rest, frames=50000,
                     what="Quicksand Pit's rest stop (15, 2): the way on (m14a0501) into Quicksand Pit"),
    "ch11lake": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH11_START", "DEBUG_BOOT_SCENARIO=15,3",
                           f"DEBUG_BOOT_SEED={WATERFALL_SEED}", f"DEBUG_BOOT_LEVEL={GROUDON_LEVEL}"],
                     driver=drivers.ch11lake, frames=110000,
                     what="Quicksand Pit cleared (15, 2): EVENT_M14_06, the Mesprit fight, EVENT_M14_08 to its "
                          "save; Continue: chapter 12's card to B2F (15, 4)"),
    "ch12cave": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH12_START", "DEBUG_BOOT_SCENARIO=15,4"],
                     driver=drivers.ch12cave, frames=30000,
                     what="(15, 4): the crossroads' Crystal Cave: EVENT_M15_01 into the dungeon (16, 1)"),
    "ch12cave16": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH12_START", "DEBUG_BOOT_SCENARIO=16,0"],
                       driver=drivers.ch12cave, frames=30000,
                       what="(16, 0) (the day after (15, 4)'s address): the crossroads' Crystal Cave: "
                            "EVENT_M15_01 into the dungeon (16, 1), not Crystal Crossing"),
    "ch12crystals": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH12_START", "DEBUG_BOOT_SCENARIO=16,2"],
                         driver=drivers.ch12crystals, frames=40000,
                         what="the crystal room (16, 2): the hint, the crystals to blue: EVENT_M15_06 into "
                              "Crystal Crossing"),
    "ch12lake": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH12_START", "DEBUG_BOOT_SCENARIO=16,3",
                           f"DEBUG_BOOT_SEED={WATERFALL_SEED}", f"DEBUG_BOOT_LEVEL={GROUDON_LEVEL}"],
                     driver=drivers.ch12lake, frames=110000,
                     what="Crystal Crossing cleared: EVENT_M15_09, the Grovyle fight, EVENT_M15_10_12 to its "
                          "save, Continue: the guild (17, 0), chapter 13's card"),
    "ch13": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH13_START", "DEBUG_BOOT_SCENARIO=17,0"],
                 driver=drivers.ch13, frames=40000,
                 what="chapter 13's start: EVENT_M16_01 to the free roam on B2F (17, 1)"),
    "ch13cave": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH12_START", "DEBUG_BOOT_SCENARIO=17,1"],
                     driver=drivers.ch13cave, frames=30000,
                     what="(17, 1): the crossroads' Crystal Cave: EVENT_M16_02, then the crossroads"),
    "ch13night": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH13_NIGHT_EVENT", "DEBUG_BOOT_SCENARIO=17,1"],
                      driver=drivers.ch13, frames=40000,
                      what="(17, 1)'s day end to the free roam on B2F (17, 3)"),
    "ch13capture": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH13_CAPTURE_EVENT", "DEBUG_BOOT_SCENARIO=17,3"],
                        driver=drivers.ch13capture, frames=60000,
                        what="(17, 3)'s day end: Grovyle's capture, chapter 14's card (18, 0)"),
    "ch14": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH14_START", "DEBUG_BOOT_SCENARIO=18,0"],
                 driver=drivers.ch14, frames=60000,
                 what="chapter 14's start: EVENT_M17_01 to the jail, its doors, the stockade's save (18, 2), Continue"),
    "ch14way": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH14_AFTER_SAVE_EVENT", "DEBUG_BOOT_SCENARIO=18,2"],
                    driver=drivers.ch14way, frames=60000,
                    what="the way out to Chasm Cave's way in (18, 3): the rock's save, Continue, the demo's end"),
    "ch14cave": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH14_GETOUT_EVENT", "DEBUG_BOOT_SCENARIO=18,4",
                           f"DEBUG_BOOT_SEED={WATERFALL_SEED}", f"DEBUG_BOOT_LEVEL={GROUDON_LEVEL}"],
                     driver=drivers.ch14cave, frames=200000,
                     what="fainted in Chasm Cave, then on through chapter 14's dungeons and Spiritomb to m18b1301's "
                          "save; Continue: chapter 15's start"),
    "ch15": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH15_START", "DEBUG_BOOT_SCENARIO=20,0"],
                 driver=drivers.ch15, frames=90000,
                 what="chapter 15's start to Dusk Forest's way in (20, 1), the rock's save, Continue, into Dusk "
                      "Forest; cleared: Celebi, Deep Dusk Forest's way in (20, 3)"),
    "ch15faint": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH15_START", "DEBUG_BOOT_SCENARIO=20,1"],
                      driver=drivers.ch15faint, frames=30000,
                      what="fainted in Dusk Forest: EVENT_M19_05 to its way in (20, 2), the way on"),
    "ch15deep": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH15_START", "DEBUG_BOOT_SCENARIO=20,3"],
                     driver=drivers.ch15deep, frames=120000,
                     what="fainted in Deep Dusk Forest: EVENT_M19_09 (20, 4), the way on; cleared: EVENT_M19_10 "
                          "to its save (21, 0), Continue: chapter 16"),
    "ch16": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH16_START", "DEBUG_BOOT_SCENARIO=21,0"],
                 driver=drivers.ch16, frames=260000,
                 what="chapter 16's start: its saves on the way, Brine Cave's way in (21, 1), the rock's save, "
                      "into Brine Cave; cleared: m20a0901's save (22, 0), Continue: chapter 17"),
    "ch16faint": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH16_START", "DEBUG_BOOT_SCENARIO=21,2"],
                      driver=drivers.ch16faint, frames=30000,
                      what="fainted in Brine Cave: m20a0601 to its way in, the way on"),
    "ch19": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH19_START", "DEBUG_BOOT_SCENARIO=25,0"],
                 driver=drivers.ch19_start, frames=450000,
                 what="chapter 19's start: the guild farewell and the crossing to the Hidden Land"),
    "ch21": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH21_START", "DEBUG_BOOT_SCENARIO=27,0"],
                 driver=drivers.ch21_start, frames=600000,
                 what="chapter 21's ending: the flight home, the celebration, the credits, the demo end"),
    "graduation": dict(vars=["DEBUG_BOOT_EVENT=SKY_GRAD_START", "DEBUG_BOOT_SCENARIO=29,0"],
                       driver=drivers.graduation, frames=600000,
                       what="the graduation exam: Mystifying Forest, Luminous Spring, the evolution"),
    "skypeak": dict(vars=["DEBUG_BOOT_EVENT=SKY_PEAK_START", "DEBUG_BOOT_SCENARIO=29,5", "DEBUG_BOOT_SEED=7"],
                    driver=drivers.skypeak, frames=900000,
                    what="Sky Peak: the café, the village and station free roams up to the cleansed summit"),
    "icearc": dict(vars=["DEBUG_BOOT_EVENT=SKY_ICE_START", "DEBUG_BOOT_SCENARIO=29,31", "DEBUG_BOOT_SEED=7"],
                   driver=drivers.icearc, frames=900000,
                   what="the ice arc: Mr. Mime's tale, Blizzard Island, the crevices, Froslass"),
    "seaday31": dict(vars=["DEBUG_BOOT_EVENT=SKY_DAY_END_EVENT", "DEBUG_BOOT_SCENARIO=29,31"],
                    driver=drivers.seadayend(32), frames=60000, what="the day's end at (29,31)"),
    "seaday52": dict(vars=["DEBUG_BOOT_EVENT=SKY_DAY_END_EVENT", "DEBUG_BOOT_SCENARIO=29,52"],
                    driver=drivers.seadayend(53), frames=60000, what="the day's end at (29,52)"),
    "aegis": dict(vars=["DEBUG_BOOT_EVENT=SKY_AEGIS_START", "DEBUG_BOOT_SCENARIO=29,54", "DEBUG_BOOT_SEED=7"],
                  driver=drivers.aegis, frames=900000, what="the Aegis Cave arc: the three doors, the Regis, Regigigas"),
    "seaarc": dict(vars=["DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT", "DEBUG_BOOT_SCENARIO=29,40", "DEBUG_BOOT_SEED=7"],
                   driver=drivers.seaarc, frames=900000, what="the Miracle Sea arc: Sunflora, the Surrounded Sea, the Egg"),
    "seamiracle": dict(vars=["DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT", "DEBUG_BOOT_SCENARIO=29,48", "DEBUG_BOOT_SEED=7"],
                       driver=drivers.seamiracle, frames=900000,
                       what="Manaphy's illness, the Miracle Sea, its rest stop, Gyarados, the farewell"),
    "seamorn29_42": dict(vars=["DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT", "DEBUG_BOOT_SCENARIO=29,42"],
                      driver=drivers.seamornings, frames=150000, what="the arc's morning at (29,42)"),
    "seamorn29_43": dict(vars=["DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT", "DEBUG_BOOT_SCENARIO=29,43"],
                      driver=drivers.seamornings, frames=150000, what="the arc's morning at (29,43)"),
    "seamorn29_44": dict(vars=["DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT", "DEBUG_BOOT_SCENARIO=29,44"],
                      driver=drivers.seamornings, frames=150000, what="the arc's morning at (29,44)"),
    "seamorn29_45": dict(vars=["DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT", "DEBUG_BOOT_SCENARIO=29,45"],
                      driver=drivers.seamornings, frames=150000, what="the arc's morning at (29,45)"),
    "seamorn29_46": dict(vars=["DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT", "DEBUG_BOOT_SCENARIO=29,46"],
                      driver=drivers.seamornings, frames=150000, what="the arc's morning at (29,46)"),
    "seamorn29_47": dict(vars=["DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT", "DEBUG_BOOT_SCENARIO=29,47"],
                      driver=drivers.seamornings, frames=150000, what="the arc's morning at (29,47)"),
    "peakroam": dict(vars=["DEBUG_BOOT_EVENT=SKY_PEAK_START", "DEBUG_BOOT_SCENARIO=29,11"],
                     driver=drivers.peak_roam, frames=400000,
                     what="Sky Peak's village free roam: the climb question (No, then Yes), Happiny's talk, the rock"),
    "delivery": dict(vars=["DEBUG_BOOT_EVENT=SKY_PEAK_START", "DEBUG_BOOT_SCENARIO=29,11"],
                     driver=drivers.delivery_send, frames=300000,
                     what="Shaymin's Delivery Service: a Sky Gift sent to Diglett"),
    "giftreply": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=12,3"],
                      driver=drivers.delivery_reply, frames=20000,
                      what="Spinda hands over a friend's reply to a Sky Gift"),
    "peakgondola": dict(vars=["DEBUG_BOOT_EVENT=SKY_PEAK_START", "DEBUG_BOOT_SCENARIO=29,15"],
                        driver=drivers.peak_gondola, frames=300000,
                        what="Drifblim's gondola: the 2nd Station Clearing to Shaymin Village"),
    "gradfaint": dict(vars=["DEBUG_BOOT_EVENT=SKY_GRAD_GETOUT_EVENT", "DEBUG_BOOT_SCENARIO=29,3"],
                      driver=drivers.gradfaint, frames=150000,
                      what="beaten back out of Mystifying Forest: the town's scenes, the forest again"),
    "ch20": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH20_START", "DEBUG_BOOT_SCENARIO=26,0"],
                 driver=drivers.ch20_start, frames=450000,
                 what="chapter 20's start: the summit, the card, the climb to the Rainbow Stoneship"),
    "ch20tower": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH20_GETOUT_EVENT", "DEBUG_BOOT_SCENARIO=26,3"],
                      driver=drivers.ch20_tower, frames=150000,
                      what="the Temporal Tower cleared: m25a0801 to the approach's free roam"),
    "ch20faint": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH20_GETOUT_EVENT", "DEBUG_BOOT_SCENARIO=26,2"],
                      driver=drivers.ch20_faint, frames=150000,
                      what="beaten back out of the Temporal Tower: m25a0701 to the Stoneship's free roam"),
    "ch19tower": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH19_GETOUT_EVENT", "DEBUG_BOOT_SCENARIO=25,3"],
                      driver=drivers.ch19_tower, frames=300000,
                      what="the Hidden Highland cleared: the tower ascent into EoS 40 (Western Cave)"),
    "ch19faint": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH19_GETOUT_EVENT", "DEBUG_BOOT_SCENARIO=25,2"],
                      driver=drivers.ch19_faint, frames=150000,
                      what="beaten back out of the Hidden Highland: m24a0701 to the tower entrance's free roam"),
    "ch19highland": dict(vars=["DEBUG_BOOT_EVENT=EVENT_S05E01A_L001", "DEBUG_BOOT_SCENARIO=25,1",
                               "DEBUG_BOOT_LEVEL=50"],
                         driver=drivers.ch19_highland, frames=60000,
                         what="into the Hidden Highland from the tower entrance: the team's levels are kept"),
    "ch18cave": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH18_CAVE", "DEBUG_BOOT_SCENARIO=24,0"],
                     driver=drivers.ch18cave, frames=600000,
                     what="chapter 18's Brine Cave expedition: the three dungeon parts cleared, to the demo end's save"),
    "ch18faint": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH18_CAVE", "DEBUG_BOOT_SCENARIO=24,1"],
                      driver=drivers.ch18faint, frames=60000,
                      what="beaten back out of Brine Cave: the way in's free roam, the rock's save, back in"),
    "ch18lowerfaint": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH18_CAVE", "DEBUG_BOOT_SCENARIO=24,2"],
                           driver=drivers.ch18lowerfaint, frames=60000,
                           what="beaten back out of Lower Brine Cave: the stop's free roam, back in"),
    "ch18pitloss": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH18_CAVE", "DEBUG_BOOT_SCENARIO=24,3"],
                        driver=drivers.ch18pitloss, frames=120000,
                        what="beaten in Brine Cave Pit: straight back into the fight"),
    "ch17": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH17_START", "DEBUG_BOOT_SCENARIO=22,0"],
                 driver=drivers.ch17, frames=160000,
                 what="chapter 17's start: the card to the free roam on B2F (22, 2)"),
    "ch17night": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH17_NIGHT_EVENT", "DEBUG_BOOT_SCENARIO=22,2"],
                      driver=drivers.ch17night, frames=90000,
                      what="chapter 17's second morning: m21a0520, the free roam at (22, 3)"),
    "ch17spring": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH12_START", "DEBUG_BOOT_SCENARIO=22,2"],
                       driver=drivers.ch17spring, frames=160000,
                       what="Torkoal at the Hot Spring: EVENT_M21_06, then the second half's morning (23, 1)"),
    "ch17b": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH17B_START", "DEBUG_BOOT_SCENARIO=23,0"],
                  driver=drivers.ch17b, frames=200000,
                  what="chapter 17's second half: the guild, the crossroads (23, 2), Sharpedo Bluff (23, 3)"),
    "ch17beach": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH12_START", "DEBUG_BOOT_SCENARIO=23,3"],
                      driver=drivers.ch17beach, frames=250000,
                      what="the path to the beach at (23, 3): chapter 18 as far as Brine Cave"),
    "movestars": dict(vars=["DEBUG_BOOT_EVENT=SKY_DRENCHED_BLUFF_DEBUG_EVENT", f"DEBUG_BOOT_SEED={BLUFF_SEED}",
                            f"DEBUG_BOOT_LEVEL={BLUFF_LEVEL}", "DEBUG_EOS_ITEMS=1"], driver=drivers.movestars,
                      frames=9000, what="Gen 4 moves' info screens in Drenched Bluff"),
    "items": dict(vars=["DEBUG_BOOT_EVENT=SKY_DRENCHED_BLUFF_DEBUG_EVENT", f"DEBUG_BOOT_SEED={BLUFF_SEED}",
                        f"DEBUG_BOOT_LEVEL={BLUFF_LEVEL}", "DEBUG_EOS_ITEMS=1"], driver=drivers.bluff, frames=9000,
                  what="Drenched Bluff B1F-B2F with the EoS items' self-test (src/sky_eos_items.c) at each "
                       "floor's start"),
    "ch9": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH9_START"], driver=drivers.ch9, frames=30000,
                 what="chapter 9 from (11, 0): the card, Steam Cave's way in, the way on, the guild at the lake, "
                      "into Steam Cave"),
    "ch9cave": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH9_START", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                           f"DEBUG_BOOT_LEVEL={GROUDON_LEVEL}"], driver=drivers.ch9cave, frames=90000,
                     what="chapter 9 into Steam Cave and through its floors (DEC-162)"),
    "ch9rest": dict(vars=["DEBUG_BOOT_EVENT=SKY_REST_STOP_DEBUG_EVENT"], driver=drivers.ch9rest, frames=12000,
                     what="Upper Steam Cave's rest stop at (11, 4): the free roam, the way on into Upper Steam Cave"),
    "ch9peak": dict(vars=["DEBUG_BOOT_EVENT=SKY_STEAM_CAVE_PEAK_DEBUG_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                           f"DEBUG_BOOT_LEVEL={GROUDON_LEVEL}"], driver=drivers.ch9peak, frames=110000,
                     what="Upper Steam Cave cleared (11, 4): EVENT_M10_09, the Groudon fight, m10a1101's save, "
                          "Continue: Fogbound Lake, the demo's end (12, 0)"),
    "ch7horn": dict(vars=["DEBUG_BOOT_EVENT=SKY_HORN_CAMP_DEBUG_EVENT", f"DEBUG_BOOT_SEED={WATERFALL_SEED}",
                          f"DEBUG_BOOT_LEVEL={APPLE_WOODS_LEVEL}"], driver=drivers.ch7horn, frames=90000,
                    what="Mt. Horn's camp at (9, 4): the way on, Mt. Horn 1F-14F, (10, 0): chapter 8's base camp"),
    "cafe12": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=12,3"],
                   driver=drivers.cafe, frames=12000,
                   what="the crossroads at (12, 3) (chapter 10): Spinda's Café is open, Spinda talks"),
    "cafe": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT"], driver=drivers.cafe, frames=12000,
                 what="the crossroads at (8, 7): down to Spinda's Café, Spinda, back up; the list's Hot Spring"),
    "farther": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT", "DEBUG_BOOT_SCENARIO=16,4"],
                    driver=drivers.farther, frames=12000,
                    what="the crossroads' \"Farther places\": Mt. Horn as a plain run"),
    "recycle": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT"], driver=drivers.recycle, frames=20000,
                    what="Spinda's Café's Recycle Shop: a trade, a ticket, redeeming it, the draw"),
    "crossave": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT"], driver=drivers.crossave, frames=9000,
                     what="the crossroads at (8, 7): the watering hole's save, reset, Continue back by it"),
    "juice": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT"], driver=drivers.juice, frames=12000,
                  what="Spinda's Juice Bar: order a drink and watch the mixing dance"),
    "storage": dict(vars=["DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT"], driver=drivers.storage, frames=12000,
                    what="Treasure Town's Kangaskhan Storage: L+R selects and deposits the toolbox, Take's "
                         "list shows its page and SELECT sorts it"),
    "ch2": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH2_START", f"DEBUG_BOOT_SEED={CH2_SEED}"], driver=drivers.ch2,
                frames=66000, what="chapter 2 from its card to Drenched Bluff, fainting, the faint path back; Continue from both saves"),
    "ch3": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH3_START"], driver=drivers.ch3, frames=52000,
                what="chapter 3 from its card: the morning, Continue, Treasure Town, the free roam's story "
                     "triggers (the shop, the visions), Bidoof, into Mt. Bristle; quicksave and resume there"),
    "ch4": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH4_START"], driver=drivers.ch4, frames=37000,
                what="chapter 4 from its card: the morning, Continue, EVENT_M04_01 to the sentry post, "
                     "the sentry-duty mini-game, Chatot's results, the next morning (5, 5)"),
    "perfect": dict(vars=["DEBUG_BOOT_EVENT=SKY_SENTRY_DUTY_EVENT"], driver=drivers.sentry_perfect, frames=16000,
                    what="the sentry-duty mini-game answered right every round: the perfect result's scene "
                         "(confetti, the rewards)"),
    "sentry": dict(vars=["DEBUG_BOOT_EVENT=SKY_SENTRY_DUTY_EVENT"], driver=drivers.story, frames=9000,
                   what="the sentry-duty mini-game alone (Loudred's offer), mashed through"),
    "scenes": dict(vars=["DEBUG_BOOT_EVENT=SKY_CH3_START"], driver=drivers.debug_scenes, frames=70000,
                   what="the debug menu's Scenes: from chapter 3's crew room to m02a0111, m06a0501, m08a1101, "
                        "then m03a1308; "
                        "the story goes on from each"),
    "sky": dict(vars=[], driver=drivers.jukebox, frames=16000,
                what="the normal sky ROM: boot, the Sky Jukebox"),
    # more runs of the plain ROM (`rom`: they play that test ROM's build)
    "opening": dict(vars=[], rom="sky", driver=drivers.opening, frames=8400,
                    what="the plain ROM: EoS's whole opening, the title, START"),
    "gallery": dict(vars=[], rom="sky", driver=drivers.cg_gallery, frames=4000,
                    what="the plain ROM: top menu > Other > CG Gallery, two CGs, back out"),
    "skip": dict(vars=[], rom="sky", driver=drivers.opening_skip, frames=5000,
                 what="the plain ROM: START in the middle of the opening"),
}


def own_build(name):
    """Whether this run needs a test ROM of its own (rather than debugboot)."""
    spec = ROMS[name]
    if "rom" in spec:
        return False
    if name in ("debugboot", "sky"):
        return True
    return any(var.startswith(("DEBUG_SKY_TREASURE=", "DEBUG_EOS_ITEMS=")) for var in spec["vars"])


def rom_file(name):
    """The test ROM a run plays (plain builds and debugboot are shared)."""
    spec = ROMS[name]
    if "rom" in spec:
        return spec["rom"]
    return name if own_build(name) else "debugboot"

COLOURS = {PASS: "32", XPASS: "32", FAIL: "31", ERROR: "31", XFAIL: "33", SKIP: "90"}


def paint(status, use):
    return f"\033[{COLOURS[status]}m{status:<5}\033[0m" if use else f"{status:<5}"


# `--changed`: which runs a changed file can affect. A path that matches no
# rule runs everything (safe); documentation changes run nothing.
CHANGE_RULES = [
    (("src/quick_save_", "src/dungeon_serializer.c"), {"ch3"}),
    (("src/post_office_guide2.c",), {"objectives"}),
    (("src/dungeon_menu_others.c", "src/dungeon_main.c", "include/ui_style.h",
      "src/text_2.c", "src/text_3.c"),
     {"objectives", "divide"}),
    (("src/code_80958E8.c", "src/pelipper_board.c", "src/pokemon_mail", "src/wonder_mail",
      "src/mailbox.c", "src/mission_reward.c", "src/thank_you", "src/code_803B344.c",
      "src/code_803C1B4.c", "include/structs/str_wonder_mail.h", "include/code_80958E8.h",
      "include/constants/mailbox.h", "include/constants/wonder_mail.h"),
     {"objectives", "divide", "jobreward", "jobtreasure", "boards", "treasure"}),
    (("src/dungeon_", "src/run_dungeon.c", "include/structs/str_dungeon.h"),
     {"divide", "pit", "perf", "objectives", "ch3"}),
    (("scripts/cloud/sky_regression/checks/jobs.py", "scripts/cloud/sky_regression/checks/dungeon.py"),
     {"objectives", "jobreward", "divide"}),
    # Marowak Dojo (EoS mazes/tilesets/floors) and the hall scene that ends them.
    (("src/training_maze.c", "src/makuhita_dojo2.c", "include/makuhita_dojo2.h",
      "src/data/sky_dojo", "events/sky/scenes/sky_t01p05"),
     {"dojo", "ch5"}),
    # Shared sky dungeon loading (floor overrides, tilesets, script dungeon
    # table): representative dungeon runs, as for src/dungeon_* above. The
    # full suite (no --changed) remains the pre-merge gate.
    (("src/sky_story.c", "src/sky_dungeon_tileset.c", "include/sky_story.h",
      "src/code_80A26CC.c", "src/data/sky_", "tools/make_sky_dungeon_floors.py",
      "tools/convert_eos_dungeon_tileset.py"),
     {"divide", "pit", "dojo"}),
    (("src/strings.c",),
     {"divide", "objectives"}),
    (("include/constants/dungeon.h", "include/constants/script_dungeon_id.h"),
     {"divide", "pit", "dojo"}),
    # The suite's own harness: a representative smoke set (the full suite,
    # run without --changed, remains the pre-merge gate for harness changes).
    (("scripts/cloud/sky_regression.sh", "scripts/cloud/sky_regression/run.py",
      "scripts/cloud/sky_regression/harness.py", "scripts/cloud/sky_regression/game.py",
      "scripts/cloud/sky_regression/emu.py", "scripts/cloud/sky_regression/boot.py",
      "scripts/cloud/sky_regression/drivers.py", "scripts/cloud/sky_regression/probes.py"),
     {"divide", "dojo", "objectives"}),
]


def changed_paths():
    out = subprocess.run(["git", "diff", "--name-only", "HEAD"], cwd=ROOT,
                         capture_output=True, text=True).stdout
    untracked = subprocess.run(["git", "ls-files", "--others", "--exclude-standard"], cwd=ROOT,
                               capture_output=True, text=True).stdout
    ignore = ("build/", "baserom.", ".commandcode/", "documentation/")
    return [p for p in (out + untracked).splitlines()
            if p and not p.startswith(ignore) and not p.endswith((".md", ".txt"))]


def changed_checks(sel):
    paths = changed_paths()
    if not paths:
        print("  only documentation or generated files changed")
        return []
    runs, unmatched = set(), []
    for path in paths:
        hit = next((rs for prefixes, rs in CHANGE_RULES
                    if any(path == s or path.startswith(s) or s in path for s in prefixes)), None)
        if hit is None:
            unmatched.append(path)
        else:
            runs |= hit
    if unmatched:
        print("  no rule for " + ", ".join(unmatched[:4]) + ("..." if len(unmatched) > 4 else "")
              + ": running every check")
        return sel
    return [c for c in sel if c.rom in runs]


def build_rom(name, logs, jobs):
    log = os.path.join(logs, f"make_{name}.log")
    args = list(ROMS[name]["vars"])
    roms_dir = os.path.join(OUT, "roms")
    stamp_path = os.path.join(roms_dir, f"{name}.stamp")
    stamp = tree_stamp(ROOT, " ".join(args))
    if os.path.exists(os.path.join(roms_dir, f"{name}.gba")) \
            and os.path.exists(stamp_path) \
            and open(stamp_path).read().strip() == stamp:
        print(f"  {name:<12} {' '.join(args) or '(plain build)'}  cached (tree unchanged)")
        return True
    if name not in ("sky", "debugboot") and "DEBUG_BOOT_RUNTIME=1" not in args:
        # A code-changing run (treasure / items): its own build, still with
        # the runtime debug boot for the event.
        args.append("DEBUG_BOOT_RUNTIME=1")
    t0 = time.time()
    with open(log, "w") as fh:
        rc = subprocess.run(["make", f"-j{jobs}", *args], cwd=ROOT,
                            stdout=fh, stderr=subprocess.STDOUT).returncode
    if rc:
        print(f"  make {name}: FAILED (log {log})")
        print("    " + "\n    ".join(open(log).read().splitlines()[-15:]))
        return False
    d = os.path.join(OUT, "roms")
    shutil.copy(os.path.join(ROOT, "pmd_red.gba"), os.path.join(d, f"{name}.gba"))
    shutil.copy(os.path.join(ROOT, "pmd_red.elf"), os.path.join(d, f"{name}.elf"))
    with open(stamp_path, "w") as fh:
        fh.write(stamp + "\n")
    print(f"  {name:<12} {' '.join(args) or '(plain build)'}  {time.time() - t0:.0f}s")
    return True


def play(name, check_names):
    """Worker: one emulator run of ROM `name` for the named checks."""
    cs = [c for c in REGISTRY if c.name in check_names]
    spec = ROMS[name]
    rom = rom_file(name)
    boot_cfg = None if rom == "sky" else boot.parse(spec["vars"])
    run = Run(name, os.path.join(OUT, "roms", f"{rom}.gba"), os.path.join(OUT, "roms", f"{rom}.elf"),
              spec["driver"], spec["frames"], cs, SHOTS, TOOL, boot_cfg,
              states_dir=os.path.join(OUT, "states"))
    t0 = time.time()
    res = run.execute()
    return name, [(r.check.name, r.status, r.msg, r.artifacts) for r in res], run.frame, time.time() - t0


def main():
    ap = argparse.ArgumentParser(description="Sky demake regression suite (headless).")
    ap.add_argument("-k", action="append", default=[], metavar="TEXT",
                    help="only checks whose name contains TEXT (repeatable)")
    ap.add_argument("--changed", action="store_true",
                    help="only checks a changed file can affect (see CHANGE_RULES)")
    ap.add_argument("--rom", action="append", default=[], choices=list(ROMS) + ["vanilla", "tools"],
                    help="only checks on this test ROM (repeatable)")
    ap.add_argument("--no-build", action="store_true",
                    help="reuse build/sky_tests/roms (skips the vanilla check)")
    ap.add_argument("--no-vanilla", action="store_true",
                    help="skip the STORY=vanilla sha1 check (saves about a minute)")
    ap.add_argument("--list", action="store_true", help="list the checks and exit")
    ap.add_argument("-j", "--jobs", type=int, default=min(8, os.cpu_count() or 1),
                    help="emulator runs in parallel (default: up to 8)")
    args = ap.parse_args()
    colour = sys.stdout.isatty()

    sel = [c for c in REGISTRY
           if (not args.k or any(k in c.name for k in args.k))
           and (not args.rom or c.rom in args.rom)]
    if args.changed:
        sel = changed_checks(sel)
        print(f"== changed: {len(sel)} check(s)")
    if args.list:
        for c in REGISTRY:
            mark = f"  [xfail: {c.xfail}]" if c.xfail else ""
            print(f"{c.name:<28} {c.rom:<8} {c.desc}{mark}")
        return 0
    if not sel:
        print("no checks selected")
        return 0 if args.changed else 2

    t_start = time.time()
    os.makedirs(os.path.join(OUT, "roms"), exist_ok=True)
    logs = os.path.join(OUT, "logs")
    os.makedirs(logs, exist_ok=True)
    shots = SHOTS
    shutil.rmtree(shots, ignore_errors=True)
    env = dict(root=ROOT, out=OUT, logs=logs, shots=SHOTS,
               roms={n: os.path.join(OUT, "roms", f"{rom_file(n)}.gba") for n in ROMS})
    results = {}

    print("== tools: make -C scripts/cloud")
    if subprocess.run(["make", "-s", "-C", "scripts/cloud"], cwd=ROOT).returncode:
        print("could not build build/tools/mgba_rpc (needs libmgba-dev)")
        return 1

    first = [c for c in sel if c.stage == "first"]
    for c in first:
        if args.no_build or args.no_vanilla or args.changed:
            why = "--changed (vanilla sha1 is a full-run check, not the fast loop)" \
                if args.changed and not (args.no_build or args.no_vanilla) else \
                "--no-build / --no-vanilla"
            results[c.name] = Result(c, SKIP, f"skipped ({why})")
            continue
        print(f"== {c.name}: {c.desc}")
        t0 = time.time()
        results[c.name] = run_task(c, shots, env)
        print(f"  done in {time.time() - t0:.0f}s")

    needed = [n for n in ROMS if "rom" not in ROMS[n]
              and any(c.rom in ROMS and rom_file(c.rom) == n for c in sel if c.stage != "first")]
    broken = set()
    if not args.no_build and needed:
        print("== building test ROMs (logs in build/sky_tests/logs)")
        jobs = os.cpu_count() or 4
        for n in [n for n in ROMS if n in needed and n != "sky"] + ["sky"]:  # plain build last
            if not build_rom(n, logs, jobs):
                broken.add(n)
    for n in needed:
        if not os.path.exists(env["roms"][n]) and n not in broken:
            print(f"  missing {env['roms'][n]} (run without --no-build)")
            broken.add(n)

    for c in sel:
        if c.stage != "first" and c.rom in ROMS and rom_file(c.rom) in broken:
            results[c.name] = Result(c, ERROR, f"test ROM '{c.rom}' could not be built")

    tasks = [c for c in sel if c.stage != "first" and not c.is_frame_check and c.name not in results]
    runs = {}
    for c in sel:
        if c.is_frame_check and c.name not in results:
            runs.setdefault(c.rom, []).append(c.name)

    print(f"== playing {len(runs)} test ROM(s): " + ", ".join(f"{n} ({len(v)} checks)" for n, v in runs.items()))
    ctx = multiprocessing.get_context("fork")
    with ProcessPoolExecutor(max_workers=max(1, args.jobs), mp_context=ctx) as ex:
        futs = [ex.submit(play, n, names) for n, names in runs.items()]
        for c in tasks:
            results[c.name] = run_task(c, shots, env)
        for fut in futs:
            name, res, frames, secs = fut.result()
            print(f"  {name:<7} {frames} frames in {secs:.0f}s  ({ROMS[name]['what']})")
            for cname, status, msg, arts in res:
                c = next(x for x in REGISTRY if x.name == cname)
                results[cname] = Result(c, status, msg, None, arts)

    print("== results")
    counts = {}
    for c in sel:
        r = results.get(c.name) or Result(c, ERROR, "no result")
        counts[r.status] = counts.get(r.status, 0) + 1
        print(f"{paint(r.status, colour)} {c.name:<28} [{c.rom}] {c.desc}")
        print(f"      {r.msg}")
        for a in r.artifacts:
            shown = os.path.relpath(a, ROOT) if a.startswith(ROOT + os.sep) else a
            print(f"      picture: {shown}")
    took = time.time() - t_start
    order = [PASS, XPASS, XFAIL, FAIL, ERROR, SKIP]
    summary = ", ".join(f"{counts[s]} {s.lower()}" for s in order if s in counts)
    bad = counts.get(FAIL, 0) + counts.get(ERROR, 0)
    print(f"== {'FAILED' if bad else 'PASSED'}: {summary} in {took / 60:.1f} min")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
