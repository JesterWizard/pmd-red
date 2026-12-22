/*
 * Explorers of Sky demake, chapter 14 (EoS's M17 scripts, its chapter 14,
 * "Into the Future": documentation/Features/SkyChapter14.md): EoS's
 * coroutines EVENT_M17_01 .. EVENT_M17_03_05 (SCRIPT/COMMON/unionall.ssb) as
 * the event scripts that run the scenes on chapter 14's station gs196
 * (events/sky/scenes/sky_d09p02_scenes.scene). In Red's slots
 * EVENT_M02END_L001 and EVENT_S00E01A_L003 / _L004 (include/sky_story.h).
 * Included by src/data/ground/ground_event_data.h in its sky-only block,
 * after sky_ch13_events.h.
 *
 * gs196's groups: 1 m17a0101 (the card, the paralyzed future: (18, 1)), 2
 * m17a0102 (V17P02A), 3 m17a0103 (Primal Dialga), 4 m17a0104 (the jail), 5
 * the jail's free roam and m17a0201 (its doors: (18, 2)), 6 m17a0301 (the
 * Sableye), 7 m17a0302 (the stockade; its save), 8 m17a0401, 9 m17a0402, 10
 * m17a0403 (the way out), 11 m17a0501 (Chasm Cave's way in), 12 m16d0122
 * (the town, remembered), 13 m17a0504 ((18, 3)), 14 Chasm Cave's way in's
 * free roam and m17a0601. m16a0103, remembered between 12 and 13, is chapter
 * 13's (gs195 group 3).
 */

/* EoS EVENT_M17_01, after chapter 13's m16a0702 ((18, 0)); a finished save
 * from the demo's old end at (18, 0) goes on from here too
 * (src/ground_main.c). */
static const struct ScriptCommand s_script_SKY_CH14_START[] = {
    DEBUGINFO_O(14200),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_DONE, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_ROAM, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH14_FLAG_SAVED, 0),
    SET_PLACE_MODE(1),
    SCENARIO_CALC(SCENARIO_MAIN, 18, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_VIEW_CH14, 1, 0),         /* m17a0101: the card (18, 1) */
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_CLIFFS, 2, 0),            /* m17a0102 */
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_THRONE, 3, 0),            /* m17a0103 */
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_JAIL, 4, 0),              /* m17a0104 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_FUTURE_JAIL),                /* EoS main_SetGround(LEVEL_P05P02A) */
};

/* EoS EVENT_M17_03_05 up to m17a0302's compulsory save ((18, 2), bit 8), run
 * by the jail's doors after m17a0201 (gs196 group 5). */
static const struct ScriptCommand s_script_SKY_CH14_JAILERS[] = {
    DEBUGINFO_O(14201),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_JAIL, 6, 0),              /* m17a0301 */
    EXECUTE_SUBSTATION(MAP_SKY_STOCKADE, 7, 0),                 /* m17a0302: the save */
    JUMP_SCRIPT(SKY_CH14_AFTER_SAVE_EVENT),
};

/* EoS EVENT_M17_03_05 after the save (Continue goes on here: EVENT_DIVIDE_AFTER);
 * then the free roam at Chasm Cave's way in. */
static const struct ScriptCommand s_script_SKY_CH14_AFTER_SAVE[] = {
    DEBUGINFO_O(14202),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH14_FLAG_SAVED, 0),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_STOCKADE_EXIT, 8, 0),            /* m17a0401 */
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_VIEW_CH14, 9, 0),         /* m17a0402 */
    EXECUTE_SUBSTATION(MAP_SKY_STOCKADE_EXIT, 10, 0),           /* m17a0403 */
    EXECUTE_SUBSTATION(MAP_SKY_CHASM_CAVE_WAY_IN, 11, 0),       /* m17a0501 */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_SQUARE_CH14, 12, 0), /* m16d0122 */
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_VIEW, 3, 0),              /* m16a0103 (gs195) */
    EXECUTE_SUBSTATION(MAP_SKY_CHASM_CAVE_WAY_IN, 13, 0),       /* m17a0504 (18, 3) */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_CHASM_CAVE_WAY_IN),          /* EoS main_SetGround(LEVEL_D18P11A) */
};
