/*
 * Explorers of Sky demake, chapter 7 (EoS's M08 scripts, "The Guild's Big
 * Expedition": documentation/Features/SkyChapter7.md, "What plays"): EoS's
 * coroutines EVENT_M08_01_02 .. EVENT_M08_13 (SCRIPT/COMMON/unionall.ssb) as
 * the event scripts that run the scenes on chapter 7's station gs187
 * (events/sky/scenes/sky_d05p02_scenes.scene), and chapter 3's gs181 (the
 * mornings, the free roam, the camps). In Red's slots EVENT_M01E07B_L003 ..
 * EVENT_M01E08A_L005 (include/sky_story.h). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch6b_events.h.
 *
 * gs187's groups: 1 m08a0101, 2 m08a0102, 3 m08a0202, 4 m08a0203, 5 m08a0301,
 * 6 m08a0401 (also in Chatot's talk on B2F), 7 m08a0501, 8 m08a0502,
 * 9 m08a0503, 10 m08a0601 (the card), 11 m08a0602, 12 m08a0603, 13 m08a0701,
 * 14 m08a0801, 15 m08a0901, 16 m08a1001, 17 m08a1002, 18 m08a1003,
 * 19 m08a1101, 20 m08b1201, 21 m08b1301.
 *
 * The dungeons are Red's script dungeons MT_THUNDER (Craggy Coast, EoS 8),
 * MT_THUNDER_PEAK (Side Path, 9), GREAT_CANYON (Mt. Horn, 10) and LAPIS_CAVE
 * (Rock Path, 11): DUNGEON_ENTER 7-10. After each SKY_CH7_GETOUT_EVENT runs
 * (src/code_80A26CC.c).
 */

/* The camps' free roam (gs181 groups 67 and 68), from entry 1. Faded out
 * first (EoS's CORO_EVENT_END_FREE does): the camp is another map id of the
 * same art, and its tiles would be seen loading over the scene's last view. */
#define SKY_CH7_COAST_CAMP                                               \
    SKY_SEND_EXTRA_HOME(),                                            \
    FADE_OUT(TRUE, 15),                                                  \
    SKY_CH3_FREE_ROAM(MAP_SKY_CRAGGY_COAST_CH3, 1)
#define SKY_CH7_HORN_CAMP                                                \
    SKY_SEND_EXTRA_HOME(),                                            \
    FADE_OUT(TRUE, 15),                                                  \
    SKY_CH3_FREE_ROAM(MAP_SKY_MT_HORN_CH3, 1)

/* (9, 0): EoS EVENT_M08_01_02, after chapter 6b's last day: Chatot's
 * announcement at dinner (m08a0101), the crew room at night (m08a0102),
 * Grovyle at the second Time Gear (m08a0202, m08a0203), the morning
 * (c00a0201, the save); then free roam in the crew room. Leaving it runs
 * SKY_CH7_ADDRESS_EVENT (SKY_CH3_ADDRESS). */
static const struct ScriptCommand s_script_SKY_CH7_EVENING[] = {
    DEBUGINFO_O(8000),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL_CH7, 1, 0),      /* m08a0101: the expedition's members */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH7, 2, 0), /* m08a0102 */
    EXECUTE_SUBSTATION(MAP_SKY_TIME_GEAR_LAKE_CH7, 3, 0),       /* m08a0202: Grovyle */
    EXECUTE_SUBSTATION(MAP_SKY_GROVYLE_CLOSEUP_CH7, 4, 0),      /* m08a0203 */
    SKY_CH4_MORNING_ROWS,                                       /* c00a0201: the morning (gs181) */
};

/* Leaving the crew room on a chapter 7 morning (SKY_CH3_ADDRESS from (9, 0)):
 * EVENT_M08_03 at (9, 0) (the morning address, the day to get ready: (9, 1));
 * any other day chapter 6b's (the address, EoS EVENT_HA_CHO_DO). Then free
 * roam on B2F, where Chatot asks whether the team is ready (EoS EVENT_M08_04,
 * in his talk: gs181's g1_talk_um0801). */
