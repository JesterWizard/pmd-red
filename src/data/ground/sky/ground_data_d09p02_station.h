/*
 * Explorers of Sky demake, chapter 14: the station of chapter 14's scenes
 * (gMapScriptTable points their maps at gs196, the slot of Red's Mt. Blaze
 * midpoint, which the sky build does not use). See
 * documentation/Features/SkyChapter14.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d09p02_scenes.scene; the build compiles them into
 * sky_d09p02_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d09p02_scenes.h"

static const struct GroundLink s_gs196_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs196 = { LPARRAY(s_gs196_groups), s_gs196_links };
