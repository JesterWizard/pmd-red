/*
 * Explorers of Sky demake: the Mesprit fight at Underground Lake
 * (chapter 11).
 *
 * EoS plays the lake as dungeon 23 (fixed floor 5: Mesprit), entered from
 * the end of m14a0601 (first fight) or m14a0701 (again) on the ground map
 * D15P41A: main_EnterDungeon(23, 0). The GBA plays them as a Howling Forest
 * run (SCRIPT_DUNGEON_HOWLING_FOREST, src/sky_story.c sUndergroundLake) in
 * Red's Skarmory room patched with EoS's fixed floor; Mesprit takes Skarmory's
 * slot (BEHAVIOR_SKARMORY). The transition (src/sky_boss_wipe.c) and Boss
 * Battle! play here; the dungeon is won once Mesprit is down. Red's Howling
 * Forest cutscene flag marks the lake cleared.
 * documentation/Features/SkyChapter11.md.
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
bool8 SkyStory_TrySetUndergroundLakeCutscene(void)
{
    if (!SkyStory_IsUndergroundLake(gDungeon->unk644.dungeonLocation.id))
        return FALSE;
    if (gDungeon->fixedRoomNumber != FIXED_ROOM_MT_STEEL_SKARMORY)
        return FALSE;
    gDungeon->cutscene = CUTSCENE_UNDERGROUND_LAKE;
    gDungeon->unk644.unk31 = 1;
    sub_807E5E4(WEATHER_CLEAR);
    return TRUE;
}

/* Floor setup (sub_80848F0): the team on its slots facing Mesprit, Mesprit
 * facing them, the camera between them. Silence: the scene on the ground
 * faded Quicksand Pit's music out. */
void SkyStory_UndergroundLakeSetup(void)
{
    Entity *leaderEntity = CutsceneGetLeader();
    Entity *mespritEntity = GetEntityFromMonsterBehavior(BEHAVIOR_SKARMORY);

    sub_8085374();
    sub_80854D4();
    sub_8085930(DIRECTION_NORTH);
    sub_80855E4(sub_8086A54); /* the team in cutscene mode, shown (no walk-in) */
    sub_808563C(sub_8086A54);
    if (EntityIsValid(mespritEntity))
        SetFacingDirection(mespritEntity, DIRECTION_SOUTH);
    sub_8085860(leaderEntity->pos.x - 1, leaderEntity->pos.y - 2);
    CopyMonsterNameToBuffer(gFormatBuffer_Monsters[2], MONSTER_MESPRIT);
}

/* EoS m14a0601's end: two white flashes (se 5143), CORO_BOSS_WIPE_FUNC; the
 * fight fades in with Boss Battle!. */
void SkyStory_UndergroundLakePreFightDialogue(void)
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

/* The dungeon is won once Mesprit is down (EoS fixed floor 5: "exit the
 * floor when the enemies are defeated"). */
void SkyStory_HandleUndergroundLakeBossFaint(u8 monsterBehavior)
{
    s32 i;

    for (i = 0; i < DUNGEON_MAX_WILD_POKEMON; i++) {
        Entity *entity = gDungeon->wildPokemon[i];
        if (EntityIsValid(entity) && GetEntInfo(entity)->monsterBehavior != monsterBehavior)
            return;
    }
    SetTempCutsceneFlag(CUTSCENE_FLAG_HOWLING_FOREST_COMPLETE);
    gDungeon->unk2 = DUNGEON_UNK2_1;
}

#endif /* SKY_STORY */
