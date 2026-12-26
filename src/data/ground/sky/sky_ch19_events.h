/*
 * Explorers of Sky demake, chapter 19 ("The Hidden Land"): EoS's event flow
 * from the guild's farewell (EVENT_M24_01_03) on. See
 * documentation/Features/SkyChapter19.md. Scenes: gs204
 * (events/sky/scenes/sky_d12p01_scenes.scene). In Red's slots
 * EVENT_S03E01A_L001 .. _L002 (include/sky_story.h).
 */

/* EoS EVENT_M24_01_03: the card (19) at the gate, the farewell in the guild,
 * the sea crossing past the hidden island, arrival at its shore. */
static const struct ScriptCommand s_script_SKY_CH19_START[] = {
    DEBUGINFO_O(14445),
    SCENARIO_CALC(SCENARIO_MAIN, 25, 0),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_ENTRANCE_NIGHT_CH19, 1, 0),      /* m24a0102: card 19 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT_CH19, 2, 0),           /* m24a0103 */
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_PATTERN_CH19, 3, 0),             /* m24a0104 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT_CH19, 4, 0),           /* m24a0105 */
    EXECUTE_SUBSTATION(MAP_SKY_NIGHT_SEA_CH19, 5, 0),            /* m24a0106 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT_CH19, 6, 0),           /* m24a0107 */
    EXECUTE_SUBSTATION(MAP_SKY_NIGHT_SEA_CH19, 7, 0),            /* m24a0108 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT_CH19, 8, 0),           /* m24a0109 */
    EXECUTE_SUBSTATION(MAP_SKY_SHORE_NIGHT_CH19, 9, 0),               /* m24a0110 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT_CH19, 10, 0),          /* m24a0111 */
    EXECUTE_SUBSTATION(MAP_SKY_SEA_HORIZON_CH19, 11, 0),         /* m24a0201 */
    EXECUTE_SUBSTATION(MAP_SKY_DAY_SEA_CH19, 12, 0),             /* m24a0202 */
    EXECUTE_SUBSTATION(MAP_SKY_CALM_SEA_CH19, 13, 0),            /* m24a0204 */
    EXECUTE_SUBSTATION(MAP_SKY_LAPRAS_SIDE_CH19, 14, 0),         /* m24a0205 */
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND_FAR_CH19, 15, 0),     /* m24a0206 */
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND_CLIFF_CH19, 16, 0),   /* m24a0207 */
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND, 17, 0),              /* m24a0301: ashore */
    SKY_CH3_FREE_ROAM(MAP_SKY_HIDDEN_LAND, 1),
};

/* EoS EVENT_M24_04: the way on at the Hidden Land's shore ("Ready?" then
 * into the Hidden Land from inside the scene, m24a0401; "Not yet" comes back
 * here and the free roam goes on from the scenes' places, link 1). */
static const struct ScriptCommand s_script_SKY_CH19_ON[] = {
    DEBUGINFO_O(14447),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND, 18, 0),              /* m24a0401: "Ready?" */
    SKY_CH3_FREE_ROAM(MAP_SKY_HIDDEN_LAND, 1),
};

/* EoS EVENT_M24_06 / _10: the way on at the Temporal Tower's entrance. First
 * time (scenario before (25, 4)) m24a0601 asks and goes into EoS 39; after a
 * beating in EoS 40 (scenario (25, 4)) m24a1001 goes straight back up. */
static const struct ScriptCommand s_script_SKY_CH19_TOWER_ON[] = {
    DEBUGINFO_O(14448),
    SET_PLACE_MODE(1),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 25, 3, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER, 20, 0),           /* m24a0601: into EoS 39 */
    SKY_CH3_FREE_ROAM(MAP_SKY_TEMPORAL_TOWER, 1),
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT, 27, 0),          /* m24a1001: back into EoS 40 */
    HALT,
};

/* Out of EoS 38, 39 and 40 (EoS EVENT_M24_05 / _07 / _09 beaten back, the
 * roadway's cleared returns: 38 on to the tower entrance's ground, 39 up the
 * tower (EVENT_M24_08), 40 chapter 20). m24a0501 / _0701 / _0901 are EoS's
 * beaten-back scenes; the cleared returns have no scene of their own. */
static const struct ScriptCommand s_script_SKY_CH19_GETOUT[] = {
    DEBUGINFO_O(14446),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    /* the tests' boot (DEBUG_BOOT_SCENARIO=25,3): EoS 39 cleared, the ascent */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 25, 3, /* to label */ 5),
#endif
    /* (which dungeon: DUNGEON_ENTER, or DUNGEON_ENTER_INDEX when that holds 81) */
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_FAR_OFF_SEA, /* to label */ 1),
    JUMPIF_EQUAL(DUNGEON_ENTER_INDEX, SCRIPT_DUNGEON_FAR_OFF_SEA, /* to label */ 1),
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_WESTERN_CAVE, /* to label */ 6),
    JUMPIF_EQUAL(DUNGEON_ENTER_INDEX, SCRIPT_DUNGEON_WESTERN_CAVE, /* to label */ 6),
    /* the Hidden Highland (39, on Joyous Tower) */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER, 21, 0),           /* m24a0701: beaten back */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_TEMPORAL_TOWER),
  LABEL(4),   /* Hidden Highland cleared: the ascent (EoS EVENT_M24_08) */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_JOYOUS_TOWER),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER_MID, 22, 0),       /* m24a0801 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER_UP, 23, 0),        /* m24a0802: the tower interior */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER_PEAK, 24, 0),      /* m24a0803 */
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_SUMMIT, 25, 0),          /* m24a0804: into EoS 40 */
    HALT,
  LABEL(1),   /* the Hidden Land (38); EoS keeps m24a1201 for a rescue */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 2),
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND, 19, 0),              /* m24a0501: beaten back */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_HIDDEN_LAND),
  LABEL(2),   /* Hidden Land cleared: on to the tower entrance (no scene) */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_FAR_OFF_SEA),
    SKY_CH3_FREE_ROAM(MAP_SKY_TEMPORAL_TOWER, 1),
  LABEL(6),   /* EoS 40 (Western Cave) */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 7),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER, 26, 0),           /* m24a0901: beaten back */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_TEMPORAL_TOWER),
  LABEL(7),   /* EoS 40 cleared: chapter 20 (EoS EVENT_M25_01_05 at (26, 0)) */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_WESTERN_CAVE),
    SCENARIO_CALC(SCENARIO_MAIN, 26, 0),
    JUMP_SCRIPT(SKY_CH20_START),
  LABEL(5),   /* debug boot only: (25, 3) */
    JUMP_LABEL(4),
};
