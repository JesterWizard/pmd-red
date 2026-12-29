/*
 * Explorers of Sky demake, chapter 11 (EoS's M13 scripts, its chapter 11,
 * "Grovyle the Thief": documentation/Features/SkyChapter11.md, "What plays"):
 * EoS's coroutines EVENT_M13_01 .. EVENT_M13_09 (SCRIPT/COMMON/unionall.ssb)
 * as the event scripts that run the scenes on chapter 11's station gs192
 * (events/sky/scenes/sky_d07p02_scenes.scene), with chapter 2's and 3's
 * address, dinners, night and mornings (gs180, gs181) and the guild's free
 * roam. In Red's slots EVENT_M01E04B_L000 .. _L005 (include/sky_story.h; Red's
 * own chapter of them is never reached in the sky build). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch10b_events.h. EoS EVENT_M13_05B and _09 (the address at (14, 4) /
 * (14, 5)) are in SKY_CH10_ADDRESS (sky_ch10_events.h).
 *
 * gs192's groups: 1 m13a0101 (the card, the news: (14, 1)), 2 m13a0104
 * (Treasure Town), 3 m13a0201 (EoS's crossroads at (14, 1): nothing), 4
 * m13a0301 (the meeting: (14, 2)), 5 m13a0302 (Chatot's map), 6 m13a0303 (the
 * teams), 7 m13a0401 (Northern Desert's way in: (14, 4)), 8 m13a0501 (a
 * faint), 9 m13a0502, 10 m13a0601 (the way in again), 11 m13a0701 (the
 * desert's end: (14, 5)), 12 m13a0801 (the report), 13 m13a0901, 14 m13d0712
 * (the vision), 15 m13a0903 ((14, 6)).
 *
 * Northern Desert is Red's Magma Cavern (SCRIPT_DUNGEON_MAGMA_CAVERN,
 * DUNGEON_ENTER 17); after it SKY_CH11_GETOUT_EVENT runs (src/code_80A26CC.c).
 */

/* Quicksand Pit's rest stop (EoS D15P21A; gs181 group 74), from entry 1 */
#define SKY_CH11_REST_STOP SKY_CH3_FREE_ROAM(MAP_SKY_QUICKSAND_REST_STOP_CH3, 1)

/* EoS EVENT_M13_01 ((14, 0): EVENT_DIVIDE after the beach, m12a1201): the
 * card and the news at the guild (m13a0101: (14, 1)), Treasure Town
 * (m13a0104); then the free roam in the square (EoS ExecuteStationCommon(T01P01A, 1)). */
static const struct ScriptCommand s_script_SKY_CH11_ARRIVAL[] = {
    DEBUGINFO_O(13000),
    SET_PLACE_MODE(1),
    SCENARIO_CALC(SCENARIO_MAIN, 14, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH11, 1, 0),           /* m13a0101: the card, the news (14, 1) */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_SQUARE_CH11, 2, 0), /* m13a0104 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
};

/* EoS EVENT_M13_03 (the gate's way in at (14, 1): G01P01A um1301): the
 * meeting (m13a0301: (14, 2)), Chatot's map (m13a0302), the teams (m13a0303);
 * then the free roam on B1F (EoS ExecuteStationCommon(G01P03A, 1)). */
static const struct ScriptCommand s_script_SKY_CH11_GUILD[] = {
    DEBUGINFO_O(13001),
    SET_PLACE_MODE(1),
    BGM_FADEOUT(60),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH11, 4, 0),           /* m13a0301 (14, 2) */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_2, 5, 0),              /* m13a0302: Chatot's map (EoS's level 2) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH11, 6, 0),           /* m13a0303: the teams */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_B1F_CH3, 1),
};

/* The crossroads' "Northern Desert" (EoS ENTER_SCENARIO_DUNGEON): at (14, 2) /
 * (14, 3) EoS EVENT_M13_04 (m13a0401: (14, 4)), at (14, 4) / (14, 5)
 * EVENT_M13_06 (m13a0601); the scenes enter Northern Desert. Later a plain run. */
static const struct ScriptCommand s_script_SKY_NORTHERN_DESERT_ENTER[] = {
    DEBUGINFO_O(13002),
    SET_PLACE_MODE(1),
    BGM_FADEOUT(60),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 5, /* to label */ 2),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 3, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_NORTHERN_DESERT, 7, 0),          /* m13a0401 (14, 4) */
    HALT,
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_NORTHERN_DESERT, 10, 0),         /* m13a0601 */
    HALT,
  LABEL(2),
    CMD_UNK_AF(RESCUE_DUNGEON_MAGMA_CAVERN, TRUE),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_MAGMA_CAVERN),
    HALT,
};

