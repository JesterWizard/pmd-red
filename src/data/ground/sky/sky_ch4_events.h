/*
 * Explorers of Sky demake, chapter 4's flow (documentation/Features/SkyChapter4.md,
 * "What plays"): EoS's coroutines EVENT_HA_YU_KI (the end of a day), EVENT_M04_01,
 * EVENT_M04_02_03 and HA_MIHARIBAN (SCRIPT/COMMON/unionall.ssb) as the event
 * scripts that run the scenes on chapter 4's station gs182
 * (events/sky/scenes/sky_d03p01_scenes.scene), on chapter 3's gs181 (the
 * mornings, the address, the free roam) and on chapter 2's gs180 (dinner, the
 * good night). Included by src/data/ground/ground_event_data.h in its sky-only
 * block, after sky_ch3_events.h.
 *
 * gs182's groups: 1 c00a0201 (the card at (5, 0)), 2 c00a0101 (sector 2),
 * 3 m04a0101, 4 m02d0112, 5 m04a0103, 6 m04a0104, 7 m04a0105, 8 m04a0106,
 * 9 m04a0201, 10 m04a0301, 11 m04a0302, 12 c00a1701 (G01P04A: a later sentry
 * duty's results), 13 c00a1501 (G01P04A: Chatot's assignment for the day).
 *
 * The days: after chapter 3's dream (scenario (4, 7)) every return from a
 * dungeon ends the day (EoS EVENT_HA_YU_KI): dinner, the good night, the next
 * morning. The morning after the third cleared job (CLEAR_COUNT, counted when
 * a job is done in the dungeon: src/dungeon_jobs.c) is (5, 0), chapter 4's
 * card. From (5, 5) the second cleared job leads straight to (6, 0), where
 * EoS's chapter 5 starts (sky_ch5_events.h).
 */

/* EoS EVENT_HA_KI's morning (c00a0201 on gs181: the save), then free roam in
 * the crew room, from the hero's bed. */
#define SKY_CH4_MORNING_ROWS                                             \
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),  \
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),                       \
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH3, 20, 0),              \
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_CREW_ROOM_CH3, 2)

/* The morning after chapter 3's dream (m03a1314: EoS EVENT_M03_10_13 sets
 * $SCENARIO_MAIN_BIT_FLAG[10] and jumps to EVENT_HA_KI): the next morning at
 * (4, 7), its save; then the days of jobs. Chatot's assignment is due when the
 * team leaves the crew room (SKY_CH4_FLAG_ASSIGNMENT). */
static const struct ScriptCommand s_script_SKY_NEXT_MORNING[] = {
    DEBUGINFO_O(4060),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_DONE, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 1),
    SKY_CH4_MORNING_ROWS,
};

/* EoS EVENT_HA_YU_KI: a day ends (a dungeon left, the sentry duty done):
 * (4, 7) with three cleared jobs becomes (5, 0) (chapter 4); (5, 5) with two
 * becomes (6, 0), EoS's chapter 5 (sky_ch5_events.h). (EoS sets (5, 6) and jumps
 * back into its checks, whose (5, 6), (5, 7) and (5, 8) cases all pass at once
 * (`case >= 0`): the same day ends at (6, 0). A save at (5, 6)-(5, 8) from an
 * earlier build gets there at its next day's end.) Then dinner (chapter 2's c00a0501, c00a0601), the
 * good night (c00a0301) and the morning: chapter 4's card at (5, 0), or the
 * morning of any day. Before (4, 7) a dungeon's exit goes to EVENT_DIVIDE.
 * The job rewards come first, as in EoS. */
/* EoS's job rewards (SCRIPT/G01P03A/request.ssb): back from a dungeon with
 * jobs done, each one's client thanks the team at the guild's B1F and pays the
 * reward (Officer Magnezone an outlaw's bounty) before the day goes on. gs181's
 * group SKY_JOB_REWARD_GROUP (events/sky/scenes/sky_d02p02_scenes.scene) plays
 * one job a run, as Red's Pelipper Post Office loop did: SCENARIO_SELECT is
 * (56, slot) until SPECIAL_TEXT_UNK_22 (src/textbox.c) finds none left and sets
 * it to (0, 0). A day ended any other way (the sentry duty) has no job done:
 * the group returns at once, nothing is shown. */
