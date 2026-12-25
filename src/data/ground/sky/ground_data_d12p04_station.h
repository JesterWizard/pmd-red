/*
 * Explorers of Sky demake, EoS's M26 scripts (chapter 21, the ending):
 * the station of their scenes (gMapScriptTable points their maps at
 * gs206, the slot of Red's Magma Cavern end, which the sky build does
 * not use). See documentation/Features/SkyChapter21.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d12p04_scenes.scene; the build compiles them into
 * sky_d12p04_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d12p04_scenes.h"

static const struct GroundLink s_gs206_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs206 = { LPARRAY(s_gs206_groups), s_gs206_links };
