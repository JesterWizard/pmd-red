/*
 * Explorers of Sky demake, chapter 17 (EoS's M21 scripts, its chapter 17,
 * "The Guild's Crew": documentation/Features/SkyChapter17.md): EoS's
 * coroutines EVENT_M21_01_03 .. EVENT_M21_06 (SCRIPT/COMMON/unionall.ssb) on
 * chapter 17's station gs200 (events/sky/scenes/sky_d10p03_scenes.scene). In
 * Red's post-ending slots EVENT_S04E01B_L001 .. D_L001 (include/sky_story.h).
 * Included by src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch16_events.h.
 *
 * gs200's groups: 1 m21a0101 (the card, (22, 1)), 2 m21a0201, 3 m16d0714
 * (remembered), 4 m21a0203, 5 m05a0606 (the Hot Spring), 6 m21a0205, 7 m21a0302
 * (the night), 8 m21a0410 (B2F: (22, 2)), 9 m21a0520 (B2F: (22, 3)), 10
 * m21a0601 (the Hot Spring), 11 m21a0701, 12 m21a0802 (the night: (23, 0)).
 */

/* EoS EVENT_M21_01_03 and EVENT_M21_04: the card, the news, dinner, the night,
 * the morning and m21a0410 ((22, 2)); then the free roam on B2F. */
static const struct ScriptCommand s_script_SKY_CH17_START[] = {
    DEBUGINFO_O(14400),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_DONE, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_ROAM, 0),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_ENTRANCE_CH17, 1, 0),      /* m21a0101 (22, 1) */
    SCENARIO_CALC(SCENARIO_MAIN, 22, 1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH17, 2, 0),           /* m21a0201 */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_SQUARE_CH17, 3, 0), /* m16d0714, remembered */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH17, 4, 0),           /* m21a0203 */
    EXECUTE_SUBSTATION(MAP_SKY_HOT_SPRING_CH17, 5, 0),          /* m05a0606 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH17, 6, 0),           /* m21a0205 */
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601: dinner (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH17, 7, 0), /* m21a0302 */
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH3, 20, 0),     /* c00a0201: the morning (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH17, 8, 0),           /* m21a0410 (22, 2) */
    SCENARIO_CALC(SCENARIO_MAIN, 22, 2),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),                /* EoS main_SetGround(LEVEL_G01P04A) */
};

/* The day's end at (22, 2): dinner, the night, the morning and EoS
 * EVENT_M21_05 (m21a0520: (22, 3)). */
static const struct ScriptCommand s_script_SKY_CH17_NIGHT[] = {
    DEBUGINFO_O(14401),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT, 24, 0),   /* c00a0301: good night (gs180) */
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH3, 20, 0),     /* c00a0201: the morning (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH17, 9, 0),           /* m21a0520 (22, 3) */
    SCENARIO_CALC(SCENARIO_MAIN, 22, 3),
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),
};

/* EoS EVENT_M21_06 (Torkoal at the Hot Spring): m21a0601, m21a0701, dinner and
 * m21a0802 ((23, 0)); then the demo's end. */
static const struct ScriptCommand s_script_SKY_CH17_SPRING[] = {
    DEBUGINFO_O(14402),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_HOT_SPRING_CH17, 10, 0),         /* m21a0601 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH17, 11, 0),          /* m21a0701 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH17, 12, 0), /* m21a0802 */
    SCENARIO_CALC(SCENARIO_MAIN, 23, 0),
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};
