/*
 * Explorers of Sky demake, chapter 17's second half (EoS's M22 scripts up to
 * m22a0801: documentation/Features/SkyChapter17.md): EoS's coroutines
 * EVENT_M22_01_02 .. _08 (SCRIPT/COMMON/unionall.ssb) on the station gs201
 * (events/sky/scenes/sky_d11p01_scenes.scene). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch17_events.h.
 *
 * gs201's groups: 1 m22a0101 ((23, 1)), 2 m22a0201, 3 m01d0722, 4 m01a0703
 * (both remembered), 5 m22a0204, 6 m22a0302 ((23, 2)), 7 m22a0401, 8 m22a0501,
 * 9 m22a0601 ((23, 3)), 10 m22a0602, 11 m22a0701 (Grovyle's letter), 12
 * m22a0801. The free roam's exits run these (gs181:
 * tools/event_editor/ch17b/free_roam_splice.py).
 */

/* EoS EVENT_M22_01_02: the morning, to the free roam on B2F at (23, 1). */
static const struct ScriptCommand s_script_SKY_CH17B_START[] = {
    DEBUGINFO_O(14420),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_DONE, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_ROAM, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH3, 20, 0),     /* c00a0201: the morning (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH18, 1, 0),          /* m22a0101 */
    SCENARIO_CALC(SCENARIO_MAIN, 23, 1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH18, 2, 0),          /* m22a0201 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DUSK_CH18, 3, 0),          /* m01d0722, remembered */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DUSK_CH18, 4, 0),          /* m01a0703, remembered */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH18, 5, 0),          /* m22a0204 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),
};

/* EoS EVENT_M22_03 (leaving B2F): m22a0302 at the crossroads ((23, 2)). */
static const struct ScriptCommand s_script_SKY_CH17B_LEAVE[] = {
    DEBUGINFO_O(14421),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_CAFE_CH18, 6, 0),          /* m22a0302 */
    SCENARIO_CALC(SCENARIO_MAIN, 23, 2),
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS, 1),
};

/* EoS EVENT_M22_04: the way to the dungeons at (23, 2). */
static const struct ScriptCommand s_script_SKY_CH17B_DUNGEONS[] = {
    DEBUGINFO_O(14422),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_CH18, 7, 0),          /* m22a0401 */
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS, 1),
};

/* EoS EVENT_M22_05: the square's east exit at (23, 2). */
static const struct ScriptCommand s_script_SKY_CH17B_SQUARE[] = {
    DEBUGINFO_O(14423),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_SQUARE_CH18, 8, 0),          /* m22a0501 */
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 2),
};

/* EoS EVENT_M22_06 (the town's west end at (23, 2)): Sharpedo Bluff ((23, 3)),
 * and its letter (EoS EVENT_M22_07, which EoS starts at the letter). */
static const struct ScriptCommand s_script_SKY_CH17B_BLUFF[] = {
    DEBUGINFO_O(14424),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_SHARPEDO_BLUFF_CH18, 9, 0),          /* m22a0601 */
    EXECUTE_SUBSTATION(MAP_SKY_BLUFF_INSIDE_CH18, 10, 0),          /* m22a0602 */
    EXECUTE_SUBSTATION(MAP_SKY_BLUFF_INSIDE_CH18, 11, 0),          /* m22a0701 */
    SCENARIO_CALC(SCENARIO_MAIN, 23, 3),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHARPEDO_BLUFF, 1),
};

/* EoS EVENT_M22_08: the other ways at (23, 3). */
static const struct ScriptCommand s_script_SKY_CH17B_ROADS[] = {
    DEBUGINFO_O(14425),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_CH18, 12, 0),          /* m22a0801 */
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS, 1),
};

/* The path down to the beach at (23, 3): EoS EVENT_M22_09_10 opens with chapter
 * 18's card, so the demo ends here ((23, 4): the exits no longer run events). */
static const struct ScriptCommand s_script_SKY_CH17B_BEACH[] = {
    DEBUGINFO_O(14426),
    SET_PLACE_MODE(1),
    SCENARIO_CALC(SCENARIO_MAIN, 23, 4),
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};
