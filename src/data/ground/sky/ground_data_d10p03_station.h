/*
 * Explorers of Sky demake, chapter 17: the station of chapter 17's scenes
 * (gMapScriptTable points their maps at gs200, the slot of Red's Frosty
 * Forest middle, which the sky build does not use). See
 * documentation/Features/SkyChapter17.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d10p03_scenes.scene; the build compiles them into
 * sky_d10p03_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d10p03_scenes.h"

static const struct GroundLink s_gs200_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs200 = { LPARRAY(s_gs200_groups), s_gs200_links };
