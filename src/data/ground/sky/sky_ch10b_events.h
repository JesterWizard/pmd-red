/*
 * Explorers of Sky demake, chapter 10b (EoS's M12 scripts, the second half of
 * its chapter 10: documentation/Features/SkyChapter10b.md, "What plays"): EoS's
 * coroutines EVENT_M12_01 .. EVENT_M12_10_12 (SCRIPT/COMMON/unionall.ssb) as
 * the event scripts that run the scenes on chapter 10b's station gs191
 * (events/sky/scenes/sky_d07p01_scenes.scene), with chapter 3's and 2's
 * mornings, addresses and dinners (gs181, gs180), the guild's free roam and
 * Far Amp Plains' rest stop (gs181 group 73). In Red's slots
 * EVENT_M01E10A_L003 .. EVENT_M01E10A_L008 (include/sky_story.h). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch10_events.h. EoS EVENT_M12_01 / _03B (the address at (13, 0) /
 * (13, 2)-(13, 4)) are in SKY_CH10_ADDRESS (sky_ch10_events.h).
 *
 * gs191's groups: 1 m12a0101 (the address: Amp Plains, (13, 1)), 2 m12a0102
 * (the gate at dusk), 3 m12a0201 (Amp Plains' way in: (13, 2)), 4 m12a0301
 * (a faint), 5 m12a0302, 6 m12a0401 (the way in again), 7 m12a0501 (the rest
 * stop's way on), 8 m12a0601 (the rest stop: (13, 3)), 9 m12a0601 (Treasure
 * Town), 10 m12a0701 (a faint), 11 m12a0801 (Manectric: (13, 4)), 12
 * m12a0901 (Manectric again), 13 m12a1001 (Manectric beaten, the save), 14
 * m12a1101, 15 m12a1201 (the beach: (14, 0)), 16-19 m12d1112, m12d1212,
 * m12d1214, m12d1215 (flashbacks EoS plays later: s_script_SKY_CH10B_FLASHBACKS).
 *
 * Amp Plains is Red's Mt. Freeze (SCRIPT_DUNGEON_MT_FREEZE, DUNGEON_ENTER 15),
 * Far Amp Plains Mt. Freeze Peak (16), Amp Clearing Sky Tower (19); after any
 * of them SKY_CH10B_GETOUT_EVENT runs (src/code_80A26CC.c).
 */

/* Far Amp Plains' rest stop (gs181 group 73), from entry 1 */
#define SKY_CH10B_REST_STOP SKY_CH3_FREE_ROAM(MAP_SKY_FAR_AMP_PLAINS_CH3, 1)

/* The crossroads' "Amp Plains" (EoS ENTER_SCENARIO_DUNGEON): at (13, 1) EoS
 * EVENT_M12_02 (m12a0201: (13, 2)), later EVENT_M12_04 (m12a0401); the scenes
 * enter Amp Plains. */
static const struct ScriptCommand s_script_SKY_AMP_PLAINS_ENTER[] = {
    DEBUGINFO_O(12000),
    SET_PLACE_MODE(1),
    BGM_FADEOUT(60),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 13, 9, /* to label */ 2),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 13, 1, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_AMP_PLAINS, 3, 0),               /* m12a0201 (13, 2) */
    HALT,
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_AMP_PLAINS, 6, 0),               /* m12a0401 */
    HALT,
  LABEL(2),   /* after chapter 10b a plain run (the crossroads' list from (14, 0)) */
    CMD_UNK_AF(RESCUE_DUNGEON_MT_FREEZE, TRUE),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_MT_FREEZE),
    HALT,
};

/* The rest stop's way on (EoS enter01 -> EVENT_M12_05: m12a0501): at (13, 2)
 * EVENT_M12_06 (m12a0601 at the rest stop and in Treasure Town: (13, 3)),
 * later Far Amp Plains. */
static const struct ScriptCommand s_script_SKY_FAR_AMP_WAY_ON[] = {
    DEBUGINFO_O(12001),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_FAR_AMP_PLAINS, 7, 0),           /* m12a0501 */
    SKY_CH10B_REST_STOP,
};

/* EoS EVENT_M12_06 ("Yes" at (13, 2), from m12a0501): m12a0601 at the rest
 * stop ((13, 3)) and in Treasure Town; the scene enters Far Amp Plains. */
static const struct ScriptCommand s_script_SKY_CH10B_TOWN[] = {
    DEBUGINFO_O(12002),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_FAR_AMP_PLAINS, 8, 0),           /* m12a0601 (13, 3) */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_WEST_CH10B, 9, 0),  /* m12a0601: Treasure Town */
    SKY_CH10B_REST_STOP,
};

/* After Amp Plains, Far Amp Plains or Amp Clearing (EoS's dungeon-result
 * cases 17-19, EVENT_DIVIDE's (13, x) retries after a faint):
 *   Amp Plains cleared: Far Amp Plains' rest stop (main_EnterGround(D12P21A));
 *   Far Amp Plains cleared: at (13, 3) EVENT_M12_08 (m12a0801: Manectric,
 *     (13, 4)), at (13, 4) EVENT_M12_09 (m12a0901); else the rest stop;
 *   Amp Clearing cleared: EVENT_M12_10_12 (m12a1001, its save:
 *     SKY_CH10B_FLAG_SAVED), then SKY_CH10B_AFTER_SAVE_EVENT;
 *   fainted (or left early) in Amp Plains: EVENT_M12_03A (m12a0301, dinner,
 *     the morning); in Far Amp Plains or Amp Clearing: EVENT_M12_07
 *     (m12a0701), the rest stop.
 * Any other dungeon, or another scenario: the day ends. */
