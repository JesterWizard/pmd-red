/*
 * Explorers of Sky demake, chapter 13: the station of chapter 13's scenes
 * (gMapScriptTable points their maps at gs195, the slot of Red's Mt. Blaze
 * entrance, which the sky build does not use). See
 * documentation/Features/SkyChapter13.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d09p01_scenes.scene; the build compiles them into
 * sky_d09p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d09p01_scenes.h"

static const struct GroundLink s_gs195_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs195 = { LPARRAY(s_gs195_groups), s_gs195_links };
