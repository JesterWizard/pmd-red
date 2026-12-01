/*
 * Explorers of Sky demake, chapter 10 (EoS's M10 scripts, "The Mystery of
 * Fogbound Lake": documentation/Features/SkyChapter10.md, "What plays"): EoS's
 * coroutines EVENT_M10_01 .. EVENT_M10_11_12 (SCRIPT/COMMON/unionall.ssb) as
 * the event scripts that run the scenes on chapter 10's station gs189
 * (events/sky/scenes/sky_d06p02_scenes.scene), with the free roam at Steam
 * Cave's way in (gs181 group 71) and Upper Steam Cave's rest stop (group 72).
 * In Red's slots EVENT_M01E09A_* (include/sky_story.h). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch9_events.h.
 *
 * gs189's groups: 1 m10a0101 (the card, Steam Cave: (11, 1)), 2 m10a0201 (the
 * way on), 3 m10a0301 (the guild at the lake: (11, 2)), 4 m10a0401 (a faint),
 * 5 m10a0501 (Steam Cave cleared: (11, 3)), 6 m10a0601 (the way on), 7
 * m10a0701 (the vision: (11, 4)), 8 m10a0801 (a faint), 9-13 m10a0901 ..
 * m10a0905 (Groudon: (11, 5)), 14 m10a1001 (Groudon again), 15 m10a1101
 * (Groudon beaten, Uxie, the save), 16-27 m10a1201 .. m10a1213 (Fogbound
 * Lake, the Time Gear: (12, 0)), 28 m10d0952 (a flashback EoS plays in its
 * chapter 20: s_script_SKY_CH10_FLASHBACKS, the debug menu's Scenes).
 *
 * Steam Cave is Red's Frosty Forest (SCRIPT_DUNGEON_FROSTY_FOREST, DUNGEON_ENTER
 * 13), Upper Steam Cave Frosty Grotto (14), Steam Cave Peak Magma Cavern Pit
 * (18); after any of them SKY_CH10_GETOUT_EVENT runs (src/code_80A26CC.c).
 */

/* The free roam (gs181): Steam Cave's way in (group 71), the rest stop in
 * Upper Steam Cave (group 72), from entry 1 */
#define SKY_CH10_STEAM_CAVE SKY_CH3_FREE_ROAM(MAP_SKY_STEAM_CAVE_CH3, 1)
#define SKY_CH10_REST_STOP  SKY_CH3_FREE_ROAM(MAP_SKY_UPPER_STEAM_CAVE_CH3, 1)

/* (11, 0): EoS EVENT_M10_01, after m09a0701: the card ("The Mystery of
 * Fogbound Lake"), Steam Cave's way in (m10a0101: (11, 1)); then the free
 * roam. */
static const struct ScriptCommand s_script_SKY_CH10_ARRIVAL[] = {
    DEBUGINFO_O(10000),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_STEAM_CAVE_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 1),
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE, 1, 0),               /* m10a0101 */
    SKY_CH10_STEAM_CAVE,
};

/* Steam Cave's way on (EoS enter01 -> EVENT_M10_02): m10a0201, "Are you
 * ready?"; at (11, 1) "Yes" goes on with SKY_CH10_LAKESHORE_EVENT, later it
 * enters Steam Cave; "Not yet" comes back here. */
static const struct ScriptCommand s_script_SKY_STEAM_CAVE_WAY_ON[] = {
    DEBUGINFO_O(10001),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE, 2, 0),               /* m10a0201 */
    SKY_CH10_STEAM_CAVE,
};

/* EoS EVENT_M10_03: the guild at the lake's shore, Team Skull's gas
 * (m10a0301: (11, 2)); the scene enters Steam Cave. */
static const struct ScriptCommand s_script_SKY_CH10_LAKESHORE[] = {
    DEBUGINFO_O(10002),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END_CH10, 3, 0),    /* m10a0301 */
    SKY_CH10_STEAM_CAVE,
};

/* Upper Steam Cave's way on (EoS enter01 -> EVENT_M10_06): m10a0601; at
 * (11, 3) it goes on with SKY_CH10_VISION_EVENT, later it enters Upper Steam
 * Cave. */
