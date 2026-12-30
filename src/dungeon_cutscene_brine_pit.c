/*
 * Explorers of Sky demake, chapter 18: the fight at Brine Cave Pit (EoS
 * dungeon 37's fixed floor 8: Kabutops L42 and two Omastar), in Red's Skarmory
 * room patched with EoS's (src/sky_story.c sBrinePit). The words before it are
 * the ground scene's (m23a0706), so the room only wipes to the boss music.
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
#include "constants/dungeon.h"
#include "constants/emotions.h"
#include "constants/fixed_rooms.h"
#include "constants/monster.h"
#include "constants/weather.h"
#include "sky_story.h"
#include "sky_boss_wipe.h"
#include "structs/str_dungeon.h"


/* Called from sub_80847D4 before the fixed-room cutscene lookup (the room's
 * own entry would run Skarmory's cutscene). */
bool8 SkyStory_TrySetBrinePitCutscene(void)
{
    /* (chapter 19's summit, EoS 40 on Red's Western Cave, is set up the same
     * way: without this the Skarmory room runs Skarmory's cutscene and the
     * game resets) */
    if (!SkyStory_IsBrinePit(gDungeon->unk644.dungeonLocation.id)
        && !SkyStory_IsPeakFight(gDungeon->unk644.dungeonLocation.id) /* Sky Peak's two fights */
        && !SkyStory_IsArcPit(gDungeon->unk644.dungeonLocation.id)    /* Froslass, Gyarados */
        && gDungeon->unk644.dungeonLocation.id != DUNGEON_WESTERN_CAVE
        && gDungeon->unk644.dungeonLocation.id != DUNGEON_FANTASY_STRAIT) /* the graduation exam's Luminous Spring */
        return FALSE;
    if (gDungeon->fixedRoomNumber != FIXED_ROOM_MT_STEEL_SKARMORY)
        return FALSE;
    gDungeon->cutscene = CUTSCENE_SKY_BRINE_PIT;
    gDungeon->unk644.unk31 = 1;
    sub_807E5E4(WEATHER_CLEAR);
    return TRUE;
}

/* Floor setup: the team on its slots facing Kabutops, Kabutops facing them, the
 * camera between them. */
void SkyStory_BrinePitSetup(void)
{
    Entity *leaderEntity = CutsceneGetLeader();
    Entity *bossEntity = GetEntityFromMonsterBehavior(BEHAVIOR_SKARMORY);

    sub_8085374();
    sub_80854D4();
    sub_8085930(DIRECTION_NORTH);
    sub_80855E4(sub_8086A54); /* the team in cutscene mode, shown (no walk-in) */
    sub_808563C(sub_8086A54);
    if (EntityIsValid(bossEntity))
        SetFacingDirection(bossEntity, DIRECTION_SOUTH);
    sub_8085860(leaderEntity->pos.x - 1, leaderEntity->pos.y - 2);
}

/* The boss wipe, then Boss Battle!. */
void SkyStory_BrinePitPreFightDialogue(void)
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

/* The dungeon is won once all three are down. */
void SkyStory_HandleBrinePitBossFaint(u8 monsterBehavior)
{
    s32 i, standing = 0;

    /* (counted, not told apart by behavior: the summit's Sableye share theirs) */
    for (i = 0; i < DUNGEON_MAX_WILD_POKEMON; i++) {
        if (EntityIsValid(gDungeon->wildPokemon[i]))
            standing++;
    }
    if (standing <= 1) /* the one fainting */
        gDungeon->unk2 = DUNGEON_UNK2_1;
}

#endif /* SKY_STORY */
