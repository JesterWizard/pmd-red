/*
 * Explorers of Sky demake, chapter 14's second half: the station of EoS's M18 scenes
 * (gMapScriptTable points their maps at gs198, Red's slot d10p01, which the sky build does not use). See
 * documentation/Features/SkyChapter14.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d10p01_scenes.scene; the build compiles them into
 * sky_d10p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d10p01_scenes.h"

static const struct GroundLink s_gs198_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs198 = { LPARRAY(s_gs198_groups), s_gs198_links };
