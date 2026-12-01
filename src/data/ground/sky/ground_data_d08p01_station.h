/*
 * Explorers of Sky demake, chapter 12: the station of chapter 12's scenes
 * (gMapScriptTable points their maps at gs193, the slot of Red's Lapis Cave
 * entrance, which the sky build does not use). See
 * documentation/Features/SkyChapter12.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d08p01_scenes.scene; the build compiles them into
 * sky_d08p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d08p01_scenes.h"

static const struct GroundLink s_gs193_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs193 = { LPARRAY(s_gs193_groups), s_gs193_links };
