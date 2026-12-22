/*
 * Explorers of Sky demake: the Grovyle fight at Crystal Lake (chapter 12).
 *
 * EoS plays the lake as dungeon 26 (fixed floor 6: Grovyle), entered from the
 * end of m15b0909 on the ground map D17P45A: main_EnterDungeon(26, 30). The
 * GBA plays it as a Pitfall Valley run (SCRIPT_DUNGEON_PITFALL_VALLEY,
 * src/sky_story.c sCrystalLake) in Red's Skarmory room patched with EoS's
 * fixed floor; Grovyle takes Skarmory's slot (BEHAVIOR_SKARMORY). The
 * transition (src/sky_boss_wipe.c) and Boss Battle! play here; the dungeon is
 * won once Grovyle is down. Won or lost, EoS goes on with EVENT_M15_10_12
 * (SKY_CH12_GETOUT_EVENT). documentation/Features/SkyChapter12.md.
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
bool8 SkyStory_TrySetCrystalLakeCutscene(void)
{
    if (!SkyStory_IsCrystalLake(gDungeon->unk644.dungeonLocation.id))
        return FALSE;
    if (gDungeon->fixedRoomNumber != FIXED_ROOM_MT_STEEL_SKARMORY)
        return FALSE;
    gDungeon->cutscene = CUTSCENE_CRYSTAL_LAKE;
    gDungeon->unk644.unk31 = 1;
    sub_807E5E4(WEATHER_CLEAR);
    return TRUE;
}

/* Floor setup (sub_80848F0): the team on its slots facing Grovyle, Grovyle
 * facing them, the camera between them. Silence: m15b0909 faded the music out. */
void SkyStory_CrystalLakeSetup(void)
{
    Entity *leaderEntity = CutsceneGetLeader();
    Entity *grovyleEntity = GetEntityFromMonsterBehavior(BEHAVIOR_SKARMORY);

    sub_8085374();
    sub_80854D4();
    sub_8085930(DIRECTION_NORTH);
    sub_80855E4(sub_8086A54); /* the team in cutscene mode, shown (no walk-in) */
    sub_808563C(sub_8086A54);
    if (EntityIsValid(grovyleEntity))
        SetFacingDirection(grovyleEntity, DIRECTION_SOUTH);
    sub_8085860(leaderEntity->pos.x - 1, leaderEntity->pos.y - 2);
    CopyMonsterNameToBuffer(gFormatBuffer_Monsters[2], MONSTER_GROVYLE);
}

/* EoS m15b0909's end: two white flashes (se 5143), CORO_BOSS_WIPE_FUNC; the
 * fight fades in with Boss Battle!. */
void SkyStory_CrystalLakePreFightDialogue(void)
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

/* The dungeon is won once Grovyle is down (EoS fixed floor 6: "exit the
 * floor when the enemies are defeated"). Red has no cutscene flag of its own
 * for Pitfall Valley's run: none is set. */
void SkyStory_HandleCrystalLakeBossFaint(u8 monsterBehavior)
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