static const struct ScriptCommand s_script_SKY_CH7_ADDRESS[] = {
    DEBUGINFO_O(8001),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 9, 0, /* to label */ 1),
    JUMP_SCRIPT(SKY_CH6B_ADDRESS_EVENT),
  LABEL(1),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_ADDRESS, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_MORNING, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH7, 5, 0),            /* m08a0301 (9, 1) */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),                /* EoS main_SetGround(LEVEL_G01P04A) */
};

/* EoS EVENT_M08_05_06 (Chatot's "Yes" at (9, 1)), up to its save: the
 * briefing (m08a0501), the way on the world map (m08a0502), the two teams
 * and EoS's compulsory save (m08a0503: SKY_CH7_FLAG_SET_OUT); then
 * SKY_CH7_SET_OUT_EVENT. */
static const struct ScriptCommand s_script_SKY_CH7_DEPART[] = {
    DEBUGINFO_O(8002),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH7_FLAG_DEPART, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH7, 7, 0),            /* m08a0501: the briefing */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_CH7, 8, 0),            /* m08a0502 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH7, 9, 0),            /* m08a0503: the save */
    JUMP_SCRIPT(SKY_CH7_SET_OUT_EVENT),
};

/* EoS EVENT_M08_05_06 after its save (Continue goes on here): the card
 * (m08a0601, "The Guild's Big Expedition"), the world map (m08a0602), the
 * team at Craggy Coast (m08a0603: Craggy Coast or Side Path, (9, 2), into the
 * dungeon); "Not yet" leaves the team at the camp. */
static const struct ScriptCommand s_script_SKY_CH7_SET_OUT[] = {
    DEBUGINFO_O(8003),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH7_FLAG_SET_OUT, 0),
    SKY_SEND_EXTRA_HOME(),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_CRAGGY_COAST_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 1),
    EXECUTE_SUBSTATION(MAP_SKY_CRAGGY_COAST, 10, 0),            /* m08a0601: the card */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_CH7, 11, 0),           /* m08a0602 */
    EXECUTE_SUBSTATION(MAP_SKY_CRAGGY_COAST, 12, 0),            /* m08a0603: which way? */
    SKY_CH7_COAST_CAMP,
};

/* The coast camp's way on (EoS um0801 -> EVENT_M08_09: m08a0901, "Which way
 * should we go?"); "Not yet" goes back to the camp. */
static const struct ScriptCommand s_script_SKY_COAST_CHOICE[] = {
    DEBUGINFO_O(8004),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_CRAGGY_COAST, 15, 0),            /* m08a0901 */
    SKY_CH7_COAST_CAMP,                                         /* EoS CORO_EVENT_END_FREE */
};

/* Mt. Horn's camp's way on (EoS um0801 -> EVENT_M08_13: m08b1301: Mt. Horn
 * or Rock Path, (9, 5)). */
static const struct ScriptCommand s_script_SKY_HORN_CHOICE[] = {
    DEBUGINFO_O(8005),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_MT_HORN, 21, 0),                 /* m08b1301 */
    SKY_CH7_HORN_CAMP,
};

/* After one of chapter 7's dungeons (EoS's dungeon-result cases 8-11, and
 * EVENT_DIVIDE's MAIN08_RETRY01/02 after a faint):
 *   Craggy Coast cleared: EVENT_M08_10 (m08a1001: (9, 4), the world map
 *     m08a1002, m08a1003), then Mt. Horn's camp;
 *   Side Path cleared: the first time EVENT_M08_07 (m08a0701: (9, 3)), then
 *     the coast camp;
 *   Mt. Horn cleared: (10, 0), EoS's chapter 9 (sky_ch8_events.h);
 *   Rock Path cleared: the first time EVENT_M08_11 (m08a1101: (9, 6)), then
 *     Mt. Horn's camp;
 *   fainted (or left early): EVENT_M08_08 (m08a0801) at the coast,
 *     EVENT_M08_12 (m08b1201) at Mt. Horn.
 * Any other dungeon: the day ends. */
