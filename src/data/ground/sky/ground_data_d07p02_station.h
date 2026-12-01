/*
 * Explorers of Sky demake, chapter 13: the station of chapter 13's scenes
 * (gMapScriptTable points their maps at gs192, the slot of Red's Hill of the
 * Ancients, which the sky build does not use). See
 * documentation/Features/SkyChapter13.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d07p02_scenes.scene; the build compiles them into
 * sky_d07p02_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d07p02_scenes.h"

static const struct GroundLink s_gs192_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs192 = { LPARRAY(s_gs192_groups), s_gs192_links };