#define SKY_JOB_REWARD_ROWS(label)                                                    \
    SCENARIO_CALC(SCENARIO_SELECT, 56, 0),                                            \
  LABEL(label),                                                                       \
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH3, SKY_JOB_REWARD_GROUP, 0),               \
    CJUMP_SCENARIO_0(SCENARIO_SELECT),                                                \
    COND(JUDGE_EQ, 56, label)

static const struct ScriptCommand s_script_SKY_DAY_END[] = {
    DEBUGINFO_O(4061),
    SKY_JOB_REWARD_ROWS(40),
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 4, 7, /* to label */ 0),
    SET_PLACE_MODE(1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 4, 7, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 5, 5, /* to label */ 2),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 5, 6, /* to label */ 3),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 5, 7, /* to label */ 4),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 5, 8, /* to label */ 5),
    /* chapter 6 (sky_ch6_events.h): EoS's (7, 6) case: (8, 0), EVENT_DIVIDE
     * before dinner: EoS's chapter 7, the demo's end */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 7, 6, /* to label */ 14),
    /* chapter 6b's days (sky_ch6b_events.h): scenario 8 */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 7, 9, /* to label */ 15),
    JUMP_LABEL(10),
  LABEL(1),   /* M03_CLEAR00: three jobs cleared -> M04_START */
    JUMPIF(JUDGE_LT, CLEAR_COUNT, 3, /* to label */ 10),
    SCENARIO_CALC(SCENARIO_MAIN, 5, 0),
    JUMP_LABEL(10),
  LABEL(2),   /* LABEL_SET_M04_CLEAR00_END: two more; then EoS's CLEAR01_END,
               * CLEAR02_END and M05_START in the same pass */
    JUMPIF(JUDGE_LT, CLEAR_COUNT, 2, /* to label */ 10),
  LABEL(3),
  LABEL(4),
  LABEL(5),   /* M05_START: EoS's chapter 5 */
    SCENARIO_CALC(SCENARIO_MAIN, 6, 0),
  LABEL(10),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501: "Dinner's on!" (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601: dinner (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT, 24, 0),   /* c00a0301: good night (gs180) */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 6, 0, /* to label */ 11),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 5, 0, /* to label */ 12),
    /* chapter 5's days (a faint in Waterfall Cave): no assignment */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 5, 8, /* to label */ 13),
    /* another day of jobs: EoS sets $SCENARIO_MAIN_BIT_FLAG[10] (Chatot's assignment) */
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 1),
  LABEL(13),
    SKY_CH4_MORNING_ROWS,
  LABEL(11),
    JUMP_SCRIPT(SKY_CH5_MORNING_EVENT),                         /* (6, 0): chapter 5 (sky_ch5_events.h) */
  LABEL(12),
    JUMP_SCRIPT(SKY_CH4_MORNING_EVENT),
  LABEL(14),
    SCENARIO_CALC(SCENARIO_MAIN, 8, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMP_SCRIPT(SKY_CH6B_EVENING_EVENT),                         /* EoS EVENT_M07_01_02 (sky_ch6b_events.h) */
  LABEL(15),
    /* EoS's scenario-8 cases: (8, 6) with a cleared job -> (8, 7); (8, 7) two
     * days -> (8, 8) ($SCENARIO_MAIN_BIT_FLAG[11]); (8, 8) with a cleared job
     * -> (8, 9); (8, 9) -> (9, 0) and EVENT_DIVIDE: EoS's chapter 8
     * (sky_ch7_events.h). (8, 4) and (8, 5) stay, as in EoS: the crossroads
     * steps them (Spinda's Café's story, sky_cafe_events.h; gs181's exits). */
    /* chapter 10 (sky_ch10_events.h): (12, 1) EoS EVENT_M11_03, (12, 4) EVENT_M11_06_07 */
    /* chapter 17 (sky_ch17_events.h): (22, 2)'s night */
    /* the postgame (sky_sea_events.h): EoS EVENT_HA_SAME's days */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 31, /* to label */ 31),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 39, /* to label */ 39),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 52, /* to label */ 29),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 53, /* to label */ 30),
    /* chapter 17 (sky_ch17_events.h): (22, 2)'s night */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 22, 2, /* to label */ 28),
    /* chapter 13 (sky_ch13_events.h): (17, 1) and (17, 3) are its two nights */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 17, 1, /* to label */ 26),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 17, 3, /* to label */ 27),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 12, 1, /* to label */ 25),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 12, 4, /* to label */ 25),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 6, /* to label */ 17),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 7, /* to label */ 18),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 8, /* to label */ 19),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 9, /* to label */ 20),
    /* (9, 0)-(9, 1): a day of jobs before the expedition leaves */
    JUMP_LABEL(21),
  LABEL(25),
    JUMP_SCRIPT(SKY_CH10_DAY_END_EVENT),
  LABEL(26),
    JUMP_SCRIPT(SKY_CH13_NIGHT_EVENT),
  LABEL(27),
    JUMP_SCRIPT(SKY_CH13_CAPTURE_EVENT),
  LABEL(28),
    JUMP_SCRIPT(SKY_CH17_NIGHT_EVENT),
  LABEL(31),
    SCENARIO_CALC(SCENARIO_MAIN, 29, 32),
    JUMP_LABEL(21),
  LABEL(39),
    JUMPIF(JUDGE_LT, CLEAR_COUNT, 1, /* to label */ 21),
    SCENARIO_CALC(SCENARIO_MAIN, 29, 40),
    JUMP_LABEL(21),
  LABEL(29),
    SCENARIO_CALC(SCENARIO_MAIN, 29, 53),
    JUMP_LABEL(21),
  LABEL(30),
    JUMPIF(JUDGE_LT, CLEAR_COUNT, 2, /* to label */ 21),
    SCENARIO_CALC(SCENARIO_MAIN, 29, 54),
    JUMP_LABEL(21),
  LABEL(17),   /* LABEL_SET_M07_CLEAR00_END */
    JUMPIF(JUDGE_LT, CLEAR_COUNT, 1, /* to label */ 21),
    SCENARIO_CALC(SCENARIO_MAIN, 8, 7),
    JUMP_LABEL(21),
  LABEL(18),   /* LABEL_SET_M07_CLEAR01_END */
    JUMPIF_ARRAY(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH6B_FLAG_DAY, /* to label */ 22),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH6B_FLAG_DAY, 1),
    JUMP_LABEL(21),
  LABEL(22),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH6B_FLAG_DAY, 0),
    SCENARIO_CALC(SCENARIO_MAIN, 8, 8),
    JUMP_LABEL(21),
  LABEL(19),   /* LABEL_SET_M07_CLEAR02_END */
    JUMPIF(JUDGE_LT, CLEAR_COUNT, 1, /* to label */ 21),
    SCENARIO_CALC(SCENARIO_MAIN, 8, 9),
    JUMP_LABEL(21),
  LABEL(20),   /* M06_START (EoS's name): (9, 0) */
    SCENARIO_CALC(SCENARIO_MAIN, 9, 0),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMP_SCRIPT(SKY_CH7_EVENING_EVENT),                         /* EoS EVENT_M08_01_02 (sky_ch7_events.h) */
  LABEL(21),
    /* EoS EVENT_HA_YU_KI_DO: dinner with Team Skull (c00a0901 sector 0),
     * none while the Perfect Apples are missing ((8, 1)-(8, 2): sector 1) */
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH4_FLAG_ASSIGNMENT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501: "Dinner's on!" (gs180) */
    JUMPIF_SCENE_LT(SCENARIO_MAIN, 8, 1, /* to label */ 23),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 8, 2, /* to label */ 23),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL_CH6B, 9, 0),      /* c00a0901 (sector 1): no dinner */
    JUMP_LABEL(24),
  LABEL(23),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL_CH6B, 18, 0),     /* c00a0901 (sector 0): dinner */
  LABEL(24),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT, 24, 0),   /* c00a0301: good night (gs180) */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 31, /* to label */ 33),
    SKY_CH4_MORNING_ROWS,
  LABEL(33),
    JUMP_SCRIPT(SKY_SEA_MORNING_EVENT),
  LABEL(0),
    JUMP_SCRIPT(EVENT_DIVIDE),
};