/* After Northern Desert (EoS's dungeon-result case 20):
 *   cleared: EoS EVENT_M13_07: the desert's end (m13a0701: (14, 5)), the
 *     report (m13a0801), dinner (c00a0501, c00a0601), the night (c00a0301),
 *     the morning (c00a0201);
 *   fainted (or left early): EoS EVENT_M13_05A (MAIN13_RETRY): m13a0501,
 *     dinner, the morning;
 * after Quicksand Cave, Quicksand Pit or Underground Lake (EoS's cases 21-23):
 *   Quicksand Cave cleared: the rest stop (D15P21A); fainted: EoS EVENT_M14_02A
 *     (m14a0201, dinner, the morning);
 *   Quicksand Pit cleared: at (15, 2) EVENT_M14_06 (m14a0601: Mesprit, (15, 3)),
 *     later EVENT_M14_07 (m14a0701), into Underground Lake;
 *   Underground Lake won: EVENT_M14_08_09 up to its save (m14a0801 .. m14a0804,
 *     the world map), chapter 11's end: the demo's end;
 *   fainted in Quicksand Pit or at the lake: EVENT_M14_04 (m14a0401), the rest stop;
 * any other dungeon, or another scenario: the day ends. */
static const struct ScriptCommand s_script_SKY_CH11_GETOUT[] = {
    DEBUGINFO_O(13003),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 14, 0, /* to label */ 9),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 15, 9, /* to label */ 9),
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(SCRIPT_DUNGEON_MAGMA_CAVERN, /* to label */ 1),
    COND_EQUAL(SCRIPT_DUNGEON_SKY_TOWER_SUMMIT, /* to label */ 3),
    COND_EQUAL(SCRIPT_DUNGEON_UPROAR_FOREST, /* to label */ 4),
    COND_EQUAL(SCRIPT_DUNGEON_HOWLING_FOREST, /* to label */ 5),
  LABEL(9),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
  LABEL(3),   /* Quicksand Cave */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 15, 3, /* to label */ 9),   /* a job run after the story's */
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 6),
    /* EoS EVENT_M14_02A (MAIN14_01YARARETA): m14a0201, the evening, the morning */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH11, 20, 0),          /* m14a0201 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601 (gs180) */
    SKY_CH4_MORNING_ROWS,                                       /* c00a0201 (gs181) */
  LABEL(6),   /* EoS main_EnterGround(LEVEL_D15P21A): the rest stop */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_SKY_TOWER),
    SKY_CH11_REST_STOP,
  LABEL(4),   /* Quicksand Pit: at (15, 2) EoS EVENT_M14_06, later _07 */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 15, 3, /* to label */ 9),   /* a job run after the story's */
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 7),
  LABEL(8),   /* EoS EVENT_M14_04 (MAIN14_02YARARETA): fainted in Quicksand Pit or at the lake */
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_REST_STOP, 23, 0),     /* m14a0401 */
    SKY_CH11_REST_STOP,
  LABEL(7),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_UPROAR_FOREST),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 15, 2, /* to label */ 10),
    EXECUTE_SUBSTATION(MAP_SKY_UNDERGROUND_LAKE, 25, 0),        /* m14a0601 (15, 3): Mesprit, into Underground Lake */
    SKY_CH11_REST_STOP,
  LABEL(10),  /* EoS EVENT_M14_07 */
    EXECUTE_SUBSTATION(MAP_SKY_UNDERGROUND_LAKE, 26, 0),        /* m14a0701: into Underground Lake */
    SKY_CH11_REST_STOP,
  LABEL(5),   /* Underground Lake: Mesprit */
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 11),
    JUMP_LABEL(8),
  LABEL(11),  /* EoS EVENT_M14_08_09, up to its save (chapter 11's end; sky_ch12_events.h goes on) */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_HOWLING_FOREST),
    EXECUTE_SUBSTATION(MAP_SKY_UNDERGROUND_LAKE, 27, 0),        /* m14a0801: Mesprit beaten */
    EXECUTE_SUBSTATION(MAP_SKY_UNDERGROUND_LAKE_VIEW, 28, 0),   /* m14a0802 */
    EXECUTE_SUBSTATION(MAP_SKY_UNDERGROUND_LAKE_VIEW_2, 29, 0), /* m14a0803 */
    EXECUTE_SUBSTATION(MAP_SKY_UNDERGROUND_LAKE, 30, 0),        /* m14a0804: out of the lake */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_3, 33, 0),             /* m14a0804: the world map (the clouds lift), the save */
    JUMP_SCRIPT(SKY_CH12_MORNING_EVENT),                        /* after EoS's compulsory save 12: its chapter 12 */
  LABEL(1),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 5, /* to label */ 9),   /* a job run after the story's */
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 2),
    /* EoS EVENT_M13_05A */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH11, 8, 0),           /* m13a0501 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501: "Dinner's on!" (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601: dinner (gs180) */
    SKY_CH4_MORNING_ROWS,                                       /* c00a0201: the morning (gs181) */
  LABEL(2),   /* EoS EVENT_M13_07 */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MAGMA_CAVERN),
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_CAVE_WAY_IN, 11, 0),   /* m13a0701 (14, 5): the desert's end */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_2, 32, 0),             /* m13a0701: the world map (the clouds part) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH11, 12, 0),          /* m13a0801: the report */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT, 24, 0),   /* c00a0301: the night (gs180) */
    SKY_CH4_MORNING_ROWS,                                       /* c00a0201: the morning (gs181) */
};

