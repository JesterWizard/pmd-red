/*
 * Explorers of Sky demake, EoS's M22 scripts (chapter 18, the guild's Brine Cave
 * expedition): the station of their scenes (gMapScriptTable points
 * their maps at gs203, the slot of Red's Mt. Freeze peak, which the sky build
 * does not use). See documentation/Features/SkyChapter18.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d11p03_scenes.scene; the build compiles them into
 * sky_d11p03_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 */
#include "sky_d11p03_scenes.h"

static const struct GroundLink s_gs203_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs203 = { LPARRAY(s_gs203_groups), s_gs203_links };
