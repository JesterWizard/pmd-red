/*
 * Explorers of Sky demake, chapter 18 ("Lapras"): EoS's event flow from the
 * beach path (EVENT_M22_09_10) on. See documentation/Features/SkyChapter18.md.
 * Scenes: gs202 (events/sky/scenes/sky_d11p02_scenes.scene), and chapter 17's
 * dinner and night on gs180.
 */

/* EoS EVENT_M22_09_10: the beach at dusk, the card, the last night at the
 * guild, the crossing on Lapras. The demo ends on the Hidden Land's shore. */
static const struct ScriptCommand s_script_SKY_CH18_START[] = {
    DEBUGINFO_O(14440),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DUSK_CH18B, 1, 0),          /* m22a0901: card 18 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DUSK_CH18B, 2, 0),          /* m01d0284 */
    EXECUTE_SUBSTATION(MAP_SKY_BEACH_DUSK_CH18B, 3, 0),          /* m22a0903 */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_B2F, 17, 0),                /* c00a0501 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_MESS_HALL, 18, 0),          /* c00a0601 (gs180) */
    EXECUTE_SUBSTATION(MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH18B, 4, 0), /* m22a1002 */
    EXECUTE_SUBSTATION(MAP_SKY_MOONLIT_SEA, 5, 0),               /* m22a1003 */
    EXECUTE_SUBSTATION(MAP_SKY_SHORE_NIGHT, 6, 0),               /* m22a1004 */
    SCENARIO_CALC(SCENARIO_MAIN, 23, 4), /* (m22a1004 sets (24, 0); EoS goes on to M23) */
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};
