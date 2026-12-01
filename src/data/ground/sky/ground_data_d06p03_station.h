/*
 * Explorers of Sky demake, chapter 11: the station of chapter 11's scenes
 * (gMapScriptTable points their maps at gs190, the slot of Red's Mt. Thunder
 * end, which the sky build does not use). See
 * documentation/Features/SkyChapter11.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d06p03_scenes.scene; the build compiles them into
 * sky_d06p03_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d06p03_scenes.h"

static const struct GroundLink s_gs190_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs190 = { LPARRAY(s_gs190_groups), s_gs190_links };
