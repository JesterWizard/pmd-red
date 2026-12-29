/*
 * Explorers of Sky demake, chapter 12 (EoS's m14a0901 on and its M15 scripts,
 * its chapter 12, "The Only Option": documentation/Features/SkyChapter12.md,
 * "What plays"): EoS's coroutines EVENT_M14_08_09 (after its save) and
 * EVENT_M15_01 .. EVENT_M15_10_12 (SCRIPT/COMMON/unionall.ssb) as the event
 * scripts that run the scenes on chapter 12's station gs193
 * (events/sky/scenes/sky_d08p01_scenes.scene), with chapter 3's dizzy spell
 * (gs181 groups 32 / 34), chapter 8's rune stone (gs188 group 17) and chapter
 * 11's flashback (gs192 group 31). In Red's slots EVENT_M02E01A_L001 .. _L003
 * and EVENT_M02E02A .. D_L001 (include/sky_story.h; Red's scenarios (18, x)
 * on, never reached in the sky build). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch11_events.h.
 *
 * gs193's groups: 1 m14a0901 (the card), 2 m15b0904 (its sector 1: the
 * vision of Crystal Lake), 3 m14a0903 (the plan), 4 m14d0812 (Mesprit's
 * words), 5 m14a0905 (the teams: (15, 4)), 6 m15a0101 (Crystal Cave's way in:
 * (16, 1)), 7 m15a0201 (a faint), 8 m15a0301 (the way in again), 9 m15a0401
 * (the crystals: (16, 2)), 10 m15a0403, 11 m15a0405, 12 m15d0452, 13
 * m15d0453 (the vision: the crystals' colours), 14 m15a0501 (the hint), 15
 * m15a0601 (all blue), 16 m15a0602 (V15P01A: the way opens), 17 m15b0603
 * (Crystal Crossing's way in), 18 m15b0701 (a faint), 19 m15b0801 (the way
 * in again), 20-28 m15b0901 .. m15b0909 (to Crystal Lake, Azelf, Grovyle), 29
 * m15b1001 (Grovyle beats the team), 30 m15b1101 (the crew room), 31
 * m15b1201 (B2F: (17, 0)), 32 the world map and the save (m15b1001's end), 33
 * the crystal room's free roam.
 *
 * Crystal Cave is Red's Stormy Sea (SCRIPT_DUNGEON_STORMY_SEA), Crystal
 * Crossing Silver Trench, Crystal Lake Pitfall Valley; after each
 * SKY_CH12_GETOUT_EVENT runs (src/code_80A26CC.c).
 */

/* The crystal room (EoS D16P31A; gs193 group 33), from entry 1 / 3 */
#define SKY_CH12_CRYSTAL_ROOM(link) SKY_CH3_FREE_ROAM(MAP_SKY_CRYSTAL_CAVE_DEPTHS, link)

/* EoS EVENT_M14_08_09 after its save (bit 8 at (15, 3): Continue goes on
 * here too): the card (m14a0901), the dizzy spell and the vision of Crystal
 * Lake (c00a0701, m15b0904's sector 1, c00a1701), the plan (m14a0903),
 * Mesprit's words (m14d0812), the teams (m14a0905: (15, 4), Crystal Cave
 * open); then the free roam on B2F (EoS ExecuteStationCommon(G01P04A, 1)). */
static const struct ScriptCommand s_script_SKY_CH12_MORNING[] = {
    DEBUGINFO_O(14000),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH11_FLAG_SAVED, 0),
    SET_PLACE_MODE(1),
    SCENARIO_CALC(SCENARIO_MAIN, 15, 3),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH12, 1, 0),           /* m14a0901: the card */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 32, 0),         /* c00a0701: the dizzy spell (gs181, black) */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_PATH_4, 2, 0),      /* m15b0904 (EoS sector 1): the vision */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 34, 0),         /* c00a1701: out of it (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH12, 3, 0),           /* m14a0903: the plan */
    EXECUTE_SUBSTATION(MAP_SKY_UNDERGROUND_LAKE_CH12, 4, 0),    /* m14d0812: Mesprit's words */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH12, 5, 0),           /* m14a0905: the teams (15, 4) */
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),                /* EoS main_SetGround(LEVEL_G01P04A) */
};

/* The crossroads' story dungeon (EoS ENTER_SCENARIO_DUNGEON, by ranges as
 * EoS's: >= (16, 2), >= (16, 1), >= (15, 4)): from (15, 4) EoS EVENT_M15_01
 * (m15a0101: (16, 1), into Crystal Cave; (16, 0), the morning after (15, 4)'s
 * address, too), at (16, 1) EVENT_M15_03 (m15a0301), from (16, 2)
 * EVENT_M15_08 (m15b0801: into Crystal Crossing). */