static const struct ScriptCommand s_script_SKY_REST_STOP_WAY_ON[] = {
    DEBUGINFO_O(10003),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_UPPER_STEAM_CAVE, 6, 0),         /* m10a0601 */
    SKY_CH10_REST_STOP,
};

/* EoS EVENT_M10_07: the hero's vision (m10a0701: (11, 4)); the scene enters
 * Upper Steam Cave. */
static const struct ScriptCommand s_script_SKY_CH10_VISION[] = {
    DEBUGINFO_O(10004),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_UPPER_STEAM_CAVE, 7, 0),         /* m10a0701 */
    SKY_CH10_REST_STOP,
};

/* After Steam Cave, Upper Steam Cave or Steam Cave Peak (EoS's dungeon-result
 * cases 14-16, EVENT_DIVIDE's MAIN10_RETRY01 / 02 after a faint):
 *   Steam Cave cleared: the first time EVENT_M10_05 (m10a0501: (11, 3)), then
 *     the rest stop; later the rest stop;
 *   Upper Steam Cave cleared: at (11, 4) EVENT_M10_09 (the peak, Groudon), at
 *     (11, 5) EVENT_M10_10 (Groudon again); else the rest stop;
 *   Steam Cave Peak cleared: EVENT_M10_11_12 (SKY_GROUDON_BEATEN_EVENT);
 *   fainted (or left early) in Steam Cave: EVENT_M10_04 (m10a0401), Steam
 *     Cave's way in; in Upper Steam Cave or at the peak: EVENT_M10_08
 *     (m10a0801), the rest stop.
 * Any other dungeon, or another scenario: the day ends. */
static const struct ScriptCommand s_script_SKY_CH10_GETOUT[] = {
    DEBUGINFO_O(10005),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 11, 0, /* to label */ 9),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 11, 9, /* to label */ 9),
    SET_PLACE_MODE(1),
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(13, /* to label */ 1),
    COND_EQUAL(14, /* to label */ 2),
    COND_EQUAL(18, /* to label */ 3),
  LABEL(9),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
  LABEL(1),   /* Steam Cave */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE, 4, 0),               /* m10a0401 */
    SKY_CH10_STEAM_CAVE,
  LABEL(4),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_FROSTY_FOREST),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 11, 2, /* to label */ 5),
    EXECUTE_SUBSTATION(MAP_SKY_UPPER_STEAM_CAVE, 5, 0),         /* m10a0501 (11, 3) */
  LABEL(5),
    SKY_CH10_REST_STOP,
  LABEL(2),   /* Upper Steam Cave */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 6),
  LABEL(8),   /* EVENT_M10_08 */
    EXECUTE_SUBSTATION(MAP_SKY_UPPER_STEAM_CAVE, 8, 0),         /* m10a0801 */
    SKY_CH10_REST_STOP,
  LABEL(6),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 11, 4, /* to label */ 7),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 11, 5, /* to label */ 10),
    SKY_CH10_REST_STOP,
  LABEL(7),
    JUMP_SCRIPT(SKY_STEAM_CAVE_PEAK_EVENT),
  LABEL(10),  /* EVENT_M10_10 */
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE_PEAK, 14, 0),         /* m10a1001: into the peak */
    SKY_CH10_REST_STOP,
  LABEL(3),   /* Steam Cave Peak */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 11),
    JUMP_LABEL(8),
  LABEL(11),
    JUMP_SCRIPT(SKY_GROUDON_BEATEN_EVENT),
};

/* EoS EVENT_M10_09: Upper Steam Cave cleared at (11, 4): the peak (m10a0901),
 * the guild at the lake (m10a0902), the peak (m10a0903), the base camp
 * (m10a0904), Groudon (m10a0905: (11, 5)); the last scene enters Steam Cave
 * Peak. */
static const struct ScriptCommand s_script_SKY_STEAM_CAVE_PEAK[] = {
    DEBUGINFO_O(10006),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_FROSTY_FOREST),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE_PEAK, 9, 0),          /* m10a0901 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END_CH10, 10, 0),   /* m10a0902 */
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE_PEAK, 11, 0),         /* m10a0903 */
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE, 12, 0),              /* m10a0904 */
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE_PEAK, 13, 0),         /* m10a0905: into the peak */
    SKY_CH10_REST_STOP,
};

