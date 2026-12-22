/*
 * Explorers of Sky demake, chapter 10 (EoS's M11 scripts, "Dusknoir":
 * documentation/Features/SkyChapter10.md, "What plays"): EoS's coroutines
 * EVENT_M11_01 .. EVENT_M11_06_07 (SCRIPT/COMMON/unionall.ssb) as the event
 * scripts that run the scenes on chapter 10's station gs190
 * (events/sky/scenes/sky_d06p03_scenes.scene), with chapter 3's and 2's
 * mornings, addresses and dinners (gs181, gs180) and the guild's free roam
 * (gs181). In Red's slots EVENT_M01E09A_L013 .. EVENT_M01E10A_L002
 * (include/sky_story.h). Included by src/data/ground/ground_event_data.h in
 * its sky-only block, after sky_ch9_events.h.
 *
 * gs190's groups: 1 m11a0101 (the card), 2 m11a0201 (the address's news:
 * (12, 1)), 3 m11a0301 (the night: (12, 2)), 4 m11a0303 (the gate at night),
 * 5 m11a0401 ((12, 3)), 6 m11a0501 (Dusknoir in Treasure Town: (12, 4)),
 * 7 m11a0502, 8 m11a0601 (dinner with Dusknoir), 9-14 m11a0702 .. m11a0707
 * (the night, the dream: (13, 0)), 15 m11d0512 (a flashback EoS plays later).
 *
 * SKY_DAY_END (sky_ch4_events.h) goes on with SKY_CH10_DAY_END_EVENT at (12, 1)
 * (EoS EVENT_M11_03) and (12, 4) (EVENT_M11_06_07).
 */

/* (12, 0): EoS EVENT_M11_01, after m10a1213: the card ("Dusknoir"), the
 * crew room (m11a0101: the morning address is due); then the free roam in
 * the crew room. Leaving it runs SKY_CH10_ADDRESS_EVENT (SKY_CH3_ADDRESS). */
static const struct ScriptCommand s_script_SKY_CH10_ARRIVAL[] = {
    DEBUGINFO_O(11000),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH10, 1, 0),     /* m11a0101: the card */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_CREW_ROOM_CH3, 2),
};

/* Leaving the crew room on a morning of chapters 10, 10b and 11 (SKY_CH3_ADDRESS
 * from (12, 0); EoS G01P07A enter01's MAIN11 .. MAIN13 cases): the morning
 * address (c00a0101), then
 *   (12, 0): EoS EVENT_M11_02 (m11a0201: (12, 1)); (12, 2): EVENT_M11_04
 *   (m11a0401: (12, 3));
 *   (13, 0): EVENT_M12_01 (m12a0101: (13, 1), the gate: m12a0102);
 *   (13, 2) .. (13, 4): EVENT_M12_03B (m12a0302);
 *   (14, 2): (14, 3); (14, 4): EVENT_M13_05B (m13a0502); (14, 5): EVENT_M13_09
 *   (SKY_CH11_VISION_EVENT, without the address); (14, 6) and (15, 0) ..
 *   (15, 3): EVENT_M14_02B (m14a0202, without the address); (15, 4)
 *   (chapter 12: the teams set out): (16, 0) and the address;
 * any other day the address alone (EoS EVENT_HA_CHO). Then the free roam on
 * B2F (or at the gate after m12a0102). */
static const struct ScriptCommand s_script_SKY_CH10_ADDRESS[] = {
    DEBUGINFO_O(11001),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_ADDRESS, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_MORNING, 0),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 14, 5, /* to label */ 6),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 15, 3, /* to label */ 10),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 14, 5, /* to label */ 8),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH3, 21, 0),           /* c00a0101: the morning address (gs181) */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 14, 2, /* to label */ 7),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 14, 4, /* to label */ 5),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 12, 0, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 12, 2, /* to label */ 2),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 13, 0, /* to label */ 3),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 13, 2, /* to label */ 4),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 13, 3, /* to label */ 4),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 13, 4, /* to label */ 4),
    JUMP_LABEL(9),
  LABEL(3),   /* EoS EVENT_M12_01 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH10B, 1, 0),           /* m12a0101 (13, 1): Amp Plains */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_ENTRANCE_DAY_CH10B, 2, 0),  /* m12a0102: the gate */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_ENTRANCE_DAY),           /* EoS main_SetGround(LEVEL_G01P01A) */
  LABEL(4),   /* EoS EVENT_M12_03B */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH10B, 5, 0),           /* m12a0302 */
    JUMP_LABEL(9),
  LABEL(6),   /* EoS EVENT_M13_09: no address */
    JUMP_SCRIPT(SKY_CH11_VISION_EVENT),
  LABEL(10),  /* EoS HANYOU_CHOUREI from (15, 4) (chapter 12): (15, 4) becomes (16, 0); the address */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 15, 4, /* to label */ 11),
    SCENARIO_CALC(SCENARIO_MAIN, 16, 0),
  LABEL(11),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH3, 21, 0),           /* c00a0101: the morning address (gs181) */
    JUMP_LABEL(9),
  LABEL(8),   /* EoS EVENT_M14_02B at (14, 6) and (15, 0)-(15, 3): m14a0202, no address */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH11, 21, 0),          /* m14a0202 */
    JUMP_LABEL(9),
  LABEL(7),   /* EoS MAIN13_CHOUREI at (14, 2): the address alone, (14, 3) */
    SCENARIO_CALC(SCENARIO_MAIN, 14, 3),
    JUMP_LABEL(9),
  LABEL(5),   /* EoS EVENT_M13_05B */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH11, 9, 0),           /* m13a0502 */
    JUMP_LABEL(9),
  LABEL(1),   /* EoS EVENT_M11_02 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH10, 2, 0),           /* m11a0201 (12, 1) */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_B2F_CH3, 5),                /* where m11a0201 leaves them (EoS m22, m23) */
  LABEL(2),   /* EoS EVENT_M11_04 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH10, 5, 0),           /* m11a0401 (12, 3) */
  LABEL(9),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),                /* EoS main_SetGround(LEVEL_G01P04A) */
};

