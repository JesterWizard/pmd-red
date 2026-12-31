/*
 * Explorers of Sky demake, the Miracle Sea arc: EoS's S03 (documentation/
 * Features/SkyManaphyArc.md). After the ice arc, each day's end (SKY_DAY_END)
 * takes the story on by EoS's conditions; the morning after plays what EoS
 * plays then, or what EoS starts by talking to someone (the GBA's post-game
 * has no townsfolk to ask). Scenes: gs208 groups 88..116.
 */
/* A group of gs208 runs on one of the station's maps (it selects its own). */
#define SKY_SEA_SCENE(group) EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_PEAK, group, 0)

#define SKY_SEA_ASK(question, yes, no)                                   \
    ASK2(FALSE, /*default*/ -1, /* speaker */ -1, question),             \
    CHOICE(/* label */ yes, _("Yes")),                                   \
    CHOICE(/* label */ no, _("No")),                                     \
    JUMP_LABEL(no)

static const struct ScriptCommand s_script_SKY_SEA_MORNING[] = {
    DEBUGINFO_O(14489),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_GUILD_CREW_ROOM_CH3),
    UPDATE_VARINT(CALC_SET, GROUND_ENTER_LINK, 2),
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_CH3, 20, 0),      /* the morning (gs181) */
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 53, /* to label */ 8),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 32, /* to label */ 32),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 40, /* to label */ 40),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 41, /* to label */ 41),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 42, /* to label */ 42),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 43, /* to label */ 43),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 44, /* to label */ 44),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 45, /* to label */ 45),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 46, /* to label */ 46),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 47, /* to label */ 47),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 48, /* to label */ 48),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 49, /* to label */ 49),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 29, 51, /* to label */ 51),
  LABEL(1),
    SKY_CH3_FREE_ROAM(MAP_SKY_GUILD_CREW_ROOM_CH3, 2),
  LABEL(8),    /* the Aegis Cave arc (sky_aegis_events.h) */
    JUMP_SCRIPT(SKY_AEGIS_START),
  LABEL(32),   /* EoS: Mr. Mime in town */
    JUMP_SCRIPT(SKY_ICE_START),
  LABEL(40),   /* EoS: Sunflora in the guild (s03p0101: (29, 41), the Surrounded Sea opens) */
    SKY_SEA_SCENE(88),
    SKY_SEA_SCENE(115),
    JUMP_LABEL(2),
  LABEL(41),
    JUMPIF_ARRAY(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_SEA_FLAG_EGG, /* to label */ 3),
  LABEL(2),
    SKY_SEA_ASK(_("{CENTER_ALIGN}Set out for the Surrounded Sea?"), 4, 1),
  LABEL(4),
    TEXTBOX_CLEAR,
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_PURITY_FOREST),               /* EoS 50 */
    HALT,
  LABEL(3),    /* the Egg (s03p0301, 0302: (29, 42)) */
    SKY_SEA_SCENE(90),
    SKY_SEA_SCENE(91),
    JUMP_LABEL(1),
  LABEL(42),   /* s03p0401: (29, 43) */
    SKY_SEA_SCENE(92),
    JUMP_LABEL(1),
  LABEL(43),   /* EoS: talking to Manaphy (s03p0501: (29, 44); 0502) */
    SKY_SEA_SCENE(93),
    SKY_SEA_SCENE(94),
    JUMP_LABEL(1),
  LABEL(44),   /* s03p0601: (29, 45) */
    SKY_SEA_SCENE(95),
    JUMP_LABEL(1),
  LABEL(45),   /* EoS: talking to Manaphy (s03p0701: (29, 46)) */
    SKY_SEA_SCENE(96),
    JUMP_LABEL(1),
  LABEL(46),   /* the crossroads and the beach (s03p0801, 0901-0903: (29, 47)) */
    SKY_SEA_SCENE(97),
    SKY_SEA_SCENE(98),
    SKY_SEA_SCENE(99),
    SKY_SEA_SCENE(100),
    JUMP_LABEL(1),
  LABEL(47),   /* s03p1001: (29, 48) */
    SKY_SEA_SCENE(101),
    JUMP_LABEL(1),
  LABEL(48),   /* Manaphy falls ill (s03p1101-1302: (29, 49), the Miracle Sea opens) */
    SKY_SEA_SCENE(102),
    SKY_SEA_SCENE(103),
    SKY_SEA_SCENE(104),
    SKY_SEA_SCENE(105),
    SKY_SEA_SCENE(116),
    JUMP_LABEL(5),
  LABEL(49),   /* s03p1401, then the question */
    SKY_SEA_SCENE(106),
  LABEL(5),
    SKY_SEA_ASK(_("{CENTER_ALIGN}Set out for the Miracle Sea?"), 6, 1),
  LABEL(6),
    TEXTBOX_CLEAR,
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_SEA_FLAG_DEEP, 0),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_WISH_CAVE),                   /* EoS 51 */
    HALT,
  LABEL(51),   /* back to Gyarados (s03p1601) */
    SKY_SEA_ASK(_("{CENTER_ALIGN}Set out for the Miracle Seabed?"), 7, 1),
  LABEL(7),
    TEXTBOX_CLEAR,
    SKY_SEA_SCENE(108),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_PURITY_FOREST),               /* EoS 53 */
    HALT,
};