static const struct ScriptCommand s_script_SKY_CH10B_GETOUT[] = {
    DEBUGINFO_O(12003),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 13, 0, /* to label */ 9),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 13, 9, /* to label */ 9),
    SET_PLACE_MODE(1),
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(SCRIPT_DUNGEON_MT_FREEZE, /* to label */ 1),
    COND_EQUAL(SCRIPT_DUNGEON_MT_FREEZE_PEAK, /* to label */ 2),
    COND_EQUAL(SCRIPT_DUNGEON_SKY_TOWER, /* to label */ 3),
  LABEL(9),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
  LABEL(1),   /* Amp Plains */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    /* EoS EVENT_M12_03A */
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH10B, 4, 0),           /* m12a0301 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501: "Dinner's on!" (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601: dinner (gs180) */
    SKY_CH4_MORNING_ROWS,                                       /* c00a0201: the morning (gs181) */
  LABEL(4),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MT_FREEZE),
    SKY_CH10B_REST_STOP,
  LABEL(2),   /* Far Amp Plains */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 6),
  LABEL(5),   /* EoS EVENT_M12_07 */
    EXECUTE_SUBSTATION(MAP_SKY_FAR_AMP_PLAINS, 10, 0),          /* m12a0701 */
    SKY_CH10B_REST_STOP,
  LABEL(6),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 13, 3, /* to label */ 7),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 13, 4, /* to label */ 8),
    SKY_CH10B_REST_STOP,
  LABEL(7),   /* EoS EVENT_M12_08 */
    EXECUTE_SUBSTATION(MAP_SKY_AMP_CLEARING, 11, 0),            /* m12a0801 (13, 4): Manectric, into Amp Clearing */
    SKY_CH10B_REST_STOP,
  LABEL(8),   /* EoS EVENT_M12_09 */
    EXECUTE_SUBSTATION(MAP_SKY_AMP_CLEARING, 12, 0),            /* m12a0901: into Amp Clearing */
    SKY_CH10B_REST_STOP,
  LABEL(3),   /* Amp Clearing */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 10),
    JUMP_LABEL(5),
  LABEL(10),  /* EoS EVENT_M12_10_12, up to its save */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_SKY_TOWER),
    EXECUTE_SUBSTATION(MAP_SKY_AMP_CLEARING, 13, 0),            /* m12a1001: the save */
    JUMP_SCRIPT(SKY_CH10B_AFTER_SAVE_EVENT),
};

/* EoS EVENT_M12_10_12 after its save (Continue goes on here): Treasure Town
 * (m12a1101), the beach (m12a1201: (14, 0), the save); then EVENT_DIVIDE:
 * EoS's chapter 11, our chapter 11 (SKY_CH11_ARRIVAL_EVENT). */
static const struct ScriptCommand s_script_SKY_CH10B_AFTER_SAVE[] = {
    DEBUGINFO_O(12004),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH10B_FLAG_SAVED, 0),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_WEST_CH10B, 14, 0), /* m12a1101 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DAY_CH10B, 15, 0),          /* m12a1201 (14, 0) */
    SCENARIO_CALC(SCENARIO_MAIN, 14, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMP_SCRIPT(SKY_CH11_ARRIVAL_EVENT),                        /* EoS EVENT_DIVIDE: EVENT_M13_01 */
};

/* m12d1112, m12d1212, m12d1214 and m12d1215 are flashbacks EoS plays in later
 * chapters, after the demo's end; for the debug menu's Scenes
 * (tools/make_sky_debug_scenes.py). */
UNUSED static const struct ScriptCommand s_script_SKY_CH10B_FLASHBACKS[] = {
    DEBUGINFO_O(12010),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_WEST_CH10B, 16, 0), /* m12d1112 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DAY_CH10B, 17, 0),          /* m12d1212 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DAY_CH10B, 18, 0),          /* m12d1214 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DAY_CH10B, 19, 0),          /* m12d1215 */
    SKY_CH10B_REST_STOP,
};

/* make DEBUG_BOOT_EVENT=SKY_CH10B_START: chapter 10b from its morning ((13, 0),
 * the crew room; leaving it plays EoS EVENT_M12_01). With DEBUG_BOOT_SCENARIO
 * 13,2: Far Amp Plains' rest stop; 13,3 or 13,4: Far Amp Plains just cleared
 * (EVENT_M12_08 / _09 into Amp Clearing). */
static const struct ScriptCommand s_script_SKY_CH10B_START[] = {
    DEBUGINFO_O(12005),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 13, 0, /* to label */ 2),
    CMD_UNK_AF(RESCUE_DUNGEON_MT_FREEZE, TRUE),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 13, 2, /* to label */ 1),
    SKY_CH10B_REST_STOP,
  LABEL(1),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_MT_FREEZE_PEAK),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH10B_GETOUT_EVENT),
  LABEL(2),
    SKY_CH4_MORNING_ROWS,
#else
    SCENARIO_CALC(SCENARIO_MAIN, 13,  0),
    SKY_CH4_MORNING_ROWS,
#endif
};
