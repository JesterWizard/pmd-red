/*
 * Explorers of Sky demake, Sky Peak (EoS's S31 scripts): the station of its
 * scenes (gMapScriptTable points their maps at gs208, the slot of Red's Sky
 * Tower middle, which the sky build does not use). See
 * documentation/Features/SkyPeak.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d13p02_scenes.scene; the build compiles them into
 * sky_d13p02_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d13p02_scenes.h"

static const struct GroundLink s_gs208_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs208 = { LPARRAY(s_gs208_groups), s_gs208_links };