static const struct ScriptCommand s_script_SKY_CH7_GETOUT[] = {
    DEBUGINFO_O(8006),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 9, 0, /* to label */ 9),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 9, 9, /* to label */ 9),
    SET_PLACE_MODE(1),
    CJUMP_VAR(DUNGEON_ENTER),
    COND_EQUAL(7, /* to label */ 1),
    COND_EQUAL(8, /* to label */ 2),
    COND_EQUAL(9, /* to label */ 3),
    COND_EQUAL(10, /* to label */ 4),
  LABEL(9),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
  LABEL(1),   /* Craggy Coast */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 11),
  LABEL(5),   /* EVENT_M08_08 */
    EXECUTE_SUBSTATION(MAP_SKY_CRAGGY_COAST, 14, 0),            /* m08a0801 */
    SKY_CH7_COAST_CAMP,
  LABEL(11),  /* EVENT_M08_10 */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MT_THUNDER),
    CMD_UNK_AF(RESCUE_DUNGEON_GREAT_CANYON, TRUE),
    CMD_UNK_AF(RESCUE_DUNGEON_LAPIS_CAVE, TRUE),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_MT_HORN_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 1),
    EXECUTE_SUBSTATION(MAP_SKY_MT_HORN, 16, 0),                 /* m08a1001 (9, 4) */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_CH7, 17, 0),           /* m08a1002 */
    EXECUTE_SUBSTATION(MAP_SKY_MT_HORN, 18, 0),                 /* m08a1003 */
    SKY_CH7_HORN_CAMP,
  LABEL(2),   /* Side Path */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 12),
    JUMP_LABEL(5),
  LABEL(12),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 9, 2, /* to label */ 13),
    EXECUTE_SUBSTATION(MAP_SKY_CRAGGY_COAST, 13, 0),            /* m08a0701 (9, 3) */
  LABEL(13),
    SKY_CH7_COAST_CAMP,
  LABEL(3),   /* Mt. Horn */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 14),
  LABEL(6),   /* EVENT_M08_12 */
    EXECUTE_SUBSTATION(MAP_SKY_MT_HORN, 20, 0),                 /* m08b1201 */
    SKY_CH7_HORN_CAMP,
  LABEL(14),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_GREAT_CANYON),
    SCENARIO_CALC(SCENARIO_MAIN, 10, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMP_SCRIPT(SKY_CH8_ARRIVAL_EVENT),                         /* EoS EVENT_M09_01 (sky_ch8_events.h) */
  LABEL(4),   /* Rock Path */
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 15),
    JUMP_LABEL(6),
  LABEL(15),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 9, 5, /* to label */ 16),
    EXECUTE_SUBSTATION(MAP_SKY_MT_HORN, 19, 0),                 /* m08a1101 (9, 6) */
  LABEL(16),
    SKY_CH7_HORN_CAMP,
};

/* make DEBUG_BOOT_EVENT=SKY_CH7_START: chapter 7 from its start (scenario
 * (9, 0), as after chapter 6b's last day). */
static const struct ScriptCommand s_script_SKY_CH7_START[] = {
    DEBUGINFO_O(8007),
    SCENARIO_CALC(SCENARIO_MAIN,  9,  0),
    JUMP_SCRIPT(SKY_CH7_EVENING_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_COAST_CAMP_DEBUG_EVENT: the coast camp at (9, 2),
 * as after m08a0603's "Not yet". */
static const struct ScriptCommand s_script_SKY_COAST_CAMP_DEBUG[] = {
    DEBUGINFO_O(8008),
    SCENARIO_CALC(SCENARIO_MAIN,  9,  2),
    CMD_UNK_AF(RESCUE_DUNGEON_MT_THUNDER, TRUE),
    SKY_CH7_COAST_CAMP,
};

/* make DEBUG_BOOT_EVENT=SKY_HORN_CAMP_DEBUG_EVENT: Mt. Horn's camp at (9, 4),
 * as after Craggy Coast. */
static const struct ScriptCommand s_script_SKY_HORN_CAMP_DEBUG[] = {
    DEBUGINFO_O(8009),
    SCENARIO_CALC(SCENARIO_MAIN,  9,  4),
    CMD_UNK_AF(RESCUE_DUNGEON_GREAT_CANYON, TRUE),
    SKY_CH7_HORN_CAMP,
};
