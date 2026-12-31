/*
 * Explorers of Sky demake, the Aegis Cave arc: EoS's S04 (documentation/
 * Features/SkyAegisCave.md). Team Charm's news at (29, 54), three rest stops
 * with their Unown Stone doors, the Regis' chambers, the pit and Regigigas.
 * Scenes: gs208 groups 117..139; the rest stops' free roams are 140..142.
 */
/* Back to the rest stop the team stood in: LINK 0 keeps their places. */
#define SKY_CH3_FREE_ROAM_LINK_VAR(link)                                      \
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, link),                         \
    EXECUTE_MAP_VAR(GROUND_ENTER),                                            \
    HALT

#define SKY_CH3_FREE_ROAM_KEEP_VAR                                            \
    SKY_TEAM_POS(1),                                                          \
    SKY_CH3_FREE_ROAM_LINK_VAR(0)

#define SKY_AEGIS_RUN(dungeon)                                                \
    SKY_AEGIS_SELECT(dungeon),                                                \
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_SKY_AEGIS),                               \
    HALT

#define SKY_AEGIS_REST(n) SKY_CH3_FREE_ROAM(MAP_SKY_AEGIS_REST##n, 1)

/* The morning after a day's end from (29, 54) on (s_script_SKY_SEA_MORNING). */
static const struct ScriptCommand s_script_SKY_AEGIS_START[] = {
    DEBUGINFO_O(14493),
    SET_PLACE_MODE(1),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 66, /* to label */ 3),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 54, /* to label */ 1),
    SKY_SEA_SCENE(117),                                           /* s04p0101: (29, 55) */
    SKY_SEA_SCENE(139),                                           /* the world map */
  LABEL(1),
    SKY_SEA_ASK(_("{CENTER_ALIGN}Set out for Aegis Cave?"), 4, 2),
  LABEL(3),    /* after the story: the Regis may join */
    SKY_SEA_ASK(_("{CENTER_ALIGN}Explore Aegis Cave again?"), 5, 2),
  LABEL(2),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_CREW_ROOM_CH3, 2),
  LABEL(4),
    TEXTBOX_CLEAR,
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 56, /* to label */ 6),
    SKY_SEA_SCENE(118),                                           /* s04p0201: (29, 57) */
    SKY_AEGIS_REST(1),
  LABEL(5),    /* after the story the doors are shut again (EoS enter00) */
    TEXTBOX_CLEAR,
    SET_ARRAYVAL(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_DOOR_ICE + 0, 0),
    SET_ARRAYVAL(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_DOOR_ICE + 1, 0),
    SET_ARRAYVAL(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_DOOR_ICE + 2, 0),
  LABEL(6),
    SKY_AEGIS_REST(1),
};

/* A rest stop's way on: into its cave (EoS 54, 56, 58). */
static const struct ScriptCommand s_script_SKY_AEGIS_ON[] = {
    DEBUGINFO_O(14494),
    SKY_SEA_ASK(_("{CENTER_ALIGN}Would you like to go on?"), 1, 2),
  LABEL(2),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP_VAR,
  LABEL(1),
    TEXTBOX_CLEAR,
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_AEGIS_REST2, /* to label */ 3),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_AEGIS_REST3, /* to label */ 4),
    SKY_AEGIS_RUN(SKY_AEGIS_ICE),
  LABEL(3),
    SKY_AEGIS_RUN(SKY_AEGIS_ROCK),
  LABEL(4),
    SKY_AEGIS_RUN(SKY_AEGIS_STEEL),
};

/* The port's way home from a rest stop (EoS has none). */
static const struct ScriptCommand s_script_SKY_AEGIS_BACK[] = {
    DEBUGINFO_O(14495),
    SKY_SEA_ASK(_("{CENTER_ALIGN}Would you like to return\n{CENTER_ALIGN}to Treasure Town?"), 1, 2),
  LABEL(2),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP_VAR,
  LABEL(1),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
};