/* (5, 0): EoS c00a0201's chapter 4 card ("The Gatekeepers", over the grate
 * seen from below), "The next morning...", Loudred, the save; then free roam
 * in the crew room. Leaving it runs SKY_CH4_SENTRY_EVENT. */
static const struct ScriptCommand s_script_SKY_CH4_MORNING[] = {
    DEBUGINFO_O(4062),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH4, 1, 0),      /* c00a0201: the card, the morning (the save) */
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_CREW_ROOM_CH3, 2),
};

/* EoS EVENT_M04_01 (leaving the crew room at (5, 0)) and EVENT_M04_02_03:
 * the morning address, Loudred and Diglett, the sentry's flashback (m02d0112
 * and m04a0103 at the guild's gate), the hole, Loudred's explanation (again
 * until the team says it understood: (5, 2)), the sentry post, the
 * mini-game (EoS QUIZ01: SKY_SENTRY_DUTY sets EVENT_LOCAL, 0 failed to 3
 * perfect), Chatot's results (m04a0201: (5, 3), or (5, 4) when it failed);
 * then dinner and the good night, or no dinner (m04a0301, m04a0302) when it
 * failed; the next morning is (5, 5). */
static const struct ScriptCommand s_script_SKY_CH4_SENTRY[] = {
    DEBUGINFO_O(4063),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_ADDRESS, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_MORNING, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 2, 0),            /* c00a0101: the morning address */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 3, 0),            /* m04a0101 (5, 1): "HEY, you two!" */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_DUSK_CH4, 4, 0),           /* m02d0112: the footprint check, remembered */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_DUSK_CH4, 5, 0),           /* m04a0103 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 6, 0),            /* m04a0104: the hole */
  LABEL(0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CROSS_SECTION, 7, 0),      /* m04a0105: the tunnel to the sentry post */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 8, 0),            /* m04a0106: "Understood?" (5, 2), the sentry post */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 5, 2, /* to label */ 1),
    JUMP_LABEL(0),
  LABEL(1),
    UPDATE_NAME(UPDATE_NAME_ACTOR_TYPE, 0x0, 0x21),            /* {NAME_0}, {NAME_1} in its lines */
    UPDATE_NAME(UPDATE_NAME_ACTOR_TYPE, 0x1, 0x22),
    SKY_SENTRY_DUTY(0),                                         /* EoS QUIZ01: the mini-game (EVENT_LOCAL) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 9, 0),            /* m04a0201: the results (5, 3) / (5, 4) */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 5, 4, /* to label */ 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT, 24, 0),   /* c00a0301 (gs180) */
    JUMP_LABEL(3),
  LABEL(2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL_CH4, 10, 0),     /* m04a0301: no dinner */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH4, 11, 0), /* m04a0302 */
  LABEL(3),
    SCENARIO_CALC(SCENARIO_MAIN, 5, 5),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SKY_CH4_MORNING_ROWS,
};

