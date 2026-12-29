/*
 * Explorers of Sky demake, Sky Peak: EoS's EVENT_S31 scripts in play order,
 * with the station free roams between them (documentation/Features/
 * SkyPeak.md). Scenes: gs208 (events/sky/scenes/sky_d13p02_scenes.scene).
 * In Red's slot EVENT_S05E01A_L002L (include/sky_story.h). A Continue after
 * the graduation exam starts it (src/ground_main.c).
 *
 * The climbing dungeons between the clearings (EoS 111..120) are not ported,
 * only the two boss fights (EoS 121, 122: s_script_SKY_PEAK_FIGHT): the
 * way on at a clearing ("Would you like to go on?", EoS's enter01; the
 * village's north exit asks s31a0401's question in the free roam) plays the
 * next clearing's arrival scenes, as the demake's linear chain did. The
 * way back asks the return scene's question in the free roam (the stripped
 * scenes, groups 65..75, play on "Yes"); "No" stays in the free roam.
 * Drifblim's gondola rides to the village and the 2nd/4th/6th clearings
 * play their gondola-arrival scenes. The beaten-back-in-a-dungeon scenes
 * at the clearings without a gondola stop are not played (no dungeons).
 */
static const struct ScriptCommand s_script_SKY_PEAK_START[] = {
    DEBUGINFO_O(14480),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_ROAM, 0),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 9, /* to label */ 1),
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_PEAK, 1, 0),            /* s31a0101 */
    EXECUTE_SUBSTATION(MAP_SKY_SPINDA_CAFE_PEAK, 2, 0),           /* s31a0102 */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_WAY, 3, 0),                /* s31a0103 */
    EXECUTE_SUBSTATION(MAP_SKY_SPINDA_CAFE_PEAK, 4, 0),           /* s31a0104 (to the fade-out) */
    EXECUTE_SUBSTATION(MAP_SKY_WORLD_MAP_PEAK, 52, 0),            /* the world map, the message over it */
    EXECUTE_SUBSTATION(MAP_SKY_SPINDA_CAFE_PEAK, 64, 0),          /* s31a0104 continued */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 5, 0),            /* s31a0201: the village */
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 1),
  LABEL(1),   /* Continue: the free roam of the clearing reached */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 30, /* to label */ 12),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 28, /* to label */ 11),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 26, /* to label */ 10),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 24, /* to label */ 9),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 22, /* to label */ 8),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 20, /* to label */ 7),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 18, /* to label */ 6),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 16, /* to label */ 5),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 14, /* to label */ 4),
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 12, /* to label */ 3),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 2),
  LABEL(3),   /* (29, 13/14): the 1st Station Clearing */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_1, 2),
  LABEL(4),   /* (29, 15/16): the 2nd */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_2, 2),
  LABEL(5),   /* (29, 17/18): the 3rd */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_3, 2),
  LABEL(6),   /* (29, 19/20): the 4th */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_4, 2),
  LABEL(7),   /* (29, 21/22): the 5th */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_5, 2),
  LABEL(8),   /* (29, 23/24): the 6th */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_6, 2),
  LABEL(9),   /* (29, 25/26): the 7th */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_7, 2),
  LABEL(10),   /* (29, 27/28): the 8th */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_8, 2),
  LABEL(11),   /* (29, 29/30): the summit way */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_SUMMIT_WAY, 2),
  LABEL(12),   /* (29, 31): the summit cleansed, at the 5th Station Clearing */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_5, 2),
};

/* The way on (EoS's enter01 at each clearing; the village's north exit,
 * s31a0401 stripped of its question): the next clearing's arrival scenes,
 * the dungeon between left out. At the summit way the first way on is the
 * fouled summit (s31a3401) and back (s31a3501); the second is the
 * cleansing (s31a3601, s31a3701 ..) to the 5th Station Clearing. */
