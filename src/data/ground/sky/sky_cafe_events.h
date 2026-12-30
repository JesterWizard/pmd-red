/*
 * Explorers of Sky demake, Spinda's Café's story (EoS's S30 scripts:
 * documentation/Features/SpindaCafe.md, "Explorers of Sky demake"): EoS's
 * coroutines EVENT_S30_01 .. EVENT_S30_03 (SCRIPT/COMMON/unionall.ssb) as one
 * event script that runs the scenes on the café's station gs194
 * (events/sky/scenes/sky_d08p02_scenes.scene). In Red's slot
 * EVENT_M02E02E_L001 (include/sky_story.h; Red's post-ending scenarios, never
 * reached in the sky build). Included by src/data/ground/ground_event_data.h
 * in its sky-only block, after sky_ch12_events.h.
 *
 * EoS runs them when the team comes into the crossroads (P01P01A) from the
 * town, the beach path, the guild's gate or the café (T01P01A enter01,
 * P01P02A enter02, G01P01A, P01P04A enter01); gs181's exits into the
 * crossroads do (sky_d02p02_scenes.scene, label 92), after setting
 * GROUND_ENTER_LINK to the entry they lead to:
 *   (6, 2) / (6, 3) EVENT_S30_01: s30a0101 (Spinda's plan, (6, 4): the
 *          crossroads shows the café's stairs, EoS LEVEL_P01P03A), then free
 *          roam at the crossroads. EoS's (6, 3) comes from Chimecho's
 *          Assembly (EVENT_M00_01, SKY_ASSEMBLY_EVENT), so (6, 2) runs it too.
 *   (7, 2) EVENT_S30_02: s30a0201 ((7, 3): the café opens), s30a0202 (in the
 *          café), then free roam in the café;
 *   (8, 4) EVENT_S30_03: s30a0301 ((8, 5)), s30a0302 (the opening party),
 *          s30a0303 (Project P, on black), s30a0304, then free roam in the café.
 * (8, 5) into the crossroads: (8, 6) (gs181's label 93).
 */
static const struct ScriptCommand s_script_SKY_CAFE_STORY[] = {
    DEBUGINFO_O(30000),
    SET_PLACE_MODE(1),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 7, 2, /* to label */ 2),
    JUMPIF_SCENE_EQ(SCENARIO_MAIN, 8, 4, /* to label */ 3),
    /* EoS EVENT_S30_01 */
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_CAFE, 1, 0),          /* s30a0101 (6, 4) */
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    UPDATE_VARINT(CALC_SET, GROUND_ENTER, MAP_SKY_CROSSROADS),  /* EoS main_SetGround(LEVEL_P01P01A) */
    UPDATE_VARINT(CALC_SET, GROUND_GETOUT, MAP_SKY_CROSSROADS), /* (GROUND_ENTER_LINK: the exit's) */
    EXECUTE_MAP_VAR(GROUND_ENTER),
    HALT,
  LABEL(2),   /* EoS EVENT_S30_02 */
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_CAFE, 2, 0),          /* s30a0201 (7, 3) */
    EXECUTE_SUBSTATION(MAP_SKY_SPINDA_CAFE_EV, 3, 0),           /* s30a0202: the café */
    JUMP_LABEL(9),
  LABEL(3),   /* EoS EVENT_S30_03 */
    EXECUTE_SUBSTATION(MAP_SKY_CROSSROADS_CAFE, 4, 0),          /* s30a0301 (8, 5) */
    EXECUTE_SUBSTATION(MAP_SKY_SPINDA_CAFE_EV, 5, 0),           /* s30a0302: the opening party */
    EXECUTE_SUBSTATION(MAP_SKY_SPINDA_CAFE_EV, 6, 0),           /* s30a0303: Project P (EoS S14P01A) */
    EXECUTE_SUBSTATION(MAP_SKY_SPINDA_CAFE_EV, 7, 0),           /* s30a0304 */
  LABEL(9),
    CAMERA_MOVE_TO_PLAYER(384),   /* EoS CORO_EVENT_END_MAPIN */
    SKY_CH3_FREE_ROAM(MAP_SKY_SPINDA_CAFE, 1),                  /* EoS main_SetGround(LEVEL_P01P04A) */
};
