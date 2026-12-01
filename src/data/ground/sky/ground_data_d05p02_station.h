/*
 * Explorers of Sky demake, chapter 8: the station of chapter 8's scenes
 * (gMapScriptTable points their maps at gs187, the slot of Red's Silent
 * Chasm end, which the sky build does not use). See
 * documentation/Features/SkyChapter8.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d05p02_scenes.scene; the build compiles them into
 * sky_d05p02_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d05p02_scenes.h"

static const struct GroundLink s_gs187_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs187 = { LPARRAY(s_gs187_groups), s_gs187_links };
