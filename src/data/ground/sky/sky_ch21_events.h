/*
 * Explorers of Sky demake, chapter 21 ("The End of the Adventure"?): EoS's
 * event flow from Dialga's defeat (EVENT_M26_01_08) on. See
 * documentation/Features/SkyChapter21.md. Scenes: gs206
 * (events/sky/scenes/sky_d12p04_scenes.scene). In Red's slot
 * EVENT_S04E01A_L001 (include/sky_story.h).
 */

/* EoS EVENT_M26_01_08: the light at the pinnacle, the return flight, the
 * guild and Treasure Town's celebration, the credits montage and the last
 * looks home. The postgame free roam after the credits is not yet hooked:
 * the demo end's crossroads roam stands in. */
static const struct ScriptCommand s_script_SKY_CH21_START[] = {
    DEBUGINFO_O(14460),
    SET_PLACE_MODE(1),
    UPDATE_VARINT(CALC_SET, CLEAR_COUNT, 0),
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 1, 0),         /* m26a0101 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 2, 0),            /* m26a0102 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 3, 0),            /* m26a0103 (D30P34A plays on the field map: space) */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 4, 0),            /* m26a0201 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 5, 0),              /* m26a0301 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 6, 0),               /* m26a0302 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 7, 0),      /* m26a0304 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 8, 0),        /* m26a0305 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 9, 0),                /* m26a0306 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 10, 0),            /* m26a0307 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 11, 0),           /* m26a0308 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 12, 0),        /* m26a0401 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 13, 0),        /* m26a0501 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 14, 0),         /* m26a0502 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 15, 0),         /* m26a0503 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 16, 0),       /* m26a0505 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 17, 0),     /* m26a0506 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 18, 0),           /* m26a0601 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 19, 0),               /* m26a0602 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 20, 0),           /* m26a0603 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 21, 0),            /* m26a0604 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 22, 0),               /* m26a0605 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 23, 0),             /* m26a0606 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 24, 0),               /* m26a0607 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 25, 0),               /* m01d0282 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 26, 0),               /* m26a0609 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 27, 0),               /* m26a0610 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 28, 0),                /* m26a0611 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 29, 0),                /* m26a0612 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 30, 0),    /* m26a06c2 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 31, 0),          /* m10d0952 (its sector-1 lines are baked in) */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 32, 0),  /* m26a0613 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 33, 0),                 /* m26a06d3 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 34, 0),          /* m26a0614 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 35, 0),         /* m26a06e3 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 36, 0),    /* m26a06e4 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 37, 0),         /* m26a06e5 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 38, 0),           /* m26a06e6 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 39, 0),          /* m26a06e2 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 40, 0),               /* m26a0615 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 41, 0),             /* m26a0701 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 42, 0),               /* m26a0801 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 43, 0),            /* m26a0802 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 44, 0),           /* m26a0803 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 45, 0),             /* m26a0804 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 46, 0),               /* m26a0805 */
    EXECUTE_SUBSTATION(MAP_SKY_PINNACLE_FIELD, 47, 0),               /* m26a0806 ((29, 0)) */
    JUMP_SCRIPT(SKY_DEMO_END_EVENT),
};
