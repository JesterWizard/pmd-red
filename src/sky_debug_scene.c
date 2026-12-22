/*
 * Explorers of Sky demake: the debug menu's Scenes (Start in free roam, with
 * the runtime option debug_menu on): skip to any EoS scene the demo plays.
 *
 * The list is generated at build time by tools/make_sky_debug_scenes.py
 * (src/data/sky_debug_scenes.h, included by src/ground_event_data.c): one
 * script a scene, which sets the scenario the scene starts at and plays the
 * rest of its story event from there, so the story goes on as it would.
 * Picking one (src/custom_debug_menu.c) only queues it; once the menu has
 * closed, the ground loop (src/ground_main.c) runs it as an event
 * (SKY_DEBUG_SCENE_EVENT, whose script GetFunctionScript takes from the list).
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "ground_map.h"
#include "sky_story.h"
#include "textbox.h"

static EWRAM_INIT s16 sSkyDebugScene = -1;     /* the scene the event plays */
static EWRAM_INIT bool8 sSkyDebugScenePending = FALSE;

void SkyDebugScene_Request(s32 index)
{
    if (index < 0 || index >= gSkyDebugSceneCount)
        return;
    sSkyDebugScene = index;
    sSkyDebugScenePending = TRUE;
}

/* the event's script (GetFunctionScript, src/ground_script.c) */
const struct ScriptCommand *SkyDebugScene_Script(void)
{
    if (sSkyDebugScene < 0 || sSkyDebugScene >= gSkyDebugSceneCount)
        return gSkyDebugScenes[0].script;
    return gSkyDebugScenes[sSkyDebugScene].script;
}

/* Every ground frame (src/ground_main.c): start a queued scene once the
 * debug menu has closed. */
void SkyDebugScene_Poll(void)
{
    if (!sSkyDebugScenePending || IsTextboxOpen_809A750())
        return;
    sSkyDebugScenePending = FALSE;
    GroundMap_ExecuteEvent(SKY_DEBUG_SCENE_EVENT, FALSE);
}

#endif /* SKY_STORY */
