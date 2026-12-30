/*
 * Explorers of Sky demake, chapter 6b (EoS's M07 scripts: the Perfect Apples,
 * Apple Woods; the second half of EoS's in-game chapter 6, "Team Skull":
 * documentation/Features/SkyChapter6b.md, "What plays"): EoS's coroutines
 * EVENT_M07_01_02 .. EVENT_M07_14 (SCRIPT/COMMON/unionall.ssb) as the event
 * scripts that run the scenes on chapter 6b's station gs186
 * (events/sky/scenes/sky_d05p01_scenes.scene), on chapter 2's gs180 (dinner's
 * call, the good night) and chapter 3's gs181 (the mornings, the free roam).
 * In Red's chapter 8 event slots (EVENT_M01E07A_*; include/sky_story.h).
 * Included by src/data/ground/ground_event_data.h in its sky-only block,
 * after sky_ch6_events.h.
 *
 * gs186's groups: 1 m07a0101, 2 m07a0201, 3 c00a0801 (sector 2: the morning
 * address of these days), 4 m07a0301, 5 m07a1401, 6 m07a0401, 7 m07a0601,
 * 8 m07a0501, 9 c00a0901 (sector 1: no dinner), 10 m07a0701, 11 m07a0801,
 * 12 m07a0901, 13 m07a1001, 14 m07a1101, 15 m07a1201, 16 m07a1301,
 * 17 m07a1302, 18 c00a0901 (sector 0: dinner with Team Skull).
 *
 * Apple Woods is Red's Silent Chasm (SCRIPT_DUNGEON_SILENT_CHASM,
 * DUNGEON_ENTER 6). After it GETOUT_M01E04A (the sky version, in
 * ground_event_data.h) runs, at scenario (8, 1)-(8, 2):
 * STARTMODE_DUNGEON_WON -> SKY_APPLE_WOODS_CLEARED_EVENT (EoS EVENT_M07_07_12),
 * anything else -> SKY_APPLE_WOODS_FAINTED_EVENT (EoS EVENT_M07_05).
 */

/* (8, 0): EoS EVENT_M07_01_02, after chapter 6's last day ((7, 6): EoS's
 * EVENT_DIVIDE before dinner): dinner with Team Skull (m07a0101), the good
 * night (chapter 2's c00a0301), Team Skull's plotting in the dark (m07a0201),
 * the morning (c00a0201, the save); then free roam in the crew room. Leaving
 * it runs SKY_CH6B_ADDRESS_EVENT (SKY_CH3_ADDRESS). */
static const struct ScriptCommand s_script_SKY_CH6B_EVENING[] = {
    DEBUGINFO_O(7000),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL_CH6B, 1, 0),      /* m07a0101: dinner with Team Skull */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT, 24, 0),   /* c00a0301: good night (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH6B, 2, 0),      /* m07a0201: Team Skull goes looking */
    SKY_CH4_MORNING_ROWS,                                       /* c00a0201: the morning (gs181) */
};

/* Leaving the crew room on a chapter 6b morning (SKY_CH3_ADDRESS from (8, 0)):
 * EVENT_M07_03 at (8, 0) (the address, Chatot's errand: (8, 1); out at the
 * guild's gate); EVENT_M07_14 at (8, 1) / (8, 2) (the address, "bring back
 * some Perfect Apples today"); EVENT_M07_13 at (8, 3) (the address, the
 * crew's apples: (8, 4)); any other day EoS's EVENT_HA_CHO_DO (the address).
 * Then free roam on B2F. */
static const struct ScriptCommand s_script_SKY_CH6B_ADDRESS[] = {
    DEBUGINFO_O(7001),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_ADDRESS, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_MORNING, 0),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 3, /* to label */ 3),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6B, 3, 0),            /* c00a0801: the morning address */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 0, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 1, /* to label */ 2),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 2, /* to label */ 2),
  LABEL(9),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN: camera_MoveDefault(1.5) */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),
  LABEL(1),   /* EoS EVENT_M07_03 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6B, 4, 0),            /* m07a0301 (8, 1): the Perfect Apples */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_ENTRANCE_DAY, 1),           /* EoS main_EnterGround(LEVEL_G01P01A) */
  LABEL(2),   /* EoS EVENT_M07_14 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6B, 5, 0),            /* m07a1401: "bring back some Perfect Apples today" */
    JUMP_LABEL(9),
  LABEL(3),   /* EoS EVENT_M07_13 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH6B, 16, 0),           /* m07a1301: "give up on the expedition" */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH6B, 17, 0),     /* m07a1302 (8, 4): the crew's apples */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_B2F_CH3, 2),                /* EoS main_EnterGround(LEVEL_G01P04A): in from the crew room (the scene's own place is in the crew room) */
};

