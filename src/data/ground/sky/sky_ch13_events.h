/*
 * Explorers of Sky demake, chapter 13 (EoS's M16 scripts, its chapter 13,
 * "Dusknoir's Secret": documentation/Features/SkyChapter13.md): EoS's
 * coroutines EVENT_M16_01 .. EVENT_M16_06_07 (SCRIPT/COMMON/unionall.ssb) as
 * the event scripts that run the scenes on chapter 13's station gs195
 * (events/sky/scenes/sky_d09p01_scenes.scene). In Red's post-ending slots
 * EVENT_M02E02F_L001 .. H_L001 (include/sky_story.h). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch12_events.h.
 *
 * gs195's groups: 1 m16a0101 (the card), 2 m16a0102 (the town), 3 m16a0103
 * (V17P03A), 4 m16a0104 (the town), 5 m16a0105 (B2F: (17, 1)), 6 m16a0201
 * (Crystal Cave), 7 m16a0302 (the night: (17, 2)), 8 m16a0401 (B2F: (17, 3)),
 * 9 m16a0502 (the night: (17, 4)), 10 m16a0601 (B2F), 11 m16a0701 (the town:
 * the capture), 12 m16a0702 ((18, 0): EoS's chapter 14 next).
 */

/* EoS EVENT_M16_01: the card (m16a0101), the town's news and the guild's
 * meeting ((17, 1)), then the free roam on B2F. A finished save from the
 * demo's old end at (17, 0) goes on from here too (src/ground_main.c). */
static const struct ScriptCommand s_script_SKY_CH13_START[] = {
    DEBUGINFO_O(14100),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_DONE, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_ROAM, 0),
    SET_PLACE_MODE(1),
    SCENARIO_CALC(SCENARIO_MAIN, 17, 0),
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_CH13, 1, 0),          /* m16a0101: the card */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_SQUARE_CH13, 2, 0), /* m16a0102 */
    EXECUTE_SUBSTATION(MAP_SKY_FUTURE_VIEW, 3, 0),              /* m16a0103 */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_SQUARE_CH13, 4, 0), /* m16a0104 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH13, 5, 0),           /* m16a0105 (17, 1) */
    SCENARIO_CALC(SCENARIO_MAIN, 17, 1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),                /* EoS main_SetGround(LEVEL_G01P04A) */
};

/* The first night, at (17, 1)'s day end (EoS EVENT_M16_03: dinner, m16a0302),
 * and the morning after (EoS EVENT_M16_04: c00a0201, m16a0401: (17, 3)). */
static const struct ScriptCommand s_script_SKY_CH13_NIGHT[] = {
    DEBUGINFO_O(14101),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501: "Dinner's on!" (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601: dinner (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13, 7, 0), /* m16a0302 (17, 2) */
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH3, 20, 0),     /* c00a0201: the morning (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH13, 8, 0),           /* m16a0401 (17, 3) */
    SCENARIO_CALC(SCENARIO_MAIN, 17, 3),
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),
};

/* The second night, at (17, 3)'s day end (EoS EVENT_M16_05: m16a0502), and
 * EVENT_M16_06_07: the morning address, Grovyle's capture and the Dimensional
 * Hole ((18, 0)); then the demo's end (EoS's chapter 14 next). */
static const struct ScriptCommand s_script_SKY_CH13_CAPTURE[] = {
    DEBUGINFO_O(14102),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13, 9, 0), /* m16a0502 (17, 4) */
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH3, 20, 0),     /* c00a0201: the morning (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH13, 10, 0),          /* m16a0601 */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_SQUARE_CH13, 11, 0), /* m16a0701 */
    EXECUTE_SUBSTATION(MAP_SKY_CAPTURE_VIEW, 12, 0),            /* m16a0702 (18, 0) */
    SCENARIO_CALC(SCENARIO_MAIN, 18, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};
