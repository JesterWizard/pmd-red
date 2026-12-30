/*
 * Explorers of Sky demake, chapter 8 (EoS's M09 scripts, "Groudon's Heart":
 * documentation/Features/SkyChapter8.md, "What plays"): EoS's coroutines
 * EVENT_M09_01 .. EVENT_M09_06_07 (SCRIPT/COMMON/unionall.ssb) as the event
 * scripts that run the scenes on chapter 8's station gs188
 * (events/sky/scenes/sky_d06p01_scenes.scene), with chapter 3's dizzy-spell
 * scenes (gs181 groups 32 and 34: c00a0701, c00a1701) and the base camp's
 * free roam (gs181 group 69). In Red's slots EVENT_M01E08B_* (include/sky_story.h).
 * Included by src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch7_events.h.
 *
 * gs188's groups: 1 m09a0101 (the card, the base camp), 2 m09a0201 (the way
 * on, (10, 1)), 3 m09a0501 (the way on, later), 4 m09a0301 (Forest Path
 * cleared: (10, 3)), 5 m09a0401 (a faint), 6 m09a0601 (beyond Foggy Forest),
 * 7-10 m09d0612-m09d0615 (the dizzy spells), 11 m09d0212, 12 m09a0605 (the
 * rune stone), 13 m09a0606, 14 m09a0608 (Fogbound Lake, the save), 15 m09a0701,
 * 16 m09d0112 and 17 m09d0652 (flashbacks EoS plays in its chapters 15 and 19:
 * s_script_SKY_CH8_FLASHBACKS, the debug menu's Scenes).
 *
 * Foggy Forest is Red's Mt. Blaze (SCRIPT_DUNGEON_MT_BLAZE, DUNGEON_ENTER 11),
 * Forest Path Mt. Blaze Peak (12); after either SKY_CH8_GETOUT_EVENT runs
 * (src/code_80A26CC.c).
 */

/* The base camp's free roam (gs181 group 69), from entry 1 */
#define SKY_CH8_BASE_CAMP                                                \
    SKY_SEND_EXTRA_HOME(), FADE_OUT(TRUE, 15),                           \
    SKY_CH3_FREE_ROAM(MAP_SKY_BASE_CAMP_CH3, 1)

/* (10, 0): EoS EVENT_M09_01, after Mt. Horn: the card ("Groudon's Heart"),
 * the base camp, Wigglytuff's plan (m09a0101: (10, 1)); then the camp's free
 * roam. */
static const struct ScriptCommand s_script_SKY_CH8_ARRIVAL[] = {
    DEBUGINFO_O(9000),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_BASE_CAMP_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 1),
    EXECUTE_SUBSTATION(MAP_SKY_BASE_CAMP, 1, 0),                /* m09a0101: the card, the base camp */
    SKY_CH8_BASE_CAMP,
};

/* The base camp's way on (EoS um09 layer 1 / 2's trigger: um0903 -> EVENT_M09_02
 * at (10, 1), um0905 -> EVENT_M09_05 later): "Which way should we go?" into
 * Foggy Forest or Forest Path; "Not yet" goes back to the camp. */
static const struct ScriptCommand s_script_SKY_BASE_CAMP_WAY_ON[] = {
    DEBUGINFO_O(9001),
    SET_PLACE_MODE(1),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 10, 1, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_BASE_CAMP, 2, 0),                /* m09a0201 (10, 2) */
    SKY_CH8_BASE_CAMP,
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_BASE_CAMP, 3, 0),                /* m09a0501 */
    SKY_CH8_BASE_CAMP,
};

/* After Foggy Forest or Forest Path (EoS's dungeon-result cases 12 and 13,
 * EVENT_DIVIDE's MAIN09_RETRY01 after a faint):
 *   Foggy Forest cleared: SKY_FOGGY_FOREST_CLEARED_EVENT (EVENT_M09_06_07);
 *   Forest Path cleared: the first time EVENT_M09_03 (m09a0301: (10, 3)),
 *     then the camp;
 *   fainted (or left early) in either: EVENT_M09_04 (m09a0401), the camp.
 * Any other dungeon, or another scenario: the day ends. */
static const struct ScriptCommand s_script_SKY_CH8_GETOUT[] = {
    DEBUGINFO_O(9002),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 10, 0, /* to label */ 9),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 10, 9, /* to label */ 9),
    SET_PLACE_MODE(1),
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(11, /* to label */ 1),
    COND_EQUAL(12, /* to label */ 2),
  LABEL(9),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
  LABEL(1),   /* Foggy Forest */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 3),
  LABEL(5),   /* EVENT_M09_04 */
    EXECUTE_SUBSTATION(MAP_SKY_BASE_CAMP, 5, 0),                /* m09a0401 */
    SKY_CH8_BASE_CAMP,
  LABEL(3),
    JUMP_SCRIPT(SKY_FOGGY_FOREST_CLEARED_EVENT),
  LABEL(2),   /* Forest Path */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 4),
    JUMP_LABEL(5),
  LABEL(4),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MT_BLAZE),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 10, 2, /* to label */ 6),
    EXECUTE_SUBSTATION(MAP_SKY_BASE_CAMP, 4, 0),                /* m09a0301 (10, 3) */
  LABEL(6),
    SKY_CH8_BASE_CAMP,
};