/* The crossroads' "Apple Woods" (EoS ENTER_SCENARIO_DUNGEON): at (8, 1) EoS
 * EVENT_M07_04 (m07a0401: (8, 2), into the dungeon), at (8, 2) EVENT_M07_06
 * (m07a0601); later a plain run. */
static const struct ScriptCommand s_script_SKY_APPLE_WOODS_ENTER[] = {
    DEBUGINFO_O(7002),
    SET_PLACE_MODE(1),
    BGM_FADEOUT(60),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 1, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 2, /* to label */ 2),
    CMD_UNK_AF(RESCUE_DUNGEON_SILENT_CHASM, TRUE),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_SILENT_CHASM),
    HALT,
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_APPLE_WOODS, 6, 0),              /* m07a0401 (8, 2): into Apple Woods */
    HALT,
  LABEL(2),
    EXECUTE_SUBSTATION(MAP_SKY_APPLE_WOODS, 7, 0),              /* m07a0601: into Apple Woods */
    HALT,
};

/* EoS EVENT_M07_07_12 (Apple Woods cleared), its first part: the Perfect
 * Apples and Team Skull's gas (m07a0701: (8, 3)), which ends with EoS's
 * compulsory save ($SCENARIO_MAIN_BIT_FLAG[8], SKY_CH6B_FLAG_RETURN); then
 * SKY_CH6B_RETURN_EVENT. */
static const struct ScriptCommand s_script_SKY_APPLE_WOODS_CLEARED[] = {
    DEBUGINFO_O(7003),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_SILENT_CHASM),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_APPLE_WOODS_DEPTHS, 10, 0),      /* m07a0701 (8, 3): the Perfect Apples, the save */
    JUMP_SCRIPT(SKY_CH6B_RETURN_EVENT),
};

/* EoS EVENT_M07_07_12 after its save (COMPULSORY_SAVE_POINT 4: Continue goes
 * on here): back at the guild empty-handed (m07a0801), dinner (m07a0901),
 * Wigglytuff's outburst (m07a1001), the crew room (m07a1101), the night
 * (m07a1201); then EoS's EVENT_HA_KI: the morning. */
static const struct ScriptCommand s_script_SKY_CH6B_RETURN[] = {
    DEBUGINFO_O(7007),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH6B_FLAG_RETURN, 0),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH6B, 11, 0),           /* m07a0801: back without them */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL_CH6B, 12, 0),     /* m07a0901: dinner */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH6B, 13, 0), /* m07a1001: Wigglytuff */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH6B, 14, 0),     /* m07a1101 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH6B, 15, 0), /* m07a1201: the night */
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SKY_CH4_MORNING_ROWS,                                       /* EoS EVENT_HA_KI: the morning (gs181) */
};

/* EoS EVENT_M07_05 (fainted in Apple Woods, or left it early): m07a0501,
 * "Dinner's on!" (chapter 2's c00a0501), no dinner (c00a0901 sector 1), the
 * good night, the morning. */
static const struct ScriptCommand s_script_SKY_APPLE_WOODS_FAINTED[] = {
    DEBUGINFO_O(7004),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH6B, 8, 0),            /* m07a0501 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501: "Dinner's on!" (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL_CH6B, 9, 0),      /* c00a0901 (sector 1): no dinner */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT, 24, 0),   /* c00a0301: good night (gs180) */
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SKY_CH4_MORNING_ROWS,
};

/* make DEBUG_BOOT_EVENT=SKY_CH6B_START: chapter 6b from its start (scenario
 * (8, 0), as after chapter 6's last day). */
static const struct ScriptCommand s_script_SKY_CH6B_START[] = {
    DEBUGINFO_O(7005),
    SCENARIO_CALC(SCENARIO_MAIN,  8,  0),
    JUMP_SCRIPT(SKY_CH6B_EVENING_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT: the crossroads' free roam at
 * (8, 7), after the café's story and its party (Spinda's Café's stairs, the list's Hot Spring). */
static const struct ScriptCommand s_script_SKY_FREE_ROAM_DEBUG[] = {
    DEBUGINFO_O(7008),
#if !defined(DEBUG_BOOT_SCENARIO) && !defined(DEBUG_BOOT_RUNTIME)   /* (make DEBUG_BOOT_SCENARIO=M,S: that scenario's free roam) */
    SCENARIO_CALC(SCENARIO_MAIN,  8,  7),
#endif
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS, 1),
};

/* make DEBUG_BOOT_EVENT=SKY_APPLE_WOODS_DEBUG_EVENT: into Apple Woods at
 * (8, 2), as after m07a0401. */
static const struct ScriptCommand s_script_SKY_APPLE_WOODS_DEBUG[] = {
    DEBUGINFO_O(7006),
    SCENARIO_CALC(SCENARIO_MAIN,  8,  2),
    CMD_UNK_AF(RESCUE_DUNGEON_SILENT_CHASM, TRUE),
    NEXT_DUNGEON(0, SCRIPT_DUNGEON_SILENT_CHASM),
    RET,
};