/* EoS EVENT_M13_09 (leaving the crew room at (14, 5): G01P07A enter01): the
 * plan (m13a0901), the vision (m13d0712), the hero's idea (m13a0903:
 * (14, 6)); then the free roam on B2F (the crossroads' Quicksand Cave next). */
static const struct ScriptCommand s_script_SKY_CH11_VISION[] = {
    DEBUGINFO_O(13004),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_ADDRESS, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_MORNING, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH11, 13, 0),          /* m13a0901 */
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_CAVE_WAY_IN, 14, 0),   /* m13d0712: the vision */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH11, 15, 0),          /* m13a0903 (14, 6) */
    SCENARIO_CALC(SCENARIO_MAIN, 14, 6),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),                /* EoS main_SetGround(LEVEL_G01P04A) */
};

/* The crossroads' "Quicksand Cave" (EoS ENTER_SCENARIO_DUNGEON, "Would you like
 * to go to Quicksand Cave?"): at (14, 6) EoS EVENT_M14_01 (m14a0101: (15, 1);
 * m05d0334, the waterfall's vision again; m14a0112; m14a0103: the quicksand,
 * into Quicksand Cave), from (15, 1) EVENT_M14_03 (m14a0301; EoS's ranges); from (15, 4) a plain run. */
static const struct ScriptCommand s_script_SKY_QUICKSAND_CAVE_ENTER[] = {
    DEBUGINFO_O(13006),
    SET_PLACE_MODE(1),
    BGM_FADEOUT(60),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 15, 3, /* to label */ 3),   /* from (15, 4) not the story dungeon */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 15, 0, /* to label */ 2),   /* EoS: >= (15, 1) */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 5, /* to label */ 1),   /* EoS: >= (14, 6) */
  LABEL(3),
    CMD_UNK_AF(RESCUE_DUNGEON_SKY_TOWER, TRUE),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_SKY_TOWER_SUMMIT),
    HALT,
  LABEL(1),   /* EoS EVENT_M14_01 */
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_CAVE_WAY_IN, 16, 0),   /* m14a0101 (15, 1) */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CH11, 17, 0),          /* m05d0334: the waterfall's vision */
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_CAVE_WAY_IN, 18, 0),   /* m14a0112 */
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_CAVE, 19, 0),          /* m14a0103: into Quicksand Cave */
    HALT,
  LABEL(2),   /* EoS EVENT_M14_03 */
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_CAVE_WAY_IN, 22, 0),   /* m14a0301: into Quicksand Cave */
    HALT,
};

/* The rest stop's way on (EoS D15P21A enter01 -> EVENT_M14_05: m14a0501, "Yes":
 * (15, 2) the first time, into Quicksand Pit); "No": the rest stop. */
static const struct ScriptCommand s_script_SKY_QUICKSAND_WAY_ON[] = {
    DEBUGINFO_O(13007),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_QUICKSAND_REST_STOP, 24, 0),     /* m14a0501 */
    SKY_CH11_REST_STOP,
};

/* make DEBUG_BOOT_EVENT=SKY_CH11_START: chapter 11 from (14, 0) (EVENT_M13_01).
 * With DEBUG_BOOT_SCENARIO: 14,1 the gate (its way in plays EVENT_M13_03);
 * 14,2 / 14,4 / 14,6 the crossroads (its list's Northern Desert / Quicksand
 * Cave); 14,5 Northern Desert just cleared (EVENT_M13_07); 15,2 Quicksand
 * Pit's rest stop; 15,3 Quicksand Pit just cleared at (15, 2) (EVENT_M14_06:
 * Mesprit). */
static const struct ScriptCommand s_script_SKY_CH11_START[] = {
    DEBUGINFO_O(13005),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 15, 3, /* to label */ 4),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 15, 2, /* to label */ 3),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 14, 5, /* to label */ 2),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 1, /* to label */ 1),
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_ENTRANCE_DAY, 1),
  LABEL(1),
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS, 1),
  LABEL(2),
    SCENARIO_CALC(SCENARIO_MAIN, 14, 4),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_MAGMA_CAVERN),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH11_GETOUT_EVENT),
  LABEL(3),
    CMD_UNK_AF(RESCUE_DUNGEON_SKY_TOWER, TRUE),
    SKY_CH11_REST_STOP,
  LABEL(4),
    SCENARIO_CALC(SCENARIO_MAIN, 15, 2),
    CMD_UNK_AF(RESCUE_DUNGEON_SKY_TOWER, TRUE),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_UPROAR_FOREST),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH11_GETOUT_EVENT),
#else
    JUMP_SCRIPT(SKY_CH11_ARRIVAL_EVENT),
#endif
};
