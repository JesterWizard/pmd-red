/*
 * Explorers of Sky demake, chapter 5's flow (documentation/Features/SkyChapter5.md,
 * "What plays"): EoS's coroutines EVENT_M05_01_02 .. EVENT_M05_06_09
 * (SCRIPT/COMMON/unionall.ssb) as event scripts in Red's chapter 6 slots
 * (EVENT_M01E05A_*, include/sky_story.h). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch4_events.h.
 *
 * Waterfall Cave is Red's Sinister Woods (SCRIPT_DUNGEON_SINISTER_WOODS,
 * DUNGEON_ENTER 4). After it GETOUT_M01E03A (the sky version, next to Red's
 * in ground_event_data.h) runs, at scenario (6, x):
 * STARTMODE_DUNGEON_WON -> SKY_WATERFALL_CAVE_CLEARED_EVENT (EoS EVENT_M05_06_09),
 * anything else (fainted, or left early) -> SKY_WATERFALL_CAVE_FAINTED_EVENT
 * (EoS EVENT_M05_04).
 */

/* m05a0301 ends with main_EnterDungeon(6, ...) at scn[6, 4]. */
static const struct ScriptCommand s_script_SKY_WATERFALL_CAVE_DEBUG[] = {
    DEBUGINFO_O(5001),
    SCENARIO_CALC(SCENARIO_MAIN,  6,  4),
    CMD_UNK_AF(RESCUE_DUNGEON_SINISTER_WOODS, TRUE),
    NEXT_DUNGEON(0, SCRIPT_DUNGEON_SINISTER_WOODS),
    RET,
};

/* EoS EVENT_M05_06_09: the cave's depths, the Hot Spring, the night; then
 * EVENT_DIVIDE at (7, 0), chapter 6: the demo's end. */
static const struct ScriptCommand s_script_SKY_WATERFALL_CAVE_CLEARED[] = {
    DEBUGINFO_O(5002),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_SINISTER_WOODS),
    SET_PLACE_MODE(1),
    SCENARIO_CALC(SCENARIO_MAIN,  7,  0),
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};

/* EoS EVENT_M05_04 (fainted in Waterfall Cave): m05a0401, then the day's end. */
static const struct ScriptCommand s_script_SKY_WATERFALL_CAVE_FAINTED[] = {
    DEBUGINFO_O(5003),
    SET_PLACE_MODE(1),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
};
