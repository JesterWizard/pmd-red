/*
 * Explorers of Sky demake, EoS's M22 scripts: the station of their scenes
 * (gMapScriptTable points their maps at gs201, the slot of Red's Mt. Freeze
 * entrance, which the sky build does not use). See
 * documentation/Features/SkyChapter17.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d11p01_scenes.scene; the build compiles them into
 * sky_d11p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d11p01_scenes.h"

static const struct GroundLink s_gs201_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs201 = { LPARRAY(s_gs201_groups), s_gs201_links };