/* Out of one of the arc's dungeons. */
static const struct ScriptCommand s_script_SKY_SEA_GETOUT[] = {
    DEBUGINFO_O(14490),
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_SEA_FLAG_DEEP, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
  LABEL(1),
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_WISH_CAVE, /* to label */ 2),
    JUMPIF_EQUAL(DUNGEON_ENTER_INDEX, SCRIPT_DUNGEON_WISH_CAVE, /* to label */ 2),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 48, /* to label */ 3),
    /* the Surrounded Sea crossed (s03p0201): the Egg */
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_SEA_FLAG_EGG, 1),
    SKY_SEA_SCENE(89),
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
  LABEL(2),
    JUMPIF_ARRAY(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_SEA_FLAG_DEEP, /* to label */ 4),
    SKY_CH3_FREE_ROAM(MAP_SKY_MIRACLE_REST, 1),                   /* EoS's rest stop, D35P21A */
  LABEL(4),    /* the Deep Miracle Sea crossed: Gyarados (s03p1501: (29, 51)) */
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_SEA_FLAG_DEEP, 0),
    SKY_SEA_SCENE(107),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_PURITY_FOREST),               /* EoS 53 */
    HALT,
  LABEL(3),    /* Gyarados beaten (s03p1701, 2001-2004: (29, 52)) */
    SKY_SEA_SCENE(109),
    SKY_SEA_SCENE(110),
    SKY_SEA_SCENE(111),
    SKY_SEA_SCENE(112),
    SKY_SEA_SCENE(113),
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
};

/* The rest stop's ways (EoS D35P21A enter01 / enter12). */
static const struct ScriptCommand s_script_SKY_SEA_REST_ON[] = {
    DEBUGINFO_O(14491),
    SKY_SEA_ASK(_("{CENTER_ALIGN}Would you like to go on?"), 1, 2),
  LABEL(2),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_MIRACLE_REST),
  LABEL(1),
    TEXTBOX_CLEAR,
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_SEA_FLAG_DEEP, 1),
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_WISH_CAVE),                   /* EoS 52 */
    HALT,
};

static const struct ScriptCommand s_script_SKY_SEA_REST_BACK[] = {
    DEBUGINFO_O(14492),
    SKY_SEA_ASK(_("{CENTER_ALIGN}Would you like to return\n{CENTER_ALIGN}to Treasure Town?"), 1, 2),
  LABEL(2),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_MIRACLE_REST),
  LABEL(1),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
};