/* EoS EVENT_M09_06_07 up to its save: beyond Foggy Forest (m09a0601), the
 * dizzy spells between chapter 3's c00a0701 / c00a1701 (m09d0612-m09d0615:
 * what the Dimensional Scream shows), the base camp (m09d0212), the rune
 * stone (m09a0605), Groudon (m09a0606), Fogbound Lake from afar (m09a0608,
 * the compulsory save: SKY_CH8_FLAG_SAVED); then SKY_CH8_AFTER_SAVE_EVENT. */
static const struct ScriptCommand s_script_SKY_FOGGY_FOREST_CLEARED[] = {
    DEBUGINFO_O(9003),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MT_BLAZE),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 6, 0),         /* m09a0601: where are we? */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 32, 0),         /* c00a0701: the dizzy spell (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 7, 0),         /* m09d0612 */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 34, 0),         /* c00a1701: out of it (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 8, 0),         /* m09d0613 */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 32, 0),         /* c00a0701 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 9, 0),         /* m09d0614 */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 34, 0),         /* c00a1701 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 10, 0),        /* m09d0615 */
    EXECUTE_SUBSTATION(MAP_SKY_BASE_CAMP, 11, 0),               /* m09d0212 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 12, 0),        /* m09a0605: the rune stone */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 13, 0),        /* m09a0606 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE_VIEW, 14, 0),      /* m09a0608: the save */
    JUMP_SCRIPT(SKY_CH8_AFTER_SAVE_EVENT),
};

/* EoS EVENT_M09_06_07 after its save (Continue goes on here): m09a0701, then
 * (11, 0): EoS's chapter 9, our chapter 9 (sky_ch9_events.h). */
static const struct ScriptCommand s_script_SKY_CH8_AFTER_SAVE[] = {
    DEBUGINFO_O(9004),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH8_FLAG_SAVED, 0),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 15, 0),        /* m09a0701 */
    SCENARIO_CALC(SCENARIO_MAIN, 11, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMP_SCRIPT(SKY_CH9_ARRIVAL_EVENT),
};

/* EoS's two other M09 scenes are flashbacks it plays in later chapters:
 * m09d0112 (its chapter 15: at the base camp the hero knows the place) and
 * m09d0652 (its chapter 19: the rune stone opens). The demo's story ends
 * before them; this list is for the debug menu's Scenes
 * (tools/make_sky_debug_scenes.py), which plays them and then the camp's free
 * roam. */
UNUSED static const struct ScriptCommand s_script_SKY_CH8_FLASHBACKS[] = {
    DEBUGINFO_O(9010),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_BASE_CAMP, 16, 0),               /* m09d0112: I know this place (EoS chapter 15) */
    EXECUTE_SUBSTATION(MAP_SKY_FOGGY_FOREST_END, 17, 0),        /* m09d0652: the rune stone opens (EoS chapter 19) */
    SKY_CH8_BASE_CAMP,
};

/* make DEBUG_BOOT_EVENT=SKY_CH8_START: chapter 8 from its start ((10, 0), as
 * after Mt. Horn). */
static const struct ScriptCommand s_script_SKY_CH8_START[] = {
    DEBUGINFO_O(9005),
    SCENARIO_CALC(SCENARIO_MAIN, 10,  0),
    JUMP_SCRIPT(SKY_CH8_ARRIVAL_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_BASE_CAMP_DEBUG_EVENT: the base camp at (10, 2). */
static const struct ScriptCommand s_script_SKY_BASE_CAMP_DEBUG[] = {
    DEBUGINFO_O(9006),
    SCENARIO_CALC(SCENARIO_MAIN, 10,  2),
    CMD_UNK_AF(RESCUE_DUNGEON_MT_BLAZE, TRUE),
    SKY_CH8_BASE_CAMP,
};

/* make DEBUG_BOOT_EVENT=SKY_FOGGY_FOREST_DEBUG_EVENT: into Foggy Forest at (10, 2). */
static const struct ScriptCommand s_script_SKY_FOGGY_FOREST_DEBUG[] = {
    DEBUGINFO_O(9007),
    SCENARIO_CALC(SCENARIO_MAIN, 10,  2),
    CMD_UNK_AF(RESCUE_DUNGEON_MT_BLAZE, TRUE),
    NEXT_DUNGEON(0, SCRIPT_DUNGEON_MT_BLAZE),
    RET,
};
