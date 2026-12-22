/*
 * Explorers of Sky demake: the Manectric fight at Amp Clearing (chapter 10b).
 *
 * EoS plays the clearing as dungeon 19 (fixed floor 4: Manectric and eight
 * Electrike), entered from the end of m12a0801 (first fight) or m12a0901
 * (again) on the ground map ED1241A: two white flashes, CORO_BOSS_WIPE_FUNC
 * and main_EnterDungeon(19, 30). The GBA plays it as a Sky Tower run
 * (SCRIPT_DUNGEON_SKY_TOWER, src/sky_story.c sAmpClearing) in Red's Skarmory
 * room patched with EoS's fixed floor (its top 12 rows: the clearing), as
 * Steam Cave Peak: Manectric takes Skarmory's slot (BEHAVIOR_SKARMORY), the
 * Electrike Gengar's (BEHAVIOR_GENGAR). The transition (src/sky_boss_wipe.c)
 * and Boss Battle! play here; the dungeon is won once all nine are down. Red's
 * Sky Tower Summit cutscene flags mark the clearing reached and cleared.
 * documentation/Features/SkyChapter10b.md.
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
bool8 SkyStory_TrySetAmpClearingCutscene(void)
{
    if (!SkyStory_IsAmpClearing(gDungeon->unk644.dungeonLocation.id))
        return FALSE;
    if (gDungeon->fixedRoomNumber != FIXED_ROOM_MT_STEEL_SKARMORY)
        return FALSE;
    gDungeon->cutscene = CUTSCENE_AMP_CLEARING;
    SetTempCutsceneFlag(CUTSCENE_FLAG_SKY_TOWER_SUMMIT_REACHED);
    gDungeon->unk644.unk31 = 1;
    sub_807E5E4(WEATHER_CLEAR);
    return TRUE;
}

/* Floor setup (sub_80848F0): the team on its slots facing north, Manectric
 * and the Electrike facing them, the camera on the team. */
void SkyStory_AmpClearingSetup(void)
{
    Entity *leaderEntity = CutsceneGetLeader();
    s32 i;

    sub_8085374();
    sub_80854D4();
    sub_8085930(DIRECTION_NORTH);
    sub_80855E4(sub_8086A54); /* the team in cutscene mode, shown (no walk-in) */
    sub_808563C(sub_8086A54);
    for (i = 0; i < DUNGEON_MAX_WILD_POKEMON; i++) {
        Entity *entity = gDungeon->wildPokemon[i];
        if (EntityIsValid(entity))
            SetFacingDirection(entity, DIRECTION_SOUTH);
    }
    sub_8085860(leaderEntity->pos.x, leaderEntity->pos.y - 2);
    CopyMonsterNameToBuffer(gFormatBuffer_Monsters[2], MONSTER_MANECTRIC);
}

/* EoS m12a0801's end: two white flashes (se 5143; the scene plays them),
 * CORO_BOSS_WIPE_FUNC; the fight fades in with Boss Battle!. */
void SkyStory_AmpClearingPreFightDialogue(void)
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

/* The dungeon is won once Manectric and every Electrike are down (EoS fixed
 * floor 4: "exit the floor when the enemies are defeated"); `entity` is the
 * one fainting now. */
void SkyStory_HandleAmpClearingBossFaint(Entity *fainted)
{
    s32 i;

    for (i = 0; i < DUNGEON_MAX_WILD_POKEMON; i++) {
        Entity *entity = gDungeon->wildPokemon[i];
        if (entity != fainted && EntityIsValid(entity) && GetEntInfo(entity)->HP > 0)
            return;
    }
    SetTempCutsceneFlag(CUTSCENE_FLAG_SKY_TOWER_SUMMIT_COMPLETE);
    gDungeon->unk2 = DUNGEON_UNK2_1;
}

#endif /* SKY_STORY */
