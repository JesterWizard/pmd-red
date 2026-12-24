/*
 * Explorers of Sky demake, EoS's M24 scripts (chapter 19, the Hidden Land
 * and the Temporal Tower approach): the station of their scenes
 * (gMapScriptTable points their maps at gs204, the slot of Red's Magma
 * Cavern entry, which the sky build does not use). See
 * documentation/Features/SkyChapter19.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d12p01_scenes.scene; the build compiles them into
 * sky_d12p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d12p01_scenes.h"

static const struct GroundLink s_gs204_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs204 = { LPARRAY(s_gs204_groups), s_gs204_links };