/* EoS HA_MIHARIBAN (Loudred on B2F from (5, 5): "Will you go on sentry
 * duty?"): the mini-game, c00a1701 at G01P04A (the results of a later sentry
 * duty), then the day ends. */
static const struct ScriptCommand s_script_SKY_SENTRY_DUTY[] = {
    DEBUGINFO_O(4064),
    SET_PLACE_MODE(1),
    /* the mini-game's lines name the hero and the partner ({NAME_0},
     * {NAME_1}): bound here, as after a Continue no morning scene has */
    UPDATE_NAME(UPDATE_NAME_ACTOR_TYPE, 0x0, 0x21),
    UPDATE_NAME(UPDATE_NAME_ACTOR_TYPE, 0x1, 0x22),
    SKY_SENTRY_DUTY(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH4, 12, 0),           /* c00a1701: the results */
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_CH4_START: chapter 4 from its start (scenario
 * (5, 0), as after the third job): EVENT_DIVIDE runs the morning (the card). */
static const struct ScriptCommand s_script_SKY_CH4_START[] = {
    DEBUGINFO_O(4065),
    SCENARIO_CALC(SCENARIO_MAIN,  5,  0),
    JUMP_SCRIPT(EVENT_DIVIDE),
};

/* make DEBUG_BOOT_EVENT=SKY_CH4_DAYS_START: the morning after chapter 3's
 * dream (4, 7), the days of jobs. */
static const struct ScriptCommand s_script_SKY_CH4_DAYS_START[] = {
    DEBUGINFO_O(4066),
    SCENARIO_CALC(SCENARIO_MAIN,  4,  7),
    JUMP_SCRIPT(SKY_NEXT_MORNING_EVENT),
};