/* The stone marker (EoS s04p0401, 0801, 1201). */
static const struct ScriptCommand s_script_SKY_AEGIS_DOOR[] = {
    DEBUGINFO_O(14496),
    UPDATE_NAME(UPDATE_NAME_ACTOR_TYPE, 0x0, 0x21),               /* {NAME_0} */
    MSG_INSTANT(_("{CENTER_ALIGN}{NAME_0} checked\n{CENTER_ALIGN}the stone marker.")),
    MSG_INSTANT(_("{CENTER_ALIGN}There are oddly shaped grooves in it.")),
    TEXTBOX_CLEAR,
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_AEGIS_REST2, /* to label */ 2),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_AEGIS_REST3, /* to label */ 3),
    MSG_INSTANT(_("{CENTER_ALIGN}ICE")),
    JUMP_LABEL(4),
  LABEL(2),
    MSG_INSTANT(_("{CENTER_ALIGN}ROCK")),
    JUMP_LABEL(4),
  LABEL(3),
    MSG_INSTANT(_("{CENTER_ALIGN}STEEL")),
  LABEL(4),
    MSG_INSTANT(_("{CENTER_ALIGN}\"If you seek passage, close your eyes,\n{CENTER_ALIGN}then submit your proof.\"")),
    TEXTBOX_CLEAR,
    SKY_SEA_ASK(_("{CENTER_ALIGN}Will you close your eyes?"), 10, 20),
  LABEL(20),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP_VAR,
  LABEL(10),
    TEXTBOX_CLEAR,
    BGM_FADEOUT(90),
    MSG_INSTANT(_("{CENTER_ALIGN}{NAME_0} did as instructed.")),
    TEXTBOX_CLEAR,
    FANFARE_PLAY2(SE_SKY_EVENT_SUB04_SEKIHI_01_L),
    WAIT(45),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_AEGIS_REST2, /* to label */ 12),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_AEGIS_REST3, /* to label */ 13),
    SKY_AEGIS_SUBMIT(0),
    JUMPIF_EQUAL(EVENT_LOCAL, 0, /* to label */ 30),
    MSG_INSTANT(_("{CENTER_ALIGN}!!!")),
    MSG_INSTANT(_("{CENTER_ALIGN}The Unown Stones in the Treasure Bag:\n{CENTER_ALIGN}I, C, and E are responding!")),
    JUMP_LABEL(31),
  LABEL(12),
    SKY_AEGIS_SUBMIT(1),
    JUMPIF_EQUAL(EVENT_LOCAL, 0, /* to label */ 30),
    MSG_INSTANT(_("{CENTER_ALIGN}!!!")),
    MSG_INSTANT(_("{CENTER_ALIGN}The Unown Stones in the Treasure Bag:\n{CENTER_ALIGN}R, O, C, and K are responding!")),
    JUMP_LABEL(31),
  LABEL(13),
    SKY_AEGIS_SUBMIT(2),
    JUMPIF_EQUAL(EVENT_LOCAL, 0, /* to label */ 30),
    MSG_INSTANT(_("{CENTER_ALIGN}!!!")),
    MSG_INSTANT(_("{CENTER_ALIGN}The Unown Stones in the Treasure Bag:\n{CENTER_ALIGN}S, T, E, E, and L are responding!")),
  LABEL(31),
    MSG_INSTANT(_("{CENTER_ALIGN}The activated Unown Stones were\n{CENTER_ALIGN}absorbed by the stone marker!")),
    TEXTBOX_CLEAR,
    FANFARE_STOP2(SE_SKY_EVENT_SUB04_SEKIHI_01_L),
    WAIT(15),
    FANFARE_PLAY2(SE_SKY_EVENT_SUB04_SEKIHI_02),
    WAIT(120),
    FADE_OUT(TRUE, 30),
    SKY_CH3_FREE_ROAM_LINK_VAR(3),                                /* the opened half */
  LABEL(30),
    WAIT(90),
    FANFARE_STOP2(SE_SKY_EVENT_SUB04_SEKIHI_01_L),
    MSG_INSTANT(_("{CENTER_ALIGN}Nothing happened...")),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP_VAR,
};

/* A rest stop's chamber (EoS 55, 57, 59; 60 once the Regi has joined). */
static const struct ScriptCommand s_script_SKY_AEGIS_CHAMBER[] = {
    DEBUGINFO_O(14497),
    SKY_SEA_ASK(_("{CENTER_ALIGN}Would you like to go on?"), 1, 2),
  LABEL(2),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP_VAR,
  LABEL(1),
    TEXTBOX_CLEAR,
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_AEGIS_REST2, /* to label */ 3),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_AEGIS_REST3, /* to label */ 4),
    SKY_AEGIS_HAVE(0),
    JUMPIF_EQUAL(EVENT_LOCAL, 1, /* to label */ 5),
    SKY_SEA_SCENE(120),                                           /* s04p0501 */
    SKY_AEGIS_RUN(SKY_AEGIS_REGICE),
  LABEL(5),
    SKY_SEA_SCENE(136),                                           /* s04p2201 */
    SKY_AEGIS_RUN(SKY_AEGIS_REGICE),
  LABEL(3),
    SKY_AEGIS_HAVE(1),
    JUMPIF_EQUAL(EVENT_LOCAL, 1, /* to label */ 6),
    SKY_SEA_SCENE(124),                                           /* s04p1001 */
    SKY_AEGIS_RUN(SKY_AEGIS_REGIROCK),
  LABEL(6),
    SKY_SEA_SCENE(137),                                           /* s04p2301 */
    SKY_AEGIS_RUN(SKY_AEGIS_REGIROCK),
  LABEL(4),
    SKY_AEGIS_HAVE(2),
    JUMPIF_EQUAL(EVENT_LOCAL, 1, /* to label */ 7),
    SKY_SEA_SCENE(126),                                           /* s04p1301 */
    SKY_AEGIS_RUN(SKY_AEGIS_REGISTEEL),
  LABEL(7),
    SKY_SEA_SCENE(138),                                           /* s04p2401: on to the pit */
    SKY_AEGIS_RUN(SKY_AEGIS_PIT),
};

