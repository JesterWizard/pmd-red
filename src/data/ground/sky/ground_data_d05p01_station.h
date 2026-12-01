/*
 * Explorers of Sky demake, chapter 6b: the station of chapter 6b's scenes
 * (gMapScriptTable points their maps at gs186, the slot of Red's Silent
 * Chasm entrance, which the sky build does not use). See
 * documentation/Features/SkyChapter6b.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d05p01_scenes.scene; the build compiles them into
 * sky_d05p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d05p01_scenes.h"

static const struct GroundLink s_gs186_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs186 = { LPARRAY(s_gs186_groups), s_gs186_links };
