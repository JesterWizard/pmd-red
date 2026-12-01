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
 * any other dungeon, or another scenario: the day ends. */
static const struct ScriptCommand s_script_SKY_CH11_GETOUT[] = {
    DEBUGINFO_O(13003),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 14, 0, /* to label */ 9),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 5, /* to label */ 9),
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(SCRIPT_DUNGEON_MAGMA_CAVERN, /* to label */ 1),
  LABEL(9),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
  LABEL(1),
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
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_2, 16, 0),             /* m13a0701: the world map (the clouds part) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH11, 12, 0),          /* m13a0801: the report */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT, 24, 0),   /* c00a0301: the night (gs180) */
    SKY_CH4_MORNING_ROWS,                                       /* c00a0201: the morning (gs181) */
};

/* EoS EVENT_M13_09 (leaving the crew room at (14, 5): G01P07A enter01): the
 * plan (m13a0901), the vision (m13d0712), the hero's idea (m13a0903:
 * (14, 6)); then the demo's end (EoS: the free roam on B2F, and its
 * chapter 12 from the crossroads). */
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
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_CH11_START: chapter 11 from (14, 0) (EVENT_M13_01).
 * With DEBUG_BOOT_SCENARIO: 14,1 the gate (its way in plays EVENT_M13_03);
 * 14,2 or 14,4 the crossroads (its list's Northern Desert); 14,5 Northern
 * Desert just cleared (EVENT_M13_07). */
static const struct ScriptCommand s_script_SKY_CH11_START[] = {
    DEBUGINFO_O(13005),
#ifdef DEBUG_BOOT_SCENARIO
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 4, /* to label */ 2),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 1, /* to label */ 1),
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_ENTRANCE_DAY, 1),
  LABEL(1),
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS, 1),
  LABEL(2),
    SCENARIO_CALC(SCENARIO_MAIN, 14, 4),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_MAGMA_CAVERN),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH11_GETOUT_EVENT),
#else
    JUMP_SCRIPT(SKY_CH11_ARRIVAL_EVENT),
#endif
};
