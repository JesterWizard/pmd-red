/*
 * Explorers of Sky demake, chapter 15: the station of chapter 15's scenes
 * (gMapScriptTable points their maps at gs197, the slot of Red's Mt. Blaze
 * end, which the sky build does not use). See
 * documentation/Features/SkyChapter15.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d09p03_scenes.scene; the build compiles them into
 * sky_d09p03_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d09p03_scenes.h"

static const struct GroundLink s_gs197_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs197 = { LPARRAY(s_gs197_groups), s_gs197_links };
