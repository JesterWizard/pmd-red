/*
 * Explorers of Sky demake: Spiritomb's fight (chapter 14, documentation/Features/SkyChapter14.md).
 *
 * EoS plays it as dungeon 31 (fixed floor 7), entered from m18b1101 / m18b1201
 * in the Sealed Ruin's pit. The GBA plays it as a Darknight Relic run
 * (src/sky_story.c sSpiritombRoom) in Red's Skarmory room patched with EoS's
 * fixed floor; Spiritomb takes Skarmory's slot (BEHAVIOR_SKARMORY), as Grovyle
 * at Crystal Lake (src/dungeon_cutscene_crystal_lake.c).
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
bool8 SkyStory_TrySetSpiritombCutscene(void)
{
    if (!SkyStory_IsSpiritombRoom(gDungeon->unk644.dungeonLocation.id))
        return FALSE;
    if (gDungeon->fixedRoomNumber != FIXED_ROOM_MT_STEEL_SKARMORY)
        return FALSE;
    gDungeon->cutscene = CUTSCENE_SPIRITOMB;
    gDungeon->unk644.unk31 = 1;
    sub_807E5E4(WEATHER_CLEAR);
    return TRUE;
}

/* Floor setup (sub_80848F0): the team on its slots facing Spiritomb, Spiritomb
 * facing them, the camera between them. */
void SkyStory_SpiritombSetup(void)
{
    Entity *leaderEntity = CutsceneGetLeader();
    Entity *spiritombEntity = GetEntityFromMonsterBehavior(BEHAVIOR_SKARMORY);

    sub_8085374();
    sub_80854D4();
    sub_8085930(DIRECTION_NORTH);
    sub_80855E4(sub_8086A54); /* the team in cutscene mode, shown (no walk-in) */
    sub_808563C(sub_8086A54);
    if (EntityIsValid(spiritombEntity))
        SetFacingDirection(spiritombEntity, DIRECTION_SOUTH);
    sub_8085860(leaderEntity->pos.x - 1, leaderEntity->pos.y - 2);
    CopyMonsterNameToBuffer(gFormatBuffer_Monsters[2], MONSTER_SPIRITOMB);
}

/* EoS m18b1101's end: the boss wipe, then Boss Battle!. */
void SkyStory_SpiritombPreFightDialogue(void)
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

/* The dungeon is won once Spiritomb is down (EoS fixed floor 7). */
void SkyStory_HandleSpiritombBossFaint(u8 monsterBehavior)
{
    s32 i;

    for (i = 0; i < DUNGEON_MAX_WILD_POKEMON; i++) {
        Entity *entity = gDungeon->wildPokemon[i];
        if (EntityIsValid(entity) && GetEntInfo(entity)->monsterBehavior != monsterBehavior)
            return;
    }
    gDungeon->unk2 = DUNGEON_UNK2_1;
}

#endif /* SKY_STORY */
