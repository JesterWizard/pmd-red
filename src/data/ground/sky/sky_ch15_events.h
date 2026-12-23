/*
 * Explorers of Sky demake, chapter 15 (EoS's m18b1401 and M19 scripts, its
 * chapter 15, "The Secret of the Planet's Paralysis":
 * documentation/Features/SkyChapter15.md): EoS's coroutines EVENT_M18_13_14
 * (its second half) and EVENT_M19_01_02 .. EVENT_M19_10
 * (SCRIPT/COMMON/unionall.ssb) as the event scripts that run the scenes on
 * chapter 15's station gs197 (events/sky/scenes/sky_d09p03_scenes.scene).
 * In Red's slots EVENT_S00E01A_L001 / _L002, EVENT_S01E01A_L002 / _L003 and
 * EVENT_S01E01B_L001 (include/sky_story.h). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch14_events.h.
 *
 * gs197's groups: 1 m18b1401 (the card, the hideout: (20, 0)), 2 m19a0101
 * (the paralyzed cliffs: (20, 1)), 3 m19a0102 (Primal Dialga and Dusknoir),
 * 4 m19a0201 (Dusk Forest's way in), 5 m19a0301's "Yes" from (20, 2), 6
 * m19a0401, 7 m19a0403 (into Dusk Forest), 8 m19a0501 (after fainting there),
 * 9 m19a0601 (Celebi), 10 m19b0701 (Deep Dusk Forest's way in: (20, 3)), 11
 * m19b0801's "Yes" (into Deep Dusk Forest), 12 m19b0901 (after fainting
 * there: (20, 4)), 13 - 15 m19b1001 (14 its top screen's pictures), 16
 * m19b1007, 17 its pictures, 18 m19b1008, 19 m19b1009, 20 m19b1014 ((21, 0),
 * the save), 21 and 22 the two ways in's free roams.
 */

/* EoS EVENT_M18_13_14's second half and EVENT_M19_01_02: chapter 14's
 * m18b1301 (sky_ch14b_events.h) comes here. */
static const struct ScriptCommand s_script_SKY_CH15_START[] = {
    DEBUGINFO_O(14300),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    /* the tests' boots (DEBUG_BOOT_SCENARIO): out of a dungeon */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 20, 1, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 20, 2, /* to label */ 2),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 20, 3, /* to label */ 3),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 20, 4, /* to label */ 4),
    JUMP_LABEL(0),
  LABEL(1),   /* fainted in Dusk Forest */
    SCENARIO_CALC(SCENARIO_MAIN, 20, 2),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_SOUTHERN_CAVERN),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_LOST),
    JUMP_SCRIPT(SKY_CH15_GETOUT_EVENT),
  LABEL(2),   /* Dusk Forest cleared */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_SOUTHERN_CAVERN),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH15_GETOUT_EVENT),
  LABEL(3),   /* fainted in Deep Dusk Forest */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_WYVERN_HILL),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_LOST),
    JUMP_SCRIPT(SKY_CH15_GETOUT_EVENT),
  LABEL(4),   /* Deep Dusk Forest cleared */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_WYVERN_HILL),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH15_GETOUT_EVENT),
  LABEL(0),
#endif
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_DONE, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH14_FLAG_SAVED, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_ROAM, 0),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_HIDEOUT, 1, 0),           /* m18b1401: the card (20, 0) */
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_CLIFFS_CH15, 2, 0),       /* m19a0101 (20, 1) */
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_THRONE_CH15, 3, 0),       /* m19a0102 */
    EXECUTE_SUBSTATION(MAP_SKY_DUSK_FOREST_WAY_IN, 4, 0),       /* m19a0201 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_DUSK_FOREST_WAY_IN),         /* EoS main_SetGround(LEVEL_D22P11A) */
};

/* Dusk Forest's way on, "Yes" (EoS EVENT_M19_03: m19a0301): the first time
 * ((20, 1)) EVENT_M19_04, then straight on; both go into Dusk Forest. */
