/*
 * Explorers of Sky demake, chapter 5's flow (documentation/Features/SkyChapter5.md,
 * "What plays"): EoS's coroutines EVENT_M05_01_02, EVENT_M05_03, EVENT_M05_04,
 * EVENT_M05_05 and EVENT_M05_06_09 (SCRIPT/COMMON/unionall.ssb) as the event
 * scripts that run the scenes on chapter 5's station gs184
 * (events/sky/scenes/sky_d04p01_scenes.scene), on chapter 3's gs181 (the
 * scream, c00a0701 / c00a1701, groups 32 / 34; the free roam) and on chapter
 * 2's gs180 (dinner). In Red's chapter 6 slots (EVENT_M01E05A_*,
 * EVENT_M01E05B_L000; include/sky_story.h). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch4_events.h.
 *
 * gs184's groups: 1 c00a0201 (the card at (6, 0)), 2 m05a0101, 3 m05a0102,
 * 4 m05a0103, 5 m05a0104, 6 m05a0202 (the world map), 7 m05a0203,
 * 8 m05a0301, 9 m05d0314 (sector 1), 10 m05a0302 (sector 1), 11 m05a0303,
 * 12 m05a0304, 13 m05a0401, 14 m05a0501, 15 m05a0502, 16 m05a0601,
 * 17 m05d0615, 18 m05d0616, 19 m05a0602, 20 m05a0603, 21 m05a0604 (the world
 * map), 22 m05a0606 (the save), 23 m05a0701, 24 m05d0314 (sector 0),
 * 25 m05d0614, 26 m05a0704, 27 m05a0705, 28 m05a0802, 29 m05d0335,
 * 30 m05a0804, 31 m03d0312, 32 m05a0806, 33 m03d0412, 34 m05a0808,
 * 35 m05d0312, 36 m05d0612, 37 m05a0811, 38 m05a0911.
 *
 * Waterfall Cave is Red's Sinister Woods (SCRIPT_DUNGEON_SINISTER_WOODS,
 * DUNGEON_ENTER 4). After it GETOUT_M01E03A (the sky version, next to Red's
 * in ground_event_data.h) runs, at scenario (6, x):
 * STARTMODE_DUNGEON_WON -> SKY_WATERFALL_CAVE_CLEARED_EVENT (EoS EVENT_M05_06_09),
 * anything else (fainted, or left early) -> SKY_WATERFALL_CAVE_FAINTED_EVENT
 * (EoS EVENT_M05_04).
 */

/* EoS EVENT_M00_01, the first time the team comes into the guild's B1F from
 * (6, 2) (gs181 group 2): m00p0101, Chimecho rings the Friendship Bell and the
 * Assembly is open ((6, 3) when on time; a later save sees it once too); then
 * free roam on B1F where the hero came in. */
static const struct ScriptCommand s_script_SKY_ASSEMBLY[] = {
    DEBUGINFO_O(5010),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CHIMECHO_FLAG_SEEN, 1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH3, 75, 0),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 6, 2, /* to label */ 1),
    SCENARIO_CALC(SCENARIO_MAIN, 6, 3),
  LABEL(1),
    CAMERA_MOVE_TO_PLAYER(384),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_B1F_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_GETOUT, MAP_SKY_GUILD_B1F_CH3),
    EXECUTE_MAP_VAR(GROUND_ENTER),
    HALT,
};

/* (6, 0): EoS EVENT_HA_KI after chapter 4's last day: c00a0201 with chapter
 * 5's card ("The First Official Exploration"), the morning, the save; then
 * free roam in the crew room. Leaving it runs SKY_CH5_BRIEFING_EVENT
 * (sky_ch3_events.h, SKY_CH3_ADDRESS). */
static const struct ScriptCommand s_script_SKY_CH5_MORNING[] = {
    DEBUGINFO_O(5000),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH5, 1, 0),      /* c00a0201: the card, the morning (the save) */
    SKY_CH3_FREE_ROAM_BED,
};

