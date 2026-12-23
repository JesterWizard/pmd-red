/*
 * Explorers of Sky demake, chapter 16 (EoS's M20 scripts, "A New Dawn":
 * documentation/Features/SkyChapter16.md): EoS's coroutines EVENT_M20_01_04,
 * EVENT_M20_05, EVENT_M20_06 and EVENT_M20_07_09 (SCRIPT/COMMON/unionall.ssb)
 * as the event scripts that run the scenes on chapter 16's station gs199
 * (events/sky/scenes/sky_d10p02_scenes.scene). In Red's slots
 * EVENT_S02E01A_L001 .. _L004 (include/sky_story.h). Included by
 * src/data/ground/ground_event_data.h in its sky-only block, after
 * sky_ch15_events.h.
 *
 * gs199's groups: 1 .. 19 the way to Brine Cave (m20a0101 .. m20a0401), 20
 * m20a0501 after "Yes", 21 m20a0601 (after fainting there), 22 .. 30 after it
 * (m20a0701 .. m20a0901), 31 the way in's free roam.
 */

#define SKY_CH16_SCENE(map, group) EXECUTE_SUBSTATION(map, group, 0)

static const struct ScriptCommand s_script_SKY_CH16_START[] = {
    DEBUGINFO_O(14350),
#if defined(DEBUG_BOOT_SCENARIO) || defined(DEBUG_BOOT_RUNTIME)
    /* the tests' boots (DEBUG_BOOT_SCENARIO): out of the dungeon */
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 21, 2, /* to label */ 1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 21, 3, /* to label */ 2),
    JUMP_LABEL(0),
  LABEL(1),   /* fainted in Brine Cave */
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_METEOR_CAVE),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_LOST),
    JUMP_SCRIPT(SKY_CH16_GETOUT_EVENT),
  LABEL(2),   /* Brine Cave cleared */
    SCENARIO_CALC(SCENARIO_MAIN, 21, 2),
    UPDATE_VARINT(CALC_SET, DUNGEON_ENTER, SCRIPT_DUNGEON_METEOR_CAVE),
    UPDATE_VARINT(CALC_SET, START_MODE, STARTMODE_DUNGEON_WON),
    JUMP_SCRIPT(SKY_CH16_GETOUT_EVENT),
  LABEL(0),
#endif
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_DONE, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH16_FLAG_SAVED, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH16_FLAG_SAVED_LATER, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_DEMO_FLAG_ROAM, 0),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    SKY_CH16_SCENE(MAP_SKY_BEACH_CH16, 1),                  /* m20a0101: the card (21, 1) */
    JUMP_SCRIPT(SKY_CH16_AFTER_SAVE_EVENT),
};

/* EoS EVENT_M20_01_04 after its saves (bit 8; with COMPULSORY_SAVE_POINT 17,
 * here SKY_CH16_FLAG_SAVED_LATER: after m20a0207). */
