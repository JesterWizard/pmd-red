/*
 * Explorers of Sky demake, EoS's M22 scripts (chapter 18, from the beach to the
 * Hidden Land's shore): the station of their scenes (gMapScriptTable points
 * their maps at gs202, the slot of Red's Mt. Freeze middle, which the sky build
 * does not use). See documentation/Features/SkyChapter18.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d11p02_scenes.scene; the build compiles them into
 * sky_d11p02_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d11p02_scenes.h"

static const struct GroundLink s_gs202_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs202 = { LPARRAY(s_gs202_groups), s_gs202_links };
