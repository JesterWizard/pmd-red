/*
 * Explorers of Sky demake, the graduation exam (EoS's S01 scripts): the
 * station of their scenes (gMapScriptTable points their maps at gs207, the
 * slot of Red's Sky Tower entrance, which the sky build does not use). See
 * documentation/Features/SkyGraduation.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d13p01_scenes.scene; the build compiles them into
 * sky_d13p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d13p01_scenes.h"

static const struct GroundLink s_gs207_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs207 = { LPARRAY(s_gs207_groups), s_gs207_links };