/* EoS EVENT_M10_11_12 up to its save: Groudon beaten, Uxie (m10a1101, the
 * compulsory save: SKY_CH10_FLAG_SAVED); then SKY_CH10_AFTER_SAVE_EVENT. */
static const struct ScriptCommand s_script_SKY_GROUDON_BEATEN[] = {
    DEBUGINFO_O(10007),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MAGMA_CAVERN),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE_PEAK, 15, 0),         /* m10a1101: the save */
    JUMP_SCRIPT(SKY_CH10_AFTER_SAVE_EVENT),
};

/* EoS EVENT_M10_11_12 after its save (Continue goes on here): Fogbound Lake,
 * the Time Gear (m10a1201 .. m10a1213: (12, 0)); then EoS's chapter 11
 * (sky_ch11_events.h). */
static const struct ScriptCommand s_script_SKY_CH10_AFTER_SAVE[] = {
    DEBUGINFO_O(10008),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH10_FLAG_SAVED, 0),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE, 16, 0),           /* m10a1201 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE_GEYSERS, 17, 0),   /* m10a1202 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE, 18, 0),           /* m10a1204 */
    EXECUTE_SUBSTATION(MAP_SKY_TIME_FLOW_CH10, 19, 0),          /* m10a1205 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE, 20, 0),           /* m10a1206 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE_GEYSERS, 21, 0),   /* m10a1207 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE, 22, 0),           /* m10a1208 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE_TIME_GEAR, 23, 0), /* m10a1209 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE, 24, 0),           /* m10a1210 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE_TIME_GEAR, 25, 0), /* m10a1211 */
    EXECUTE_SUBSTATION(MAP_SKY_TIME_FLOW_CH10, 26, 0),          /* m10a1212 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE, 27, 0),           /* m10a1213 */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_CH10, 29, 0),          /* m10a1213: the world map (the clouds lift), (12, 0), the save */
    SCENARIO_CALC(SCENARIO_MAIN, 12, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMP_SCRIPT(SKY_CH10_NEXT_EVENT),
};

/* m10d0952 (Groudon's heart, the hero's memory) is a flashback EoS plays in
 * its chapter 20, after the demo's end; for the debug menu's Scenes
 * (tools/make_sky_debug_scenes.py), then the rest stop's free roam. */
UNUSED static const struct ScriptCommand s_script_SKY_CH10_FLASHBACKS[] = {
    DEBUGINFO_O(10010),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE_PEAK, 28, 0),         /* m10d0952 (EoS chapter 20) */
    SKY_CH10_REST_STOP,
};

/* make DEBUG_BOOT_EVENT=SKY_CH10_START: chapter 10 from its start ((11, 0),
 * as after m09a0701). */
static const struct ScriptCommand s_script_SKY_CH10_START[] = {
    DEBUGINFO_O(10009),
    SCENARIO_CALC(SCENARIO_MAIN, 11,  0),
    JUMP_SCRIPT(SKY_CH10_ARRIVAL_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_REST_STOP_DEBUG_EVENT: Upper Steam Cave's rest
 * stop at (11, 4), with Upper Steam Cave open (the way on enters it). */
static const struct ScriptCommand s_script_SKY_REST_STOP_DEBUG[] = {
    DEBUGINFO_O(10011),
    SCENARIO_CALC(SCENARIO_MAIN, 11,  4),
    CMD_UNK_AF(RESCUE_DUNGEON_FROSTY_FOREST, TRUE),
    SKY_CH10_REST_STOP,
};

/* make DEBUG_BOOT_EVENT=SKY_STEAM_CAVE_PEAK_DEBUG_EVENT: Upper Steam Cave
 * cleared at (11, 4): EVENT_M10_09 and into the Groudon fight. */
static const struct ScriptCommand s_script_SKY_STEAM_CAVE_PEAK_DEBUG[] = {
    DEBUGINFO_O(10012),
    SCENARIO_CALC(SCENARIO_MAIN, 11,  4),
    CMD_UNK_AF(RESCUE_DUNGEON_FROSTY_FOREST, TRUE),
    JUMP_SCRIPT(SKY_STEAM_CAVE_PEAK_EVENT),
};
