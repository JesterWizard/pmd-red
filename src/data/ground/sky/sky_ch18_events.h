/*
 * Explorers of Sky demake, chapter 18 ("Lapras"): EoS's event flow from the
 * beach path (EVENT_M22_09_10) on. See documentation/Features/SkyChapter18.md.
 * Scenes: gs202 (events/sky/scenes/sky_d11p02_scenes.scene), and chapter 17's
 * dinner and night on gs180.
 */

/* EoS EVENT_M22_09_10: the beach at dusk, the card, the last night at the
 * guild, the crossing on Lapras ((24, 0)), then the guild's Brine Cave
 * expedition. */
static const struct ScriptCommand s_script_SKY_CH18_START[] = {
    DEBUGINFO_O(14440),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DUSK_CH18B, 1, 0),          /* m22a0901: card 18 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DUSK_CH18B, 2, 0),          /* m01d0284 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DUSK_CH18B, 3, 0),          /* m22a0903 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),                /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),          /* c00a0601 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH18B, 4, 0), /* m22a1002 */
    EXECUTE_SUBSTATION(MAP_SKY_MOONLIT_SEA, 5, 0),               /* m22a1003 */
    EXECUTE_SUBSTATION(MAP_SKY_SHORE_NIGHT, 6, 0),               /* m22a1004 */
    JUMP_SCRIPT(SKY_CH18_CAVE),
};

/* EoS EVENT_M23_01_02: the guild (24, 1), the walk to Brine Cave, in. */
static const struct ScriptCommand s_script_SKY_CH18_CAVE[] = {
    DEBUGINFO_O(14441),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    /* the tests' boot (DEBUG_BOOT_SCENARIO=24,1 .. 24,3): beaten back out of
     * that part (SKY_CH18_GETOUT picks it by the scenario) */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 24, 1, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 24, 2, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 24, 3, /* to label */ 1),
    JUMP_LABEL(0),
  LABEL(1),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_GRAND_SEA),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_LOST),
    JUMP_SCRIPT(SKY_CH18_GETOUT_EVENT),
  LABEL(0),
#endif
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH18B, 1, 0),           /* m23a0101 */
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_CAVE_MOUTH, 2, 0),          /* m23a0201: into Brine Cave */
    HALT,
};

/* EoS CORO_EVENT_M23_04A / 04B: on from a free roam's way. The scenes ask; "Yes"
 * goes into the dungeon from inside the scene, "Not yet" comes back here and
 * the free roam goes on from the scenes' places (link 1). */
static const struct ScriptCommand s_script_SKY_CH18_CAVE_ON[] = {
    DEBUGINFO_O(14442),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_CAVE_MOUTH, 5, 0),          /* m23a0401: "Ready?" */
    SKY_CH3_FREE_ROAM(MAP_SKY_BRINE_CAVE_MOUTH, 1),
};

static const struct ScriptCommand s_script_SKY_CH18_LOWER_ON[] = {
    DEBUGINFO_O(14443),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_LOWER_BRINE_STOP, 7, 0),          /* m23a0402: "go on?" */
    SKY_CH3_FREE_ROAM(MAP_SKY_LOWER_BRINE_STOP, 1),
};

/* Out of the three dungeons (EoS EVENT_M23_03 .. _09_10). */
static const struct ScriptCommand s_script_SKY_CH18_GETOUT[] = {
    DEBUGINFO_O(14444),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    /* (which part: the scenario, as EoS; DUNGEON_ENTER holds 81 here) */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 24, 2, /* to label */ 2),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 24, 3, /* to label */ 3),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_CAVE_MOUTH, 3, 0),          /* m23a0301: beaten back */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_BRINE_CAVE_MOUTH),
  LABEL(1),   /* Brine Cave cleared */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_GRAND_SEA),
    EXECUTE_SUBSTATION(MAP_SKY_LOWER_BRINE_STOP, 8, 0),          /* m23a0501 (24, 2) */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_LOWER_BRINE_STOP),
  LABEL(2),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    EXECUTE_SUBSTATION(MAP_SKY_LOWER_BRINE_STOP, 9, 0),          /* m23a0601: beaten back */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_LOWER_BRINE_STOP),
  LABEL(4),   /* Lower Brine Cave cleared */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_REMAINS_ISLAND),
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_PIT_WAY, 10, 0),            /* m23a0701 (24, 3) */
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_PIT_ARENA, 11, 0),          /* m23a0703 */
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_PATTERN, 12, 0),            /* m23a0704 */
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_PIT_ARENA, 13, 0),          /* m23a0706: the fight */
    HALT,
  LABEL(3),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 6),
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_PIT_ARENA, 14, 0),          /* m23a0801: back in */
    HALT,
  LABEL(6),   /* Kabutops is down: EoS EVENT_M23_09_10 */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MURKY_CAVE),
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_PIT_ARENA, 15, 0),          /* m23a0901 */
    EXECUTE_SUBSTATION(MAP_SKY_LAPRAS_SHORE, 16, 0),             /* m23a1001 */
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_ALTAR, 17, 0),              /* m23a1002 */
    EXECUTE_SUBSTATION(MAP_SKY_LAPRAS_SHORE, 18, 0),             /* m23a1003 */
    EXECUTE_SUBSTATION(MAP_SKY_BRINE_ALTAR, 19, 0),              /* m23a1007 */
    EXECUTE_SUBSTATION(MAP_SKY_LAPRAS_SHORE, 20, 0),             /* m23a1008 (25, 0) */
    /* the free roam past the demo's end is chapter 17's (the crossroads' station
     * knows no later scenario) */
    SCENARIO_CALC(SCENARIO_MAIN, 23, 4),
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};