static const struct ScriptCommand s_script_SKY_CRYSTAL_CAVE_ENTER[] = {
    DEBUGINFO_O(14001),
    SET_PLACE_MODE(1),
    BGM_FADEOUT(60),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 16, 9, /* to label */ 4),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 16, 1, /* to label */ 3),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 16, 1, /* to label */ 2),
    JUMP_LABEL(1),
  LABEL(3),   /* EoS EVENT_M15_08 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CROSSING, 19, 0),        /* m15b0801: into Crystal Crossing */
    HALT,
  LABEL(1),   /* EoS EVENT_M15_01 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE, 6, 0),             /* m15a0101 (16, 1): into Crystal Cave */
    HALT,
  LABEL(2),   /* EoS EVENT_M15_03 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE, 8, 0),             /* m15a0301: into Crystal Cave */
    HALT,
  LABEL(4),   /* (17, x): EoS EVENT_M16_02, then the crossroads again */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_CH13, 6, 0),        /* m16a0201 */
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS, 1),
};

/* After chapter 12's dungeons (Crystal Cave, Crystal Crossing, Crystal Lake;
 * EoS EVENT_DIVIDE_SECOND's (16, x) and the cleared dungeons' list). */
static const struct ScriptCommand s_script_SKY_CH12_GETOUT[] = {
    DEBUGINFO_O(14002),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 15, 4, /* to label */ 9),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 16, 9, /* to label */ 9),
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(SCRIPT_DUNGEON_STORMY_SEA, /* to label */ 1),
    COND_EQUAL(SCRIPT_DUNGEON_SILVER_TRENCH, /* to label */ 3),
    COND_EQUAL(SCRIPT_DUNGEON_PITFALL_VALLEY, /* to label */ 5),
  LABEL(9),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
  LABEL(1),   /* Crystal Cave */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 16, 1, /* to label */ 9),   /* a job run after the story's */
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 2),
    /* EoS EVENT_M15_02: m15a0201, then the free roam on B1F */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH12, 7, 0),           /* m15a0201 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_B1F_CH3, 1),                /* EoS main_SetGround(LEVEL_G01P03A) */
  LABEL(2),   /* EoS EVENT_M15_04 */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_STORMY_SEA),
    CMD_UNK_AF(RESCUE_DUNGEON_STORMY_SEA, TRUE),                /* EoS dungeon_mode(24) = DMODE_OPEN_AND_REQUEST */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_DEPTHS, 9, 0),      /* m15a0401: the crystals (16, 2) */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 17, 0),        /* m09d0652: the rune stone (gs188) */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_DEPTHS, 10, 0),     /* m15a0403 */
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_CAVE_WAY_IN, 31, 0),   /* m14d0122 (gs192) */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_DEPTHS, 11, 0),     /* m15a0405 */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 32, 0),         /* c00a0701: the dizzy spell (gs181, black) */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_DEPTHS, 12, 0),     /* m15d0452: the vision */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 34, 0),         /* c00a1701: out of it (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_DEPTHS, 13, 0),     /* m15d0453: the crystals' colours */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH12_CRYSTAL_ROOM(1),                                   /* EoS main_SetGround(LEVEL_D16P31A) */
  LABEL(3),   /* Crystal Crossing */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 16, 3, /* to label */ 9),   /* a job run after the story's */
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    /* EoS EVENT_M15_07: m15b0701, then the free roam on B1F */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH12, 18, 0),          /* m15b0701 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_B1F_CH3, 1),                /* EoS main_SetGround(LEVEL_G01P03A) */
  LABEL(4),   /* EoS EVENT_M15_09: to Crystal Lake, Azelf, Grovyle; into Crystal Lake */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_SILVER_TRENCH),
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_PATH, 20, 0),       /* m15b0901 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_VIEW, 21, 0),       /* m15b0902 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_PATH_2, 22, 0),     /* m15b0903 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_PATH_4, 23, 0),     /* m15b0904 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_PATH_2, 24, 0),     /* m15b0905 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_PATH_4, 25, 0),     /* m15b0906 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_PATH_3, 26, 0),     /* m15b0907 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE_VIEW_2, 27, 0),     /* m15b0908 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE, 28, 0),            /* m15b0909: Grovyle; into Crystal Lake */
    HALT,
  LABEL(5),   /* Crystal Lake: won or lost, EoS EVENT_M15_10_12 */
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_STORMY_SEA),
    CMD_UNK_AF(RESCUE_DUNGEON_SILVER_TRENCH, TRUE),             /* EoS dungeon_mode(25) = DMODE_OPEN_AND_REQUEST */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_LAKE, 29, 0),            /* m15b1001: Grovyle takes the Time Gear */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_5, 32, 0),             /* m15b1001: the world map (the clouds part), the save (gs193: its level 5 map selects the station) */
    JUMP_SCRIPT(SKY_CH12_AFTER_SAVE_EVENT),
};