static const struct ScriptCommand s_script_SKY_PEAK_CLIMB[] = {
    DEBUGINFO_O(14481),
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_SHAYMIN_VILLAGE, /* to label */ 1),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_1, /* to label */ 2),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_2, /* to label */ 3),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_3, /* to label */ 4),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_4, /* to label */ 5),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_5, /* to label */ 6),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_6, /* to label */ 7),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_7, /* to label */ 8),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_8, /* to label */ 9),
    /* the summit way */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 29, /* to label */ 10),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_SUMMIT_SLUDGE, 39, 0),        /* s31a3401 */
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_ODDITY_CAVE),                 /* the summit fight */
    HALT,
  LABEL(10),   /* the cleansing */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_SUMMIT_SLUDGE, 41, 0),        /* s31a3601 */
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_ODDITY_CAVE),
    HALT,
  LABEL(1),   /* the village: s31a0401 after its question, then the 1st Station */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 65, 0),           /* s31a0401: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_1, 9, 0),             /* s31a0601 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_1, 1),
  LABEL(2),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_2, 12, 0),            /* s31a0901 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_2, 1),
  LABEL(3),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_3, 15, 0),            /* s31a1201 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_3, 1),
  LABEL(4),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_4, 18, 0),            /* s31a1501 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_4, 1),
  LABEL(5),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_5, 22, 0),            /* s31a1901 */
    NEXT_DUNGEON(30, SCRIPT_DUNGEON_WATERFALL_POND),              /* the Carnivine fight */
    HALT,
  LABEL(6),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_6, 24, 0),            /* s31a2101 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_6, 1),
  LABEL(7),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_7, 27, 0),            /* s31a2401 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_7, 1),
  LABEL(8),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_8, 31, 0),            /* s31a2801 */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_7, 32, 0),            /* s31a2802 */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_8, 33, 0),            /* s31a2803 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_8, 1),
  LABEL(9),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_SUMMIT_WAY, 36, 0),           /* s31a3101 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_SUMMIT_WAY, 1),
};

/* Out of the two boss fights (EoS 121 and 122). Beaten at the 5th Station,
 * the team is back at the 4th (the way up plays the arrival and the fight
 * again); beaten at the summit, s31a3501 sends it back to the summit way
 * (whose way up is s31a3601 and the fight again). */
static const struct ScriptCommand s_script_SKY_PEAK_FIGHT[] = {
    DEBUGINFO_O(14484),
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(DUNGEON_ENTER, SCRIPT_DUNGEON_ODDITY_CAVE, /* to label */ 1),
    JUMPIF_EQUAL(DUNGEON_ENTER_INDEX, SCRIPT_DUNGEON_ODDITY_CAVE, /* to label */ 1),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 2),
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_4, 1),
  LABEL(2),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_5, 23, 0),            /* s31a2001 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_5, 1),
  LABEL(1),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 3),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_SUMMIT_WAY, 40, 0),           /* s31a3501 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_SUMMIT_WAY, 1),
  LABEL(3),   /* the summit cleansed */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_SUMMIT_SLUDGE, 42, 0),        /* s31a3701: the cleansing */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_PEAK_SKY, 43, 0),          /* s31a3702 */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_SUMMIT_GROUND, 44, 0),        /* s31a3703 */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_PEAK_NIGHT, 45, 0),        /* s31a3704 */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_SUMMIT_GROUND, 46, 0),        /* s31a3705 */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_PEAK_NIGHT, 47, 0),        /* s31a3706 */
    EXECUTE_SUBSTATION(MAP_SKY_BLUFF_INSIDE_PEAK, 48, 0),         /* s31a3707 */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_5, 50, 0),            /* s31a3901 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_5, 1),
};

/* The way back answered Yes (the return scenes stripped of their
 * questions, then s31a0501 at the village, as EoS's gondola arrivals play
 * it): from a clearing to the village; from the village (south exit) to
 * the crossroads; from the crossroads (EVENT_LOCAL: 1 to Treasure Town,
 * 0 back to the village). */