/* EoS EVENT_M05_01_02 (leaving the crew room at (6, 0)): the morning address
 * and Chatot's news (m05a0101: (6, 1)), the hero's vision at the waterfall
 * (m05a0102, m05a0103), m05a0104; then the world map (m05a0202) and "Did you
 * understand?" (m05a0203: (6, 2) when the team did) until it did. Then free
 * roam on B2F (EoS ExecuteStationCommon(G01P04A, 1)): the crossroads lead to
 * Waterfall Cave (SKY_WATERFALL_CAVE_ENTER_EVENT). */
static const struct ScriptCommand s_script_SKY_CH5_BRIEFING[] = {
    DEBUGINFO_O(5001),
    SET_PLACE_MODE(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_ADDRESS, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH3_FLAG_MORNING, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH5, 2, 0),            /* m05a0101 (6, 1): the address, Chatot's news */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_VISION, 3, 0),         /* m05a0102: the vision */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_VISION_2, 4, 0),       /* m05a0103 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH5, 5, 0),            /* m05a0104 */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP, 6, 0),                /* m05a0202: the waterfall on the map */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH5, 7, 0),            /* m05a0203: Understood? (sets (6, 2)) */
    /* not understood (still (6, 1)): the map again (a loop, here forward jumps
     * only, so the debug menu's scene list can start at each scene) */
  LABEL(0),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 6, 1, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP, 6, 0),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH5, 7, 0),
    JUMP_LABEL(0),
  LABEL(1),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN: camera_MoveDefault(1.5) */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_GUILD_B2F_CH3),
};

/* The crossroads' "Waterfall Cave" from (6, 2) (EoS ENTER_SCENARIO_DUNGEON):
 * the first time EoS EVENT_M05_03: the waterfall (m05a0301: (6, 4)), the
 * scream, the vision (m05d0314, sector 1, and m05a0302), the dash through
 * the falls (m05a0303), the cave (m05a0304: (6, 5), into the dungeon); after
 * that EVENT_M05_05 (m05a0501, m05a0502: into the dungeon). */
static const struct ScriptCommand s_script_SKY_WATERFALL_CAVE_ENTER[] = {
    DEBUGINFO_O(5002),
    SET_PLACE_MODE(1),
    BGM_FADEOUT(60),
    /* after chapter 5 a plain run (the crossroads' list from (7, 0)) */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 6, 6, /* to label */ 2),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 6, 4, /* to label */ 1),
    SCENARIO_CALC(SCENARIO_MAIN, 6, 4),
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL, 8, 0),                /* m05a0301: the waterfall */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 32, 0),         /* c00a0701: the dizzy spell (gs181, black) */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL, 9, 0),                /* m05d0314 (sector 1): the vision */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CAVE, 10, 0),          /* m05a0302 (sector 1) */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 34, 0),         /* c00a1701: out of it (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL, 11, 0),               /* m05a0303: through the falls */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CAVE, 12, 0),          /* m05a0304 (6, 5): into Waterfall Cave */
    HALT,
  LABEL(1),
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL, 14, 0),               /* m05a0501 */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CAVE, 15, 0),          /* m05a0502: into Waterfall Cave */
    HALT,
  LABEL(2),
    CMD_UNK_AF(RESCUE_DUNGEON_SINISTER_WOODS, TRUE),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_SINISTER_WOODS),
    HALT,
};

/* make DEBUG_BOOT_EVENT=SKY_WATERFALL_CAVE_DEBUG_EVENT: into the dungeon at
 * (6, 5), as after m05a0304. */
static const struct ScriptCommand s_script_SKY_WATERFALL_CAVE_DEBUG[] = {
    DEBUGINFO_O(5003),
    SCENARIO_CALC(SCENARIO_MAIN,  6,  5),
    CMD_UNK_AF(RESCUE_DUNGEON_SINISTER_WOODS, TRUE),
    NEXT_DUNGEON(0, SCRIPT_DUNGEON_SINISTER_WOODS),
    RET,
};

