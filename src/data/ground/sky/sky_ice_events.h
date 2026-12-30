/*
 * Explorers of Sky demake, the ice arc: EoS's S02 (documentation/Features/
 * SkyIceArc.md), after Sky Peak's summit is cleansed. Going south from Sky
 * Peak's crossroads to Treasure Town brings Mr. Mime's tale (s02p0101), then
 * the question; Blizzard Island (EoS 46), Crevice Cave (47), Lower Crevice
 * Cave (48) and the pit (49, Froslass) follow one another with their scenes
 * between. Beaten, the team is back at the crossroads; the way south asks
 * again, from the island. Scenes: gs208 groups 78..86.
 */
static const struct ScriptCommand s_script_SKY_ICE_START[] = {
    DEBUGINFO_O(14485),
    SET_PLACE_MODE(1),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 32, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_PEAK, 78, 0),           /* s02p0101: to (29, 33) */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_6, 85, 0),               /* the clouds part over the Icy Area */
  LABEL(1),
    ASK2(FALSE, /*default*/ -1, /* speaker */ -1, _("{CENTER_ALIGN}Set out for Blizzard Island?")),
    CHOICE(/* label */ 2, _("Yes")),
    CHOICE(/* label */ 3, _("No")),
    JUMP_LABEL(3),
  LABEL(2),
    TEXTBOX_CLEAR,
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_ROCK_PATH),                   /* EoS 46 */
    HALT,
  LABEL(3),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
};

/* Out of one of the arc's dungeons. */
static const struct ScriptCommand s_script_SKY_ICE_GETOUT[] = {
    DEBUGINFO_O(14486),
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 1),
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS_PEAK, 1),
  LABEL(1),
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_ROCK_PATH, /* to label */ 46),
    JUMPIF_EQUAL(DUNGEON_ENTER_INDEX, SCRIPT_DUNGEON_ROCK_PATH, /* to label */ 46),
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_SNOW_PATH, /* to label */ 47),
    JUMPIF_EQUAL(DUNGEON_ENTER_INDEX, SCRIPT_DUNGEON_SNOW_PATH, /* to label */ 47),
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_MT_FARAWAY, /* to label */ 48),
    JUMPIF_EQUAL(DUNGEON_ENTER_INDEX, SCRIPT_DUNGEON_MT_FARAWAY, /* to label */ 48),
    /* the pit won */
    EXECUTE_SUBSTATION(MAP_SKY_CREVICE_PIT, 83, 0),               /* s02p0701: Scizor */
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_PEAK, 84, 0),           /* s02p0702: to (29, 39) */
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS_PEAK, 1),
  LABEL(46),   /* Blizzard Island crossed */
    EXECUTE_SUBSTATION(MAP_SKY_BLIZZARD_ENTRY, 79, 0),            /* s02p0201: to (29, 35) */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_8, 86, 0),               /* Crevice Cave on the map */
    EXECUTE_SUBSTATION(MAP_SKY_BLIZZARD_ENTRY, 80, 0),            /* s02p0301 */
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_SNOW_PATH),                   /* EoS 47 */
    HALT,
  LABEL(47),   /* Crevice Cave crossed: EoS's rest stop, D79P21A */
    SKY_CH3_FREE_ROAM(MAP_SKY_CREVICE_REST, 1),
  LABEL(48),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 36, /* to label */ 49),
    EXECUTE_SUBSTATION(MAP_SKY_CREVICE_PIT, 81, 0),               /* s02p0501: to (29, 37) */
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_MT_FREEZE_PEAK_2),            /* EoS 49 */
    HALT,
  LABEL(49),
    EXECUTE_SUBSTATION(MAP_SKY_CREVICE_PIT, 82, 0),               /* s02p0601 */
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_MT_FREEZE_PEAK_2),
    HALT,
};

/* The rest stop's ways (EoS D79P21A enter01 / enter12). */
static const struct ScriptCommand s_script_SKY_ICE_REST_ON[] = {
    DEBUGINFO_O(14487),
    ASK2(FALSE, /*default*/ -1, /* speaker */ -1, _("{CENTER_ALIGN}Would you like to go on?")),
    CHOICE(/* label */ 1, _("Yes")),
    CHOICE(/* label */ 2, _("No")),
  LABEL(2),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_CREVICE_REST),
  LABEL(1),
    TEXTBOX_CLEAR,
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_MT_FARAWAY),                  /* EoS 48 */
    HALT,
};

static const struct ScriptCommand s_script_SKY_ICE_REST_BACK[] = {
    DEBUGINFO_O(14488),
    ASK2(FALSE, /*default*/ -1, /* speaker */ -1,
         _("{CENTER_ALIGN}Would you like to return\n{CENTER_ALIGN}to Treasure Town?")),
    CHOICE(/* label */ 1, _("Yes")),
    CHOICE(/* label */ 2, _("No")),
  LABEL(2),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_CREVICE_REST),
  LABEL(1),
    TEXTBOX_CLEAR,
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
};