/* Out of one of the arc's dungeons (SKY_AEGIS_FLAG_SELECT says which). */
static const struct ScriptCommand s_script_SKY_AEGIS_GETOUT[] = {
    DEBUGINFO_O(14498),
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 1),
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
  LABEL(1),
    JUMPIF_ARRAY(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + SKY_AEGIS_REGICE, /* to label */ 11),
    JUMPIF_ARRAY(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + SKY_AEGIS_ROCK, /* to label */ 12),
    JUMPIF_ARRAY(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + SKY_AEGIS_REGIROCK, /* to label */ 13),
    JUMPIF_ARRAY(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + SKY_AEGIS_STEEL, /* to label */ 14),
    JUMPIF_ARRAY(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + SKY_AEGIS_REGISTEEL, /* to label */ 15),
    JUMPIF_ARRAY(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + SKY_AEGIS_PIT, /* to label */ 16),
    JUMPIF_ARRAY(SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + SKY_AEGIS_REGIGIGAS, /* to label */ 17),
    /* Ice Aegis Cave (s04p0301: (29, 58)) */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 57, /* to label */ 2),
    SKY_SEA_SCENE(119),
  LABEL(2),
    SKY_AEGIS_REST(1),
  LABEL(11),   /* Regice beaten (s04p0601, 0701: (29, 60)) */
    SKY_SEA_SCENE(121),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 59, /* to label */ 3),
    SKY_SEA_SCENE(122),
  LABEL(3),
    SKY_AEGIS_REST(2),
  LABEL(12),   /* Rock Aegis Cave (s04p0901: (29, 61)) */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 60, /* to label */ 3),
    SKY_SEA_SCENE(123),
    JUMP_LABEL(3),
  LABEL(13),   /* Regirock beaten (s04p1101) */
    SKY_SEA_SCENE(125),
  LABEL(14),   /* Steel Aegis Cave */
    SKY_AEGIS_REST(3),
  LABEL(15),   /* Registeel beaten (s04p1401, or 1501 once seen): into the pit */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 64, /* to label */ 4),
    SKY_SEA_SCENE(127),
    SKY_AEGIS_RUN(SKY_AEGIS_PIT),
  LABEL(4),
    SKY_SEA_SCENE(128),
    SKY_AEGIS_RUN(SKY_AEGIS_PIT),
  LABEL(16),   /* the pit: Regigigas's hall */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 66, /* to label */ 6),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 65, /* to label */ 5),
    SKY_SEA_SCENE(129),                                           /* s04p1601: (29, 66) */
    SKY_AEGIS_RUN(SKY_AEGIS_REGIGIGAS),
  LABEL(5),
    SKY_SEA_SCENE(130),                                           /* s04p1701 */
    SKY_AEGIS_RUN(SKY_AEGIS_REGIGIGAS),
  LABEL(6),    /* after the story */
    SKY_AEGIS_HAVE(3),
    JUMPIF_EQUAL(EVENT_LOCAL, 1, /* to label */ 7),
    SKY_SEA_SCENE(131),                                           /* s04p1801 */
    SKY_AEGIS_RUN(SKY_AEGIS_REGIGIGAS),
  LABEL(7),
    SKY_SEA_SCENE(135),                                           /* s04p2101 */
    SKY_AEGIS_RUN(SKY_AEGIS_REGIGIGAS),
  LABEL(17),   /* Regigigas beaten */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 66, /* to label */ 8),
    SKY_SEA_SCENE(132),                                           /* s04p1901 */
    SKY_SEA_SCENE(133),                                           /* s04p1902: (29, 67) */
  LABEL(9),
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
  LABEL(8),
    SKY_AEGIS_HAVE(3),
    JUMPIF_EQUAL(EVENT_LOCAL, 1, /* to label */ 9),
    SKY_SEA_SCENE(134),                                           /* s04p2001: the offer */
    JUMP_LABEL(9),
};