/* EoS EVENT_M05_06_09, its first half: the cave's depths (m05a0601: (6, 6)),
 * the scream and the vision (m05d0615, m05d0616), the geyser (m05a0602), the
 * Hot Spring (m05a0603), the world map (m05a0604), m05a0606 (the save:
 * SKY_CH5_FLAG_NIGHT); then the night (SKY_CH5_NIGHT_EVENT). */
static const struct ScriptCommand s_script_SKY_WATERFALL_CAVE_CLEARED[] = {
    DEBUGINFO_O(5004),
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_SINISTER_WOODS),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CAVE_DEPTHS, 16, 0),   /* m05a0601 (6, 6): the depths */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 32, 0),         /* c00a0701 (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CAVE_DEPTHS, 17, 0),   /* m05d0615: the vision */
    EXECUTE_SUBSTATION(MAP_SKY_MT_BRISTLE_PEAK, 34, 0),         /* c00a1701 (gs181) */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CAVE_DEPTHS, 18, 0),   /* m05d0616: the switch, the geyser */
    EXECUTE_SUBSTATION(MAP_SKY_HOT_SPRING_SKY, 19, 0),          /* m05a0602: up and away */
    EXECUTE_SUBSTATION(MAP_SKY_HOT_SPRING, 20, 0),              /* m05a0603: the Hot Spring */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP, 21, 0),               /* m05a0604: where they are */
    EXECUTE_SUBSTATION(MAP_SKY_HOT_SPRING, 22, 0),              /* m05a0606: the save */
    JUMP_SCRIPT(SKY_CH5_NIGHT_EVENT),
};

/* EoS EVENT_M05_06_09 after its save ($SCENARIO_MAIN_BIT_FLAG[8]): the report
 * (m05a0701), "That shape..." (m05d0314, m05d0614, m05a0704 on its red
 * backdrop), m05a0705, dinner (chapter 2's c00a0501 and c00a0601 on gs180),
 * the night: the storm, the visions again (m05a0802-m05a0811, with chapter
 * 3's m03d0312 and m03d0412 in Treasure Town), Wigglytuff's fury
 * (m05a0911: (7, 0)); then EVENT_DIVIDE: EoS's chapter 6 (sky_ch6_events.h). */
static const struct ScriptCommand s_script_SKY_CH5_NIGHT[] = {
    DEBUGINFO_O(5005),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH5_FLAG_NIGHT, 0),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH5, 23, 0),           /* m05a0701: the report */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL, 24, 0),               /* m05d0314 (sector 0) */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CAVE_DEPTHS, 25, 0),   /* m05d0614 */
    EXECUTE_SUBSTATION(MAP_SKY_THAT_SHAPE, 26, 0),              /* m05a0704: "That shape..." */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F_CH5, 27, 0),           /* m05a0705 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),               /* c00a0501: "Dinner's on!" (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),         /* c00a0601: dinner (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5, 28, 0), /* m05a0802: the night */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL, 29, 0),               /* m05d0335 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5, 30, 0), /* m05a0804 */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_WEST_CH5, 31, 0),  /* m03d0312: the Kecleon Shop */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5, 32, 0), /* m05a0806 */
    EXECUTE_SUBSTATION(MAP_SKY_TREASURE_TOWN_SQUARE_CH5, 33, 0), /* m03d0412 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5, 34, 0), /* m05a0808 */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL, 35, 0),               /* m05d0312 */
    EXECUTE_SUBSTATION(MAP_SKY_WATERFALL_CAVE_DEPTHS, 36, 0),   /* m05d0612 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5, 37, 0), /* m05a0811 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH5, 38, 0), /* m05a0911 (7, 0): Wigglytuff's fury */
    JUMP_SCRIPT(SKY_CH6_MORNING_EVENT),                         /* EoS EVENT_DIVIDE: chapter 6 (sky_ch6_events.h) */
};