static const struct ScriptCommand s_script_SKY_PEAK_RETURN[] = {
    DEBUGINFO_O(14482),
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_SHAYMIN_VILLAGE, /* to label */ 1),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_CROSSROADS_PEAK, /* to label */ 2),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_1, /* to label */ 3),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_2, /* to label */ 4),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_3, /* to label */ 5),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_4, /* to label */ 6),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_5, /* to label */ 7),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_6, /* to label */ 8),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_7, /* to label */ 9),
    JUMPIF_EQUAL(GROUND_ENTER, MAP_SKY_PEAK_STATION_8, /* to label */ 10),
    /* the summit way */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_SUMMIT_WAY, 75, 0),           /* s31a3201: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),            /* s31a0501 */
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(1),   /* the village's south exit, to the crossroads */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 66, 0),           /* s31a0301: stripped (its question asked in the free roam) */
    SKY_CH3_FREE_ROAM(MAP_SKY_CROSSROADS_PEAK, 2),
  LABEL(2),   /* the crossroads */
    JUMPIF_EQUAL(EVENT_LOCAL, 1, /* to label */ 11),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 1),
  LABEL(11),   /* south, to Treasure Town */
    SKY_CH3_FREE_ROAM(MAP_SKY_TREASURE_TOWN_SQUARE, 1),
  LABEL(3),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_1, 67, 0),            /* s31a0701: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),            /* s31a0501 */
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(4),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_2, 68, 0),            /* s31a1001: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(5),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_3, 69, 0),            /* s31a1301: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(6),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_4, 70, 0),            /* s31a1601: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(7),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_5, 72, 0),            /* s31a3801: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(8),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_6, 71, 0),            /* s31a2201: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(9),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_7, 73, 0),            /* s31a2501: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(10),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_8, 74, 0),            /* s31a2901: stripped (its question asked in the free roam) */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
};

/* Drifblim's gondola (EVENT_LOCAL: 0 the village, 1 the 2nd Station
 * Clearing, 2 the 4th, 3 the 6th; 9 the assembly post sign), and the
 * assembly post itself (s31a4001, from the village's sign). */
static const struct ScriptCommand s_script_SKY_PEAK_GONDOLA[] = {
    DEBUGINFO_O(14483),
    SET_PLACE_MODE(1),
    JUMPIF_EQUAL(EVENT_LOCAL, 0, /* to label */ 10),
    JUMPIF_EQUAL(EVENT_LOCAL, 1, /* to label */ 11),
    JUMPIF_EQUAL(EVENT_LOCAL, 2, /* to label */ 12),
    JUMPIF_EQUAL(EVENT_LOCAL, 3, /* to label */ 13),
    JUMPIF_EQUAL(EVENT_LOCAL, 9, /* to label */ 14),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_SHAYMIN_VILLAGE),
  LABEL(10),   /* the village: s31a0501, as the way back plays it */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 8, 0),            /* s31a0501 */
    SKY_CH3_FREE_ROAM(MAP_SKY_SHAYMIN_VILLAGE, 4),
  LABEL(11),   /* the 2nd Station Clearing */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_2, 14, 0),            /* s31a1101 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_2, 4),
  LABEL(12),   /* the 4th: s31a1701, or s31a1801 once past (29, 19) */
    JUMPIF_SCENE_GT(SCENARIO_MAIN, 29, 19, /* to label */ 15),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_4, 20, 0),            /* s31a1701 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_4, 4),
  LABEL(15),
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_4, 21, 0),            /* s31a1801 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_4, 4),
  LABEL(13),   /* the 6th */
    EXECUTE_SUBSTATION(MAP_SKY_PEAK_STATION_6, 26, 0),            /* s31a2301 */
    SKY_CH3_FREE_ROAM(MAP_SKY_PEAK_STATION_6, 4),
  LABEL(14),   /* the assembly post */
    EXECUTE_SUBSTATION(MAP_SKY_SHAYMIN_VILLAGE, 51, 0),           /* s31a4001 */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_SHAYMIN_VILLAGE),
};
