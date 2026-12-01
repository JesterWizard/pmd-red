/*
 * Explorers of Sky demake: the Groudon fight at Steam Cave Peak (chapter 10).
 *
 * EoS plays the peak as dungeon 16 (fixed floor 3), entered from the end of
 * m10a0905 (first fight) or m10a1001 (again) on the ground map D10P41A:
 * bgm_FadeOut, two white flashes, CORO_BOSS_WIPE_FUNC and
 * main_EnterDungeon(16, 30). The GBA plays the peak as a Magma Cavern Pit run
 * (SCRIPT_DUNGEON_MAGMA_CAVERN_PIT, src/sky_story.c sSteamCavePeak): the scene
 * on the ground ends with Groudon's last roar; the flashes, the transition
 * (src/sky_boss_wipe.c) and Boss Battle! play here in the boss room, which is
 * Red's Skarmory room (FIXED_ROOM_MT_STEEL_SKARMORY) patched with EoS's fixed
 * floor; Groudon takes Skarmory's slot (BEHAVIOR_SKARMORY). Red's Magma Cavern
 * Pit cutscene flags mark the peak reached and cleared.
 * documentation/Features/SkyChapter10.md.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "dungeon_cutscene.h"
#include "dungeon_message.h"
#include "dungeon_music.h"
#include "dungeon_util.h"
#include "dungeon_vram.h"
#include "dungeon_mon_sprite_render.h"
#include "exclusive_pokemon.h"
#include "pokemon.h"
#include "weather.h"
#include "constants/cutscenes.h"
#include "constants/direction.h"
#include "constants/emotions.h"
#include "constants/fixed_rooms.h"
#include "constants/monster.h"
#include "constants/weather.h"
#include "sky_story.h"
#include "sky_boss_wipe.h"
#include "structs/str_dungeon.h"


/* Called from sub_80847D4 before the fixed-room cutscene lookup (the room's
 * own entry would run Skarmory's cutscene). */
bool8 SkyStory_TrySetSteamCavePeakCutscene(void)
{
    if (!SkyStory_IsSteamCavePeak(gDungeon->unk644.dungeonLocation.id))
        return FALSE;
    if (gDungeon->fixedRoomNumber != FIXED_ROOM_MT_STEEL_SKARMORY)
        return FALSE;
    gDungeon->cutscene = CUTSCENE_STEAM_CAVE_PEAK;
    SetTempCutsceneFlag(CUTSCENE_FLAG_MAGMA_CAVERN_PIT_REACHED);
    gDungeon->unk644.unk31 = 1;
    sub_807E5E4(WEATHER_CLEAR);
    return TRUE;
}

/* Floor setup (sub_80848F0): the team on its slots facing Groudon, Groudon
 * facing them, the camera between them. Silence: the scene on the ground
 * faded Steam Cave's music out. */
void SkyStory_SteamCavePeakSetup(void)
{
    Entity *leaderEntity = CutsceneGetLeader();
    Entity *groudonEntity = GetEntityFromMonsterBehavior(BEHAVIOR_SKARMORY);

    sub_8085374();
    sub_80854D4();
    sub_8085930(DIRECTION_NORTH);
    sub_80855E4(sub_8086A54); /* the team in cutscene mode, shown (no walk-in) */
    sub_808563C(sub_8086A54);
    if (EntityIsValid(groudonEntity))
        SetFacingDirection(groudonEntity, DIRECTION_SOUTH);
    sub_8085860(leaderEntity->pos.x - 1, leaderEntity->pos.y - 2);
    CopyMonsterNameToBuffer(gFormatBuffer_Monsters[2], MONSTER_GROUDON);
}

/* EoS m10a0905's end: two white flashes (se 5143), CORO_BOSS_WIPE_FUNC; the
 * fight fades in with Boss Battle!. */
void SkyStory_SteamCavePeakPreFightDialogue(void)
{
    Entity *leaderEntity = CutsceneGetLeader();

    DungeonWaitFrames_Async(20, 0x46);
    SkyBossWipe_Start();
    ShiftCameraToPosition(&leaderEntity->pixelPos, 0x10); /* 17 frames */
    SkyBossWipe_HoldWhite(136 - 17 - 4);
    DungeonStartNewBGM(MUS_SKY_BOSS_BATTLE);
    SkyBossWipe_HoldWhite(4);
    SkyBossWipe_FadeIn();
}

/* The dungeon is won once Groudon is down (EoS fixed floor 3: "exit the
 * floor when the enemies are defeated"). */
void SkyStory_HandleSteamCavePeakBossFaint(u8 monsterBehavior)
{
    s32 i;

    for (i = 0; i < DUNGEON_MAX_WILD_POKEMON; i++) {
        Entity *entity = gDungeon->wildPokemon[i];
        if (EntityIsValid(entity) && GetEntInfo(entity)->monsterBehavior != monsterBehavior)
            return;
    }
    SetTempCutsceneFlag(CUTSCENE_FLAG_MAGMA_CAVERN_PIT_COMPLETE);
    gDungeon->unk2 = DUNGEON_UNK2_1;
}

#endif /* SKY_STORY */