static const struct ScriptCommand s_script_SKY_DUSK_FOREST_WAY_ON[] = {
    DEBUGINFO_O(14301),
    SET_PLACE_MODE(1),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 20, 2, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_DUSK_FOREST_WAY_IN, 5, 0),       /* m19a0301 */
    HALT,
  LABEL(1),   /* EoS EVENT_M19_04 */
    SCENARIO_CALC(SCENARIO_MAIN, 20, 2),
    EXECUTE_SUBSTATION(MAP_SKY_DUSK_FOREST_WAY_IN, 6, 0),       /* m19a0401 */
    EXECUTE_SUBSTATION(MAP_SKY_BASE_CAMP, 16, 0),               /* m09d0112: the base camp, remembered (gs188) */
    EXECUTE_SUBSTATION(MAP_SKY_DUSK_FOREST_WAY_IN, 7, 0),       /* m19a0403 */
    HALT,
};

/* Deep Dusk Forest's way on, "Yes" (EoS EVENT_M19_08: m19b0801). */
static const struct ScriptCommand s_script_SKY_DEEP_DUSK_FOREST_WAY_ON[] = {
    DEBUGINFO_O(14302),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_DEEP_DUSK_FOREST_WAY_IN, 11, 0), /* m19b0801 */
    HALT,
};

/* After Dusk Forest and Deep Dusk Forest (src/code_80A26CC.c; EoS's
 * EVENT_DIVIDE's (20, x) and the cleared dungeons' list). */
static const struct ScriptCommand s_script_SKY_CH15_GETOUT[] = {
    DEBUGINFO_O(14303),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(SCRIPT_DUNGEON_WYVERN_HILL, /* to label */ 3),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 2),
    /* EoS EVENT_M19_05 */
    EXECUTE_SUBSTATION(MAP_SKY_DUSK_FOREST_WAY_IN, 8, 0),       /* m19a0501 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_DUSK_FOREST_WAY_IN),
  LABEL(2),   /* EoS EVENT_M19_06_07 */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_SOUTHERN_CAVERN),
    EXECUTE_SUBSTATION(MAP_SKY_DUSK_FOREST_CLEARING, 9, 0),     /* m19a0601: Celebi */
    EXECUTE_SUBSTATION(MAP_SKY_DEEP_DUSK_FOREST_WAY_IN, 10, 0), /* m19b0701 (20, 3) */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_DEEP_DUSK_FOREST_WAY_IN),    /* EoS main_SetGround(LEVEL_D23P11A) */
  LABEL(3),   /* Deep Dusk Forest */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    /* EoS EVENT_M19_09 */
    EXECUTE_SUBSTATION(MAP_SKY_DEEP_DUSK_FOREST_WAY_IN, 12, 0), /* m19b0901 (20, 4) */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_DEEP_DUSK_FOREST_WAY_IN),
  LABEL(4),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_WYVERN_HILL),
    JUMP_SCRIPT(SKY_CH15_PASSAGE_EVENT),
};

/* EoS EVENT_M19_10: the Passage of Time. The remembered scenes are earlier
 * chapters' (gs190, gs191; EoS's empty m19b1005, m19b1006, m19d1053, m19d1055
 * and m19d1063 between them are left out). After m19b1014's save at (21, 0)
 * EoS's chapter 16 follows: the demo's end. */
static const struct ScriptCommand s_script_SKY_CH15_PASSAGE[] = {
    DEBUGINFO_O(14304),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_PASSAGE_OF_TIME, 13, 0),         /* m19b1001 */
    EXECUTE_SUBSTATION(MAP_SKY_DIALGA_EYES, 14, 0),             /* its top screen: Primal Dialga */
    EXECUTE_SUBSTATION(MAP_SKY_PASSAGE_OF_TIME, 15, 0),         /* its rest */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_WEST_CH10, 15, 0), /* m11d0512 (gs190) */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_WEST_CH10B, 16, 0), /* m12d1112 (gs191) */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DAY_CH10B, 17, 0),         /* m12d1212 (gs191) */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DAY_CH10B, 18, 0),         /* m12d1214 (gs191) */
    EXECUTE_SUBSTATION(MAP_SKY_PASSAGE_OF_TIME, 16, 0),         /* m19b1007 */
    EXECUTE_SUBSTATION(MAP_SKY_DIALGA_BLAST, 17, 0),            /* its top screen: Dialga's blast */
    EXECUTE_SUBSTATION(MAP_SKY_TIME_BREAKS, 18, 0),             /* m19b1008 */
    EXECUTE_SUBSTATION(MAP_SKY_PASSAGE_OF_TIME, 19, 0),         /* m19b1009 */
    EXECUTE_SUBSTATION(MAP_SKY_CAPTURE_VIEW_CH15, 20, 0),       /* m19b1014 (21, 0): the save */
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};
