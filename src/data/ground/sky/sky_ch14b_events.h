/*
 * Explorers of Sky demake, chapter 14 after Chasm Cave's way in (EoS's
 * m17a0701 and its M18 scripts: documentation/Features/SkyChapter14.md): EoS's
 * EVENT_M17_07 and EVENT_M18_01 .. EVENT_M18_13_14 (up to m18b1301), on
 * stations gs196 (events/sky/scenes/sky_d09p02_scenes.scene) and gs198
 * (sky_d10p01_scenes.scene). In Red's slots EVENT_S01E02A_L001 / _L002
 * (include/sky_story.h). Included by src/data/ground/ground_event_data.h in its
 * sky-only block, after sky_ch14_events.h.
 *
 * gs198's groups: 1 m18a0101 (19, 1), 2 the way up to Dark Hill (free roam), 3
 * m18a0301 (a faint), 4 m18a0401 (19, 2), 5 m18b0501, 6 the Sealed Ruin's way
 * in (free roam), 7 m18b0701, 8 the hall (free roam), 9 m18b0901 (19, 3), 10
 * m18b0902, 11 m18b1002, 12 m18b1101 (19, 4), 13 m18b1201, 14 m18b1301 (the
 * save).
 */

/* After Chasm Cave (27), Dark Hill (28), the Sealed Ruin (29), its pit (30)
 * and Spiritomb's floor (31) (src/code_80A26CC.c). A finished save from the
 * demo's old end at Chasm Cave's way in goes back there (src/ground_main.c). */
static const struct ScriptCommand s_script_SKY_CH14_GETOUT[] = {
    DEBUGINFO_O(14210),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_ARRAY(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_DONE, /* to label */ 9),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    /* the tests' boots (DEBUG_BOOT_SCENARIO): out of a dungeon */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 18, 3, /* to label */ 100),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 18, 4, /* to label */ 101),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 19, 1, /* to label */ 102),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 19, 2, /* to label */ 103),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 19, 3, /* to label */ 104),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 19, 4, /* to label */ 105),
    JUMP_LABEL(8),
  LABEL(100),   /* Chasm Cave cleared */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_FIERY_FIELD),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_LABEL(8),
  LABEL(101),   /* fainted in Chasm Cave */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_FIERY_FIELD),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_LOST),
    JUMP_LABEL(8),
  LABEL(102),   /* Dark Hill cleared */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_NORTHWIND_FIELD),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_LABEL(8),
  LABEL(103),   /* the Sealed Ruin cleared */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_SOLAR_CAVE),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_LABEL(8),
  LABEL(104),   /* its pit cleared */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_LIGHTNING_FIELD),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_LABEL(8),
  LABEL(105),   /* Spiritomb beaten */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_DARKNIGHT_RELIC),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_LABEL(8),
  LABEL(8),
#endif
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(SCRIPT_DUNGEON_NORTHWIND_FIELD, /* to label */ 2),
    COND_EQUAL(SCRIPT_DUNGEON_SOLAR_CAVE, /* to label */ 3),
    COND_EQUAL(SCRIPT_DUNGEON_LIGHTNING_FIELD, /* to label */ 4),
    COND_EQUAL(SCRIPT_DUNGEON_DARKNIGHT_RELIC, /* to label */ 5),
    /* Chasm Cave */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_CHASM_CAVE_WAY_IN, 15, 0),       /* m17a0701 (18, 4) */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_CHASM_CAVE_WAY_IN),
  LABEL(1),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_FIERY_FIELD),
    SCENARIO_CALC(SCENARIO_MAIN, 19, 0),
    EXECUTE_SUBSTATION(MAP_SKY_DARK_HILL_WAY_IN, 1, 0),         /* m18a0101 (19, 1) */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_DARK_HILL_WAY_IN),
  LABEL(2),   /* Dark Hill */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 20),
    EXECUTE_SUBSTATION(MAP_SKY_DARK_HILL_WAY_IN, 3, 0),         /* m18a0301 */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_DARK_HILL_WAY_IN),
  LABEL(20),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_NORTHWIND_FIELD),
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_CAPTIVES, 4, 0),          /* m18a0401 (19, 2) */
    EXECUTE_SUBSTATION(MAP_SKY_SEALED_RUIN_WAY_IN, 5, 0),       /* m18b0501 */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_SEALED_RUIN_WAY_IN),
  LABEL(3),   /* the Sealed Ruin */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 30),
    EXECUTE_SUBSTATION(MAP_SKY_SEALED_RUIN_WAY_IN, 7, 0),       /* m18b0701 */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_SEALED_RUIN_WAY_IN),
  LABEL(30),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_SOLAR_CAVE),
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM(MAP_SKY_SEALED_RUIN_HALL, 1),             /* EoS main_EnterGround(LEVEL_D21P21A) */
  LABEL(4),   /* the Sealed Ruin's pit */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 40),
    JUMP_LABEL(50),
  LABEL(40),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 19, 4, /* to label */ 41),
    EXECUTE_SUBSTATION(MAP_SKY_SEALED_RUIN_PIT, 12, 0),         /* m18b1101 (19, 4): into Spiritomb's floor */
    HALT,
  LABEL(41),
    EXECUTE_SUBSTATION(MAP_SKY_SEALED_RUIN_PIT, 13, 0),         /* m18b1201: again */
    HALT,
  LABEL(5),   /* Spiritomb */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 51),
  LABEL(50),   /* EoS EVENT_M18_10 */
    EXECUTE_SUBSTATION(MAP_SKY_SEALED_RUIN_HALL, 11, 0),        /* m18b1002 */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_SEALED_RUIN_HALL),
  LABEL(51),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_LIGHTNING_FIELD),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_DARKNIGHT_RELIC),
    EXECUTE_SUBSTATION(MAP_SKY_SEALED_RUIN_PIT, 14, 0),         /* m18b1301: the save */
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
  LABEL(9),   /* a finished save from the old demo end, (18, 3) */
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_DONE, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_CHASM_CAVE_WAY_IN, 1),
};

/* The Sealed Ruin's hall, "Yes" (EoS m18b0801): the first time EVENT_M18_09
 * (Spiritomb's ruin), then into the pit. */
static const struct ScriptCommand s_script_SKY_SEALED_HALL_WAY_ON[] = {
    DEBUGINFO_O(14211),
    SET_PLACE_MODE(1),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 19, 3, /* to label */ 1),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_LIGHTNING_FIELD),
    HALT,
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_SEALED_RUIN_HALL, 9, 0),         /* m18b0901 (19, 3) */
    EXECUTE_SUBSTATION(MAP_SKY_SEALED_RUIN_PIT, 10, 0),         /* m18b0902: into the pit */
    HALT,
};
