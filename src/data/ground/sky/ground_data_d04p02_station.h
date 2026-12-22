/*
 * Explorers of Sky demake, chapter 6: the station of chapter 6's scenes
 * (gMapScriptTable points their maps at gs185, the slot of Red's Sinister
 * Woods end, which the sky build does not use). See
 * documentation/Features/SkyChapter6.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d04p02_scenes.scene; the build compiles them into
 * sky_d04p02_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d04p02_scenes.h"

static const struct GroundLink s_gs185_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs185 = { LPARRAY(s_gs185_groups), s_gs185_links };
