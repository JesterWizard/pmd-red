/*
 * Explorers of Sky demake, EoS's M25 scripts (chapter 20, the Temporal
 * Tower climb and Primal Dialga): the station of their scenes
 * (gMapScriptTable points their maps at gs205, the slot of Red's Magma
 * Cavern mid, which the sky build does not use). See
 * documentation/Features/SkyChapter20.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d12p02_scenes.scene; the build compiles them into
 * sky_d12p02_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d12p02_scenes.h"

static const struct GroundLink s_gs205_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs205 = { LPARRAY(s_gs205_groups), s_gs205_links };
