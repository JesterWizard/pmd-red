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
    SCENARIO_CALC(SCENARIO_MAIN, 24, 0),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_ENTRANCE_NIGHT, 1, 0),      /* m24a0102: card 19 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT, 2, 0),           /* m24a0103 */
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_PATTERN, 3, 0),             /* m24a0104 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT, 4, 0),           /* m24a0105 */
    EXECUTE_SUBSTATION(MAP_SKY_NIGHT_SEA_CH19, 5, 0),            /* m24a0106 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT, 6, 0),           /* m24a0107 */
    EXECUTE_SUBSTATION(MAP_SKY_NIGHT_SEA_CH19, 7, 0),            /* m24a0108 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT, 8, 0),           /* m24a0109 */
    EXECUTE_SUBSTATION(MAP_SKY_SHORE_NIGHT, 9, 0),               /* m24a0110 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_NIGHT, 10, 0),          /* m24a0111 */
    EXECUTE_SUBSTATION(MAP_SKY_SEA_HORIZON_CH19, 11, 0),         /* m24a0201 */
    EXECUTE_SUBSTATION(MAP_SKY_DAY_SEA_CH19, 12, 0),             /* m24a0202 */
    EXECUTE_SUBSTATION(MAP_SKY_CALM_SEA_CH19, 13, 0),            /* m24a0204 */
    EXECUTE_SUBSTATION(MAP_SKY_LAPRAS_SIDE_CH19, 14, 0),         /* m24a0205 */
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND_FAR_CH19, 15, 0),     /* m24a0206 */
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND_CLIFF_CH19, 16, 0),   /* m24a0207 */
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND, 17, 0),              /* m24a0301: ashore */
    HALT,
};

/* Out of the Hidden Land and the Temporal Tower (EoS EVENT_M24_04 .. _11).
 * The free roams' way-on scenes (m24a0401/0501, m24a0601/0701) are not yet
 * hooked to free roam groups; the scenes play and the script halts there. */
static const struct ScriptCommand s_script_SKY_CH19_GETOUT[] = {
    DEBUGINFO_O(14446),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_FAR_OFF_SEA, /* to label */ 1),
    /* the Temporal Tower (39) */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DAY, 29, 0),                /* m24p1101: beaten back */
    HALT,
  LABEL(4),   /* Temporal Tower cleared */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_JOYOUS_TOWER),
    EXECUTE_SUBSTATION(MAP_SKY_TEMPORAL_TOWER, 26, 0),           /* m24a0901 */
    HALT,
  LABEL(1),   /* the Hidden Land (38) */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 2),
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND, 28, 0),              /* m24a1201: beaten back */
    HALT,
  LABEL(2),   /* Hidden Land cleared */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_FAR_OFF_SEA),
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND, 18, 0),              /* m24a0401 */
    EXECUTE_SUBSTATION(MAP_SKY_HIDDEN_LAND, 19, 0),              /* m24a0501 */
    HALT,
};
