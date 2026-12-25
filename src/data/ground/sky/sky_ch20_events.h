/*
 * Explorers of Sky demake, chapter 20 ("The Last Adventure"): EoS's event
 * flow from the summit (EVENT_M25_01_05) on. See
 * documentation/Features/SkyChapter20.md. Scenes: gs205
 * (events/sky/scenes/sky_d12p02_scenes.scene). In Red's slots
 * EVENT_S06E01A_L001 .. _L002 and EVENT_S08E01A_L001 .. _L002
 * (include/sky_story.h).
 */

/* EoS EVENT_M25_01_05: Dialga at the summit, the card, the climb pictures
 * and the Rainbow Stoneship. On a return after a beating in EoS 40 the
 * first scenes (bit 8 in EoS) are skipped: SKY_CH20_FLAG_INTRO. */
static const struct ScriptCommand s_script_SKY_CH20_START[] = {
    DEBUGINFO_O(14450),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_ARRAY(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH20_FLAG_INTRO, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT_CH20, 1, 0),           /* m25a0101 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT_CH20, 2, 0),           /* m25a0201 */
    EXECUTE_SUBSTATION(MAP_SKY_DUSK_FOREST_CLEARING_CH20, 3, 0),      /* m19d0612 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT_CH20, 4, 0),           /* m25a0203 */
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH20_FLAG_INTRO, 1),
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER_PEAK_CH20, 5, 0),       /* m25a0301 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT_CH20, 6, 0),           /* m25a0302: Dialga */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT_CH20, 7, 0),           /* m25d0212 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT_CH20, 8, 0),           /* m25a0304 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT_CH20, 9, 0),           /* m25d0322 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT_CH20, 10, 0),          /* m25a0306 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER_PEAK_CH20, 11, 0),      /* m25a0401: the card */
    EXECUTE_SUBSTATION(MAP_SKY_CLOUD_SEA_CH20_1, 12, 0),         /* m25a0402 */
    EXECUTE_SUBSTATION(MAP_SKY_CLOUD_SEA_CH20_2, 13, 0),         /* m25a0404 */
    EXECUTE_SUBSTATION(MAP_SKY_TOWER_CLOUDS_CH20, 14, 0),        /* m25a0405 */
    EXECUTE_SUBSTATION(MAP_SKY_RAINBOW_STONESHIP, 15, 0),        /* m25a0501 ((26, 2)) */
    SKY_CH3_FREE_ROAM(MAP_SKY_RAINBOW_STONESHIP, 1),
};

/* EoS EVENT_M25_06: the way on at the Rainbow Stoneship ("Ready?" then
 * into the Temporal Tower from inside the scene, m25a0601). */
static const struct ScriptCommand s_script_SKY_CH20_ON[] = {
    DEBUGINFO_O(14452),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_RAINBOW_STONESHIP, 16, 0),        /* m25a0601: "Ready?" */
    SKY_CH3_FREE_ROAM(MAP_SKY_RAINBOW_STONESHIP, 1),
};

/* EoS EVENT_M25_09: the way on at the tower approach (m25a0901). */
static const struct ScriptCommand s_script_SKY_CH20_TOWER_ON[] = {
    DEBUGINFO_O(14453),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_APPROACH, 19, 0),        /* m25a0901: into EoS 42 */
    SKY_CH3_FREE_ROAM(MAP_SKY_TEMPORAL_APPROACH, 1),
};

/* Out of EoS 41, 42 and 43 (EoS EVENT_M25_07 / _10 beaten back, the
 * roadway's cleared returns: 41 to the approach (EVENT_M25_08), 42 up to
 * the pinnacle (EVENT_M25_11, on a replay EVENT_M25_12), 43 chapter 21). */
static const struct ScriptCommand s_script_SKY_CH20_GETOUT[] = {
    DEBUGINFO_O(14451),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    /* the tests' boot (DEBUG_BOOT_SCENARIO=26,3): EoS 41 cleared, the arrival */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 26, 3, /* to label */ 8),
    /* (DEBUG_BOOT_SCENARIO=26,2): beaten back out of EoS 41 */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 26, 2, /* to label */ 9),
#endif
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_BURIED_RELIC, /* to label */ 1),
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_MARVELOUS_SEA, /* to label */ 6),
    /* the Temporal Spire (42, on Northern Range) */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_APPROACH, 20, 0),        /* m25a1001: beaten back */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_TEMPORAL_APPROACH),
  LABEL(4),   /* Spire cleared: to the pinnacle */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_NORTHERN_RANGE),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 26, 5, /* to label */ 5),
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_APPROACH, 21, 0),        /* m25a1101 ((26, 6)): into EoS 43 */
    HALT,
  LABEL(5),   /* Spire cleared again */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_APPROACH, 22, 0),        /* m25a1201: into EoS 43 */
    HALT,
  LABEL(1),   /* the Temporal Tower (41, on Buried Relic) */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 2),
    EXECUTE_SUBSTATION(MAP_SKY_RAINBOW_STONESHIP, 17, 0),        /* m25a0701: beaten back */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_RAINBOW_STONESHIP),
  LABEL(2),   /* Tower cleared: the approach (EVENT_M25_08) */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_BURIED_RELIC),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 26, 3, /* to label */ 3),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_APPROACH, 18, 0),        /* m25a0801 ((26, 4)) */
  LABEL(3),
    SKY_CH3_FREE_ROAM(MAP_SKY_TEMPORAL_APPROACH, 1),
  LABEL(6),   /* the Pinnacle (43, on Marvelous Sea) */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 7),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_APPROACH, 20, 0),        /* m25a1001: beaten back */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_TEMPORAL_APPROACH),
  LABEL(7),   /* Dialga is down: chapter 21 (EoS EVENT_M26_01_08 at (27, 0)) */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MARVELOUS_SEA),
    SCENARIO_CALC(SCENARIO_MAIN, 27, 0),
    JUMP_SCRIPT(SKY_CH21_START),
  LABEL(8),   /* debug boot only: (26, 3) */
    JUMP_LABEL(2),
  LABEL(9),   /* debug boot only: (26, 2) */
    EXECUTE_SUBSTATION(MAP_SKY_RAINBOW_STONESHIP, 17, 0),        /* m25a0701: beaten back */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_RAINBOW_STONESHIP),
};
