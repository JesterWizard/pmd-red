/*
 * Explorers of Sky demake: Marowak Dojo (EoS T01P03A). gMapScriptTable points
 * MAP_SKY_MAROWAK_DOJO at gs6, the slot of Red's Makuhita Dojo, which the sky
 * build does not use otherwise. See documentation/Features/SkyChapter5.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_t01p05_scenes.scene; the build compiles them into
 * sky_t01p05_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_t01p05_scenes.h"

static const struct GroundLink s_gs6_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs6 = { LPARRAY(s_gs6_groups), s_gs6_links };