/* EoS EVENT_M15_06 (the crystals all blue: D16P31A enter01 - enter03): m15a0601,
 * the way opens (m15a0602, V15P01A), Crystal Crossing's way in (m15b0603:
 * Crystal Crossing open, into it). */
static const struct ScriptCommand s_script_SKY_CRYSTALS_SOLVED[] = {
    DEBUGINFO_O(14003),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_DEPTHS, 15, 0),     /* m15a0601 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_VIEW, 16, 0),       /* m15a0602 */
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CROSSING, 17, 0),        /* m15b0603: into Crystal Crossing */
    HALT,
};

/* EoS EVENT_M15_05 (the partner's talk in the crystal room): m15a0501, then
 * the room again (EoS CORO_EVENT_END_FREE). */
static const struct ScriptCommand s_script_SKY_CRYSTAL_HINT[] = {
    DEBUGINFO_O(14004),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_CRYSTAL_CAVE_DEPTHS, 14, 0),     /* m15a0501 */
    SKY_CH12_CRYSTAL_ROOM(3),
};

/* EoS EVENT_M15_10_12 after its save (bit 8 at (16, x): Continue goes on
 * here too): the crew room (m15b1101), B2F (m15b1201: (17, 0)); then EoS's
 * EVENT_DIVIDE: chapter 13 (sky_ch13_events.h). */
static const struct ScriptCommand s_script_SKY_CH12_AFTER_SAVE[] = {
    DEBUGINFO_O(14005),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH12_FLAG_SAVED, 0),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH12, 30, 0),    /* m15b1101 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH12, 31, 0),          /* m15b1201 (17, 0) */
    SCENARIO_CALC(SCENARIO_MAIN, 17, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMP_SCRIPT(SKY_CH13_START),                               /* EoS's chapter 13 */
};

/* make DEBUG_BOOT_EVENT=SKY_CH12_START: chapter 12 from its card ((15, 3),
 * after chapter 11's save). With DEBUG_BOOT_SCENARIO: 15,4 (or 16,0, the day
 * after (15, 4)'s address) the crossroads (Crystal Cave); 16,1 Crystal Cave just cleared (EVENT_M15_04); 16,2 the
 * crystal room (the colours EoS sets: green, orange, red); 16,3 Crystal
 * Crossing just cleared (EVENT_M15_09); 16,4 Crystal Lake fought
 * (EVENT_M15_10_12); 17,1 / 22,2 / 23,3 the crossroads again (chapters 13 / 17). */
static const struct ScriptCommand s_script_SKY_CH12_START[] = {
    DEBUGINFO_O(14006),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 15, 4, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 16, 0, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 17, 1, /* to label */ 1), /* chapter 13's Crystal Cave */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 22, 2, /* to label */ 1), /* chapter 17's Torkoal */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 23, 3, /* to label */ 1), /* ... and its beach path */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 16, 1, /* to label */ 2),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 16, 2, /* to label */ 3),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 16, 3, /* to label */ 4),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 16, 4, /* to label */ 5),
    JUMP_SCRIPT(SKY_CH12_MORNING_EVENT),
  LABEL(1),
    CMD_UNK_AF(RESCUE_DUNGEON_STORMY_SEA, TRUE),
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS, 1),
  LABEL(2),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_STORMY_SEA),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH12_GETOUT_EVENT),
  LABEL(3),
    UPDATE_VARINT(CALC_SET, SKY_CRYSTAL_COLOR_1, 1),
    UPDATE_VARINT(CALC_SET, SKY_CRYSTAL_COLOR_2, 3),
    UPDATE_VARINT(CALC_SET, SKY_CRYSTAL_COLOR_3, 0),
    SKY_CH12_CRYSTAL_ROOM(1),
  LABEL(4),
    SCENARIO_CALC(SCENARIO_MAIN, 16, 2),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_SILVER_TRENCH),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH12_GETOUT_EVENT),
  LABEL(5),
    SCENARIO_CALC(SCENARIO_MAIN, 16, 2),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_PITFALL_VALLEY),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH12_GETOUT_EVENT),
#else
    JUMP_SCRIPT(SKY_CH12_MORNING_EVENT),
#endif
};
