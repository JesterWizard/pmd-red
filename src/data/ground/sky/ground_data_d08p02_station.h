/*
 * Explorers of Sky demake: the station of Spinda's Café's story, EoS's S30
 * scripts (gMapScriptTable points MAP_SKY_CROSSROADS_CAFE and
 * MAP_SKY_SPINDA_CAFE_EV at gs194, the slot of Red's Lapis Cave end, which
 * the sky build does not use otherwise). See documentation/Features/SpindaCafe.md,
 * "Explorers of Sky demake".
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d08p02_scenes.scene; the build compiles them into
 * sky_d08p02_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d08p02_scenes.h"

static const struct GroundLink s_gs194_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs194 = { LPARRAY(s_gs194_groups), s_gs194_links };