/* EoS EVENT_M11_05 (on the way to Treasure Town's west side at (12, 3): EoS
 * T01P01A enter02, H01P99A enter01): Dusknoir comes to town (m11a0501:
 * (12, 4)), the guild (m11a0502); then the free roam on B2F. */
static const struct ScriptCommand s_script_SKY_CH10_TOWN[] = {
    DEBUGINFO_O(11002),
    SET_PLACE_MODE(1),
    BGM_FADEOUT(30),
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_WEST_CH10, 6, 0),  /* m11a0501 (12, 4): Dusknoir */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH10, 7, 0),           /* m11a0502 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_B2F_CH3, 6),                /* EoS main_SetGround(LEVEL_G01P04A): where m11a0502 leaves them */
};

/* The days' ends of chapter 10 (from SKY_DAY_END, sky_ch4_events.h):
 *   (12, 1): EoS EVENT_M11_03: dinner (c00a0501, c00a0601), the night
 *     (m11a0301: (12, 2)), the gate at night (m11a0303), the morning (c00a0201);
 *   (12, 4): EoS EVENT_M11_06_07: dinner with Dusknoir (m11a0601), the night
 *     and the dream (m11a0702 .. m11a0707: (13, 0)); then EVENT_DIVIDE: our
 *     chapter 10b's first morning (EoS EVENT_HA_KI: c00a0201). */
static const struct ScriptCommand s_script_SKY_CH10_DAY_END[] = {
    DEBUGINFO_O(11004),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501: "Dinner's on!" (gs180) */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 12, 4, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601: dinner (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH10, 3, 0), /* m11a0301 (12, 2) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_ENTRANCE_NIGHT, 4, 0),     /* m11a0303: the gate at night */
    SKY_CH4_MORNING_ROWS,                                       /* c00a0201: the morning (gs181) */
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL_CH10, 8, 0),     /* m11a0601: dinner with Dusknoir */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH10, 9, 0), /* m11a0702 */
    EXECUTE_SUBSTATION(MAP_SKY_TIME_FLOW_CH10, 10, 0),          /* m11a0703 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH10, 11, 0), /* m11a0704 */
    EXECUTE_SUBSTATION(MAP_SKY_STEAM_CAVE_PEAK_CH10, 12, 0),    /* m11a0705 */
    EXECUTE_SUBSTATION(MAP_SKY_FOGBOUND_LAKE_CH10, 13, 0),      /* m11a0706 */
    EXECUTE_SUBSTATION(MAP_SKY_GROVYLE_CLOSEUP_CH10, 14, 0),    /* m11a0707: the dream (13, 0) */
    SCENARIO_CALC(SCENARIO_MAIN, 13, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SKY_CH4_MORNING_ROWS,                                       /* EoS EVENT_HA_KI at (13, 0): the morning (gs181) */
};

/* m11d0512 is a flashback EoS plays in a later chapter, after the demo's
 * end; for the debug menu's Scenes (tools/make_sky_debug_scenes.py). */
UNUSED static const struct ScriptCommand s_script_SKY_CH10_FLASHBACKS[] = {
    DEBUGINFO_O(11010),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_WEST_CH10, 15, 0), /* m11d0512 */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),
};

/* make DEBUG_BOOT_EVENT=SKY_CH10_START: chapter 10 from its start ((12, 0),
 * as after m10a1213). */
static const struct ScriptCommand s_script_SKY_CH10_START[] = {
    DEBUGINFO_O(11003),
    SCENARIO_CALC(SCENARIO_MAIN, 12,  0),
    JUMP_SCRIPT(SKY_CH10_ARRIVAL_EVENT),
};
