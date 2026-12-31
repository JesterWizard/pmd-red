/*
 * Explorers of Sky demake, chapter 6's flow (documentation/Features/SkyChapter6.md,
 * "What plays"): EoS's coroutines EVENT_M06_01 .. EVENT_M06_05
 * (SCRIPT/COMMON/unionall.ssb) as the event scripts that run the scenes on
 * chapter 6's station gs185 (events/sky/scenes/sky_d04p02_scenes.scene), on
 * chapter 4's gs182 (the morning address c00a0101, sentry duty's results) and
 * chapter 3's gs181 (the mornings, the free roam). In Red's chapter 6 / 7
 * event slots (EVENT_M01E05B_L004, _L005, EVENT_M01E06A_*; include/sky_story.h).
 * Included by src/data/ground/ground_event_data.h in its sky-only block,
 * after sky_ch5_events.h.
 *
 * gs185's groups: 1 c00a0201 (the card at (7, 0)), 2 m06a0101, 3 m06a0201,
 * 4 m01d0712 (the Beach Cave pit, remembered), 5 m06a0203, 6 m06a0301,
 * 7 m06a0401, 8 m06a0402 (the sentry tunnel), 9 m06a0403, 10 m06a0501.
 *
 * The days (EoS's order; the sub-scenario steps are the scenes' own):
 *   (7, 0) the card; leaving the crew room: EVENT_M06_01 (m06a0101: the
 *          expedition, (7, 1)), free roam on B2F;
 *   (7, 1) the way up to B1F: EVENT_M06_02 (m06a0201 (7, 2), the memory of
 *          the Beach Cave pit, m06a0203: Team Skull at the boards), jobs;
 *   (7, 2) the next morning: EVENT_M06_03 (the address, m06a0301), jobs; the
 *          morning after (SKY_CH6_FLAG_JOBS): EVENT_M06_04 (the address,
 *          m06a0401: Loudred's sentry duty (7, 4), the explanation again until
 *          the team says it knows (7, 5)), the sentry duty, its results;
 *   (7, 5) the next morning: EVENT_M06_05 (m06a0501: Team Skull joins the
 *          guild, Wigglytuff's YOOM, (7, 6)), jobs;
 *   (7, 6) the day's end: (8, 0), EoS's chapter 7: the demo's end.
 */

/* (7, 0): EoS EVENT_HA_KI after chapter 5's night (m05a0911): c00a0201 with
 * chapter 6's card ("Team Skull"), the morning, the save; then free roam in
 * the crew room. Leaving it runs SKY_CH6_ADDRESS_EVENT (SKY_CH3_ADDRESS). */
static const struct ScriptCommand s_script_SKY_CH6_MORNING[] = {
    DEBUGINFO_O(6000),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH6, 1, 0),      /* c00a0201: the card, the morning (the save) */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_CREW_ROOM_CH3, 2),
};

/* Leaving the crew room on a chapter 6 morning (SKY_CH3_ADDRESS from (7, 0)):
 * EVENT_M06_01 at (7, 0); EVENT_M06_03, then EVENT_M06_04 the morning after,
 * at (7, 2); EVENT_M06_05 at (7, 5); any other morning the address. Then free
 * roam on B2F (EoS ExecuteStationCommon(G01P04A, 1)). */
static const struct ScriptCommand s_script_SKY_CH6_ADDRESS[] = {
    DEBUGINFO_O(6001),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_ADDRESS, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_MORNING, 0),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 7, 0, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 7, 2, /* to label */ 2),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 7, 3, /* to label */ 2),   /* (the café opened: sky_cafe_events.h) */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 7, 5, /* to label */ 5),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 2, 0),            /* c00a0101: the morning address (gs182) */
  LABEL(9),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN: camera_MoveDefault(1.5) */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),
  LABEL(1),   /* EoS EVENT_M06_01 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6, 2, 0),            /* m06a0101 (7, 1): the expedition */
    JUMP_LABEL(9),
  LABEL(2),
    JUMPIF_ARRAY(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH6_FLAG_JOBS, /* to label */ 4),
    /* EoS EVENT_M06_03 */
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH6_FLAG_JOBS, 1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 2, 0),            /* c00a0101: the morning address (gs182) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6, 6, 0),            /* m06a0301: "Today again..." */
    JUMP_LABEL(9),
  LABEL(4),   /* EoS EVENT_M06_04 */
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH6_FLAG_JOBS, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 2, 0),            /* c00a0101: the morning address (gs182) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6, 7, 0),            /* m06a0401 (7, 4) / (7, 5): Loudred's sentry duty */
  LABEL(6),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 7, 5, /* to label */ 7),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CROSS_SECTION_CH6, 8, 0),  /* m06a0402: the explanation */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6, 9, 0),            /* m06a0403: understood? ((7, 5)) */
    JUMP_LABEL(6),
  LABEL(7),
    JUMP_SCRIPT(SKY_SENTRY_DUTY_EVENT),                         /* EoS HA_MIHARIBAN: the mini-game, the results, the day's end */
  LABEL(5),   /* EoS EVENT_M06_05 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6, 10, 0),           /* m06a0501 (7, 6): Team Skull joins */
    JUMP_LABEL(9),
};

/* EoS EVENT_M06_02 (the way up to B1F at (7, 1): free roam on B2F, gs181's
 * trigger in front of the ladder): Chimecho and the partner at the boards
 * (m06a0201: (7, 2)), the memory of Koffing and Zubat in the Beach Cave pit
 * (m01d0712), Team Skull (m06a0203); then free roam on B1F. */
static const struct ScriptCommand s_script_SKY_CH6_B1F[] = {
    DEBUGINFO_O(6002),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH6, 3, 0),            /* m06a0201 (7, 2) */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_CAVE_PIT_CH6, 4, 0),       /* m01d0712: "Your victory was a fluke!" */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH6, 5, 0),            /* m06a0203: Team Skull */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B1F_CH3),
};

/* EoS EVENT_M00_02: the Swap Shop's opening (m00p0201), then the free roam */
static const struct ScriptCommand s_script_SKY_SWAP_OPEN[] = {
    DEBUGINFO_O(6005),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH3, 76, 0),
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),
};

/* make DEBUG_BOOT_EVENT=SKY_CH6_START: chapter 6 from its start (scenario
 * (7, 0), as after chapter 5's night): the morning (the card). */
static const struct ScriptCommand s_script_SKY_CH6_START[] = {
    DEBUGINFO_O(6003),
    SCENARIO_CALC(SCENARIO_MAIN,  7,  0),
    JUMP_SCRIPT(SKY_CH6_MORNING_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_CH6_SENTRY_START: the third morning (7, 2) after
 * EVENT_M06_03 (SKY_CH6_FLAG_JOBS), leaving the crew room: EVENT_M06_04 (the
 * sentry duty, its results, the day's end), then the morning at (7, 5) and
 * EVENT_M06_05 (Team Skull joins) when the team leaves the crew room. */
static const struct ScriptCommand s_script_SKY_CH6_SENTRY_START[] = {
    DEBUGINFO_O(6004),
    SCENARIO_CALC(SCENARIO_MAIN,  7,  2),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH6_FLAG_JOBS, 1),
    JUMP_SCRIPT(SKY_CH6_ADDRESS_EVENT),
};
