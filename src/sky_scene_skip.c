/* Explorers of Sky demake: START skips a scene. While skipping, the ground
 * loop (ground_main.c) runs the game several steps a frame and presses A for
 * the text boxes, so a scene plays out in a few seconds with the same results
 * as watching it. It ends where the player has something to do: a question or
 * menu, a mini-game, a dungeon, or the hero back under control. */
#include "global.h"

#ifdef SKY_STORY

#include "constants/input.h"
#include "ground_map.h"
#include "input.h"
#include "sky_scene_skip.h"
#include "textbox.h"

#define SKIP_STEPS 6
/* frames without a scene before the hero counts as back (a scene's next part
 * can start a few frames after the last one ended) */
#define SKIP_END_FRAMES 8

static EWRAM_DATA bool8 sSkipping = FALSE;
static EWRAM_DATA u8 sIdleFrames = 0;
static EWRAM_DATA u8 sFrame = 0;

void SkySceneSkip_Stop(void)
{
    sSkipping = FALSE;
}

/* A scene is playing: a map script, or a box over it (never in a dungeon:
 * the ground mode's data is freed there). */
static bool8 ScenePlaying(void)
{
    return GroundMap_SceneRunning() || (GroundMap_InGround() && IsTextboxOpen_809A750());
}

/* A, every other frame, and nothing held. */
static void PressA(bool8 press)
{
    gRealInputs.held = 0;
    gRealInputs.repeated = 0;
    gRealInputs.shortPress = 0;
    gRealInputs.pressed = press ? A_BUTTON : 0;
}

/* Every time the inputs are read (LoadBufferedInputs), so a card or a picture
 * that runs its own loop goes on too. */
void SkySceneSkip_Poll(void)
{
    if (!sSkipping) {
        if ((gRealInputs.pressed & START_BUTTON) && ScenePlaying() && !Textbox_WaitsForChoice()) {
            sSkipping = TRUE;
            sIdleFrames = 0;
            sFrame = 0;
            gRealInputs.pressed &= ~START_BUTTON;
        }
        return;
    }
    if (ScenePlaying())
        sIdleFrames = 0;
    else if (++sIdleFrames >= SKIP_END_FRAMES)
        sSkipping = FALSE;
    if (!GroundMap_InGround() || Textbox_WaitsForChoice())
        sSkipping = FALSE;
    if (sSkipping)
        PressA(++sFrame & 1);
    else
        PressA(FALSE);
}

s32 SkySceneSkip_Steps(void)
{
    return sSkipping ? SKIP_STEPS : 1;
}

/* Before each step of a skipped frame */
void SkySceneSkip_Input(s32 step)
{
    if (!sSkipping)
        return;
    if (Textbox_WaitsForChoice()) {
        sSkipping = FALSE;
        PressA(FALSE);
        return;
    }
    PressA(step & 1);
}

#endif /* SKY_STORY */
