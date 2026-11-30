/*
 * Explorers of Sky demake, chapter 4: the station of chapter 4's scenes
 * (gMapScriptTable points their maps at gs182, the slot of Red's Mt. Steel
 * entrance, which the sky build does not use). See
 * documentation/Features/SkyChapter4.md.
 *
 * The scene scripts, actors and sectors are in
 * events/sky/scenes/sky_d03p01_scenes.scene; the build compiles them into
 * sky_d03p01_scenes.h (tools/event_editor/scenes.py, documentation/EventEditor.md).
 * Group 0 is a placeholder, 1-11 EoS's scenes (src/data/ground/sky/sky_ch4_events.h
 * lists them).
 */
#include "sky_d03p01_scenes.h"

static const struct GroundLink s_gs182_links[] = {
    /* link   0 */ { { /*x*/   0, /*y*/   0, /*flags*/ 0, 0 }, /*w*/  1, /*h*/  1, /*ret*/ 1, /*?*/ 0 }, /* placeholder */
};

const GroundScriptHeader gGroundScript_gs182 = { LPARRAY(s_gs182_groups), s_gs182_links };