/* EoS EVENT_M05_04 (fainted in Waterfall Cave, or left it early): m05a0401,
 * then the day's end (EVENT_HA_YU_KI: dinner, the good night, the morning). */
static const struct ScriptCommand s_script_SKY_WATERFALL_CAVE_FAINTED[] = {
    DEBUGINFO_O(5006),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH5, 13, 0),     /* m05a0401 */
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_BOARDS_DEBUG_EVENT: the guild's two boards, on
 * B1F at (4, 7) (the days of jobs). */
static const struct ScriptCommand s_script_SKY_DOJO_DEBUG[] = {
    DEBUGINFO_O(5009),
    SCENARIO_CALC(SCENARIO_MAIN,  6,  2),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_MAROWAK_DOJO),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 3),
    EXECUTE_MAP_VAR(GROUND_ENTER),
};

static const struct ScriptCommand s_script_SKY_BOARDS_DEBUG[] = {
    DEBUGINFO_O(5008),
    SCENARIO_CALC(SCENARIO_MAIN,  4,  7),
    SELECT_MAP(MAP_SKY_GUILD_B1F_CH3),
    FADE_IN(TRUE, 0),
  LABEL(0),
    SPECIAL_TEXT(SPECIAL_TEXT_JOB_BOARD, 0, 0),
    SPECIAL_TEXT(SPECIAL_TEXT_OUTLAW_BOARD, 0, 0),
    /* the crossroads' list (gs181 g5_cross_exploration from (6, 2)): the marks of the jobs just taken */
    ASK2(FALSE, /*default*/ -1, /* speaker */ -1, _("{SKY_ONE_ROW_BOX}{CENTER_ALIGN}Where would you like to go?")),
    CHOICE(/* label */ 2, _("{JOB_MARK_TINY_WOODS}Beach Cave")),
    CHOICE(/* label */ 0, _("{JOB_MARK_THUNDERWAVE_CAVE}Drenched Bluff")),
    CHOICE(/* label */ 0, _("{JOB_MARK_MT_STEEL}Mt. Bristle")),
    CHOICE(/* label */ 0, _("*{ICON_STORY_DUNGEON}Waterfall Cave")),
    CHOICE(/* label */ 1, _("{ICON_BLANK_MARK}Cancel")),
    JUMP_LABEL(0),
    /* Cancel: free roam on B1F, for the Job List */
  LABEL(1),
    SET_PLACE_MODE(1),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B1F_CH3, 75, 0),
    CAMERA_MOVE_TO_PLAYER(384),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_B1F_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_GETOUT, MAP_SKY_GUILD_B1F_CH3),
    EXECUTE_MAP_VAR(GROUND_ENTER),
    HALT,
    /* Beach Cave: into it, with whatever job is taken there */
  LABEL(2),
    NEXT_DUNGEON(0, SCRIPT_DUNGEON_TINY_WOODS),
    HALT,
};

/* make DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT: as if back from a job run in
 * Drenched Bluff (DUNGEON_ENTER 81, its index) with two jobs done, at (4, 7):
 * the job rewards, then the day's end. */
static const struct ScriptCommand s_script_SKY_JOB_REWARD_DEBUG[] = {
    DEBUGINFO_O(5009),
    SCENARIO_CALC(SCENARIO_MAIN,  4,  7),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, 81),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER_INDEX, SCRIPT_DUNGEON_THUNDERWAVE_CAVE),
    SKY_DEBUG_JOBS_DONE(),
    JUMP_SCRIPT(SKY_DAY_END_EVENT),
};

/* make DEBUG_BOOT_EVENT=SKY_CH5_START: chapter 5 from its start (scenario
 * (6, 0), as after chapter 4's last day): the morning (the card). */
static const struct ScriptCommand s_script_SKY_CH5_START[] = {
    DEBUGINFO_O(5007),
    SCENARIO_CALC(SCENARIO_MAIN,  6,  0),
    JUMP_SCRIPT(SKY_CH5_MORNING_EVENT),
};
