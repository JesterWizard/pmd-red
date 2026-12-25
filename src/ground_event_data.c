#include "global.h"
#include "data_script.h"

#define FAKE_FILENAME "../data/ground/ground_event_data.c"

#include "globaldata.h"
#include "sky_story.h"
#include "data/ground/ground_event_data.h"
#ifdef SKY_STORY
/* the debug menu's scenes (generated: tools/make_sky_debug_scenes.py) */
#include "sky_debug_scenes.h"
#endif

#ifdef SKY_STORY
/* ground_script.c's own script, here so that tools/pack_scripts.py packs it
 * with the rest (that file only reads scripts). */
const struct ScriptCommand gUnknown_81164E4[] = {
    DEBUGINFO_O(197),
    RET,
};
#endif
