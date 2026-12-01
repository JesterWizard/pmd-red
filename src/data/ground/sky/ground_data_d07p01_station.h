/*
 * Explorers of Sky demake, chapter 10b: the station of chapter 10b's scenes
 * (gMapScriptTable points their maps at gs191, the slot of Red's Great Canyon
 * entrance, which the sky build does not use). See
 * documentation/Features/SkyChapter10b.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d07p01_scenes.scene; the build compiles them into
 * sky_d07p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d07p01_scenes.h"

static const struct GroundLink s_gs191_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs191 = { LPARRAY(s_gs191_groups), s_gs191_links };