static const struct ScriptCommand s_script_SKY_CH16_AFTER_SAVE[] = {
    DEBUGINFO_O(14351),
    SET_PLACE_MODE(1),
    JUMPIF_ARRAY(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH16_FLAG_SAVED_LATER, /* to label */ 1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH16_FLAG_SAVED, 0),
    SKY_CH16_SCENE(MAP_SKY_BLUFF_VIEW_CH16, 2),             /* m20a0201 */
    SKY_CH16_SCENE(MAP_SKY_SHARPEDO_BLUFF_CH16, 3),         /* m20a0202 */
    SKY_CH16_SCENE(MAP_SKY_BLUFF_INSIDE, 4),                /* m20a0203 */
    SKY_CH16_SCENE(MAP_SKY_BLUFF_INSIDE_NIGHT, 5),          /* m20a0205 */
    SKY_CH16_SCENE(MAP_SKY_DARK_HILL_WAY_IN_CH16, 6),       /* m18d0112, remembered */
    SKY_CH16_SCENE(MAP_SKY_BLUFF_INSIDE_NIGHT, 7),          /* m20a0207 */
  LABEL(1),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH16_FLAG_SAVED, 0),
    SET_ARRAYVAL(SKY_SCENARIO_MAIN_BIT_FLAG, SKY_CH16_FLAG_SAVED_LATER, 0),
    SKY_CH16_SCENE(MAP_SKY_BLUFF_INSIDE_NIGHT, 8),          /* m20a0301 */
    SKY_CH16_SCENE(MAP_SKY_SHARPEDO_BLUFF_DUSK, 9),         /* m20a0302 */
    SKY_CH16_SCENE(MAP_SKY_PASSAGE_CH16, 10),               /* m19d1072, remembered */
    SKY_CH16_SCENE(MAP_SKY_SHARPEDO_BLUFF_NIGHT, 11),       /* m20a0305 */
    SKY_CH16_SCENE(MAP_SKY_WATERFALL_CH16, 12),             /* m05d0332, remembered */
    SKY_CH16_SCENE(MAP_SKY_SHARPEDO_BLUFF_NIGHT, 13),       /* m20a0307 */
    SKY_CH16_SCENE(MAP_SKY_STEAM_CAVE_CH16, 14),            /* m10d0952, remembered */
    SKY_CH16_SCENE(MAP_SKY_SHARPEDO_BLUFF_NIGHT, 15),       /* m20a0309 */
    SKY_CH16_SCENE(MAP_SKY_BLUFF_INSIDE, 16),               /* m20a0310 */
    SKY_CH16_SCENE(MAP_SKY_BLUFF_INSIDE, 17),               /* m20a0311: the world map */
    SKY_CH16_SCENE(MAP_SKY_BLUFF_INSIDE, 18),               /* m20a0312 */
    SKY_CH16_SCENE(MAP_SKY_BRINE_CAVE_WAY_IN, 19),          /* m20a0401 */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_BRINE_CAVE_WAY_IN),      /* EoS main_SetGround(LEVEL_D24P11A) */
};

/* EoS EVENT_M20_05: m20a0501 after "Yes", into Brine Cave. */
static const struct ScriptCommand s_script_SKY_BRINE_CAVE_WAY_ON[] = {
    DEBUGINFO_O(14352),
    SET_PLACE_MODE(1),
    SKY_CH16_SCENE(MAP_SKY_BRINE_CAVE_WAY_IN, 20),
    HALT,
};

/* After Brine Cave (src/code_80A26CC.c; EoS's (21, x)). */
static const struct ScriptCommand s_script_SKY_CH16_GETOUT[] = {
    DEBUGINFO_O(14353),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    JUMPIF_EQUAL(START_MODE, STARTMODE_DUNGEON_WON, /* to label */ 1),
    /* EoS EVENT_M20_06 */
    SKY_CH16_SCENE(MAP_SKY_BLUFF_VIEW_CH16, 21),            /* m20a0601 */
    CAMERA_MOVE_TO_PLAYER(384),
    SKY_CH3_FREE_ROAM_KEEP(MAP_SKY_BRINE_CAVE_WAY_IN),
  LABEL(1),   /* EoS EVENT_M20_07_09 */
    SET_RESCUE_CONQUERED(RESCUE_DUNGEON_METEOR_CAVE),
    SKY_CH16_SCENE(MAP_SKY_BRINE_CAVE_DEPTHS, 22),          /* m20a0701 */
    SKY_CH16_SCENE(MAP_SKY_WATERFALL_VISION_CH16, 23),      /* m20a0702 */
    SKY_CH16_SCENE(MAP_SKY_WATERFALL_VISION_2_CH16, 24),    /* m20a0703 */
    SKY_CH16_SCENE(MAP_SKY_BRINE_CAVE_DEPTHS, 25),          /* m20a0704 */
    SKY_CH16_SCENE(MAP_SKY_TREASURE_TOWN_SQUARE_CH16, 26),  /* m16d0712, remembered */
    SKY_CH16_SCENE(MAP_SKY_BRINE_CAVE_DEPTHS, 27),          /* m20a0706 */
    SKY_CH16_SCENE(MAP_SKY_BRINE_VIEW, 28),                 /* m20a0707 */
    SKY_CH16_SCENE(MAP_SKY_BLUFF_INSIDE, 29),               /* m20a0801 */
    SKY_CH16_SCENE(MAP_SKY_BEACH_CH16, 30),                 /* m20a0901 (22, 0): the save */
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};

#undef SKY_CH16_SCENE
