/*
 * Explorers of Sky demake, chapter 5: the station of chapter 5's scenes
 * (gMapScriptTable points their maps at gs184, the slot of Red's Sinister
 * Woods entrance, which the sky build does not use). See
 * documentation/Features/SkyChapter5.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d04p01_scenes.scene; the build compiles them into
 * sky_d04p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d04p01_scenes.h"

static const struct GroundLink s_gs184_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs184 = { LPARRAY(s_gs184_groups), s_gs184_links };
