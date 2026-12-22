#include "global.h"
#include "globaldata.h"
#include "dungeon_jobs.h"
#include "dungeon_strings.h"
#include "dungeon_util.h"
#include "dungeon_message.h"
#include "dungeon_misc.h"
#include "dungeon_logic.h"
#include "dungeon_range.h"
#include "string_format.h"
#include "code_80958E8.h"
#include "dungeon_8041AD0.h"
#include "mailbox.h"
#include "items.h"
#include "pokemon.h"
#include "structs/str_dungeon.h"
#include "constants/dungeon.h"
#include "constants/dungeon_exit.h"
#include "constants/mailbox.h"
#include "constants/wonder_mail.h"
#include "runtime.h"
#ifdef SKY_STORY
#include "event_flag.h"
#include "constants/event_flag.h"
#endif

/* Portrait for dungeon job thank-you lines when show_dungeon_portraits is on. */
static struct MonDialogueSpriteInfo *JobThankYouPortrait(struct MonDialogueSpriteInfo *out, s16 species)
{
    if (!gRuntimeConfig.show_dungeon_portraits)
        return NULL;
    out->species = species;
    out->spriteId = 0;
    return out;
}

/* Narration and leave lines have no portrait; thank-you speech may show one. */
static void DisplayJobCompletionDialogue_Async(struct MonDialogueSpriteInfo *portrait,
                                               const u8 *narration, const u8 *thankYou, const u8 *left)
{
    DisplayDungeonMessage_Async(NULL, narration, 1);
    DisplayDungeonMessage_Async(portrait, thankYou, 1);
    DisplayDungeonMessage_Async(NULL, left, 1);
}

void sub_80842F0(void)
{
    s32 i;

    gDungeon->unk644.unk33 = 0;
    gDungeon->unk644.unk46 = 0;
    gDungeon->unk644.outlawHunt = 0;
    if (gDungeon->unk644.missionKind != DUNGEON_MISSION_ACCEPTEDJOB_RELATED)
        return;

    for (i = 0; i < MAX_ACCEPTED_JOBS; i++) {
        WonderMail *jobSlot = GetJobSlotInfo(i);
        if (jobSlot->mailType == MAIL_TYPE_TAKEN_JOB) {
            if (gDungeon->unk644.dungeonLocation.id == jobSlot->dungeonSeed.location.id
                && gDungeon->unk644.dungeonLocation.floor == jobSlot->dungeonSeed.location.floor
                && jobSlot->missionType != WONDER_MAIL_MISSION_TYPE_FIND_ITEM)
            {
                if (jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_DELIVER_ITEM) {
                    gDungeon->unk644.unk46 = jobSlot->targetItem;
                    gDungeon->unk644.unk44 = jobSlot->targetSpecies;
                    gDungeon->unk9 = 1;
                }
                else if (jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_OUTLAW_HUNT) {
                    gDungeon->unk644.unk44 = jobSlot->targetSpecies;
                    gDungeon->unk644.outlawHunt = 1;
                    gDungeon->unk9 = 1;
                }
                else if (jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_RESCUE_CLIENT
                    || jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_ESCORT_CLIENT
                    || jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_RESCUE_TARGET) {
                    gDungeon->unk644.unk44 = jobSlot->targetSpecies;
                    if (jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_ESCORT_CLIENT) {
                        gDungeon->unk644.unk33 = 1;
                    }
                    gDungeon->unk9 = 1;
                }
            }
        }
    }
}

void sub_80843BC(s32 id)
{
    s32 i;
    s32 id_s32 = (s16) id;

    for (i = 0; i < MAX_ACCEPTED_JOBS; i++) {
        WonderMail *jobSlot = GetJobSlotInfo(i);
        if (jobSlot->mailType == MAIL_TYPE_TAKEN_JOB) {
            if (gDungeon->unk644.dungeonLocation.id == jobSlot->dungeonSeed.location.id
                && (gDungeon->unk644.dungeonLocation.floor == jobSlot->dungeonSeed.location.floor)
                && (jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_RESCUE_CLIENT
                    || jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_DELIVER_ITEM
                    || jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_ESCORT_CLIENT
                    || jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_RESCUE_TARGET
                    || jobSlot->missionType == WONDER_MAIL_MISSION_TYPE_OUTLAW_HUNT)
                && id_s32 == jobSlot->targetSpecies) {
                    jobSlot->mailType = MAIL_TYPE_UNK8;
#ifdef SKY_STORY
                    /* EoS's $REQUEST_CLEAR_COUNT: chapter 4's days count the
                     * jobs done (src/data/ground/sky/sky_ch4_events.h) */
                    if (GetScriptVarValue(NULL, CLEAR_COUNT) < 100)
                        SetScriptVarValue(NULL, CLEAR_COUNT, GetScriptVarValue(NULL, CLEAR_COUNT) + 1);
#endif
                }
            }
    }
}

void CompleteOutlawHuntAfterDefeat_Async(s16 species)
{
    if (!gDungeon->unk644.outlawHunt)
        return;

    sub_80843BC(species);
    gDungeon->unk644.outlawHunt = 0;
    gDungeon->unk644.unk44 = 0;

    DisplayDungeonMessage_Async(0, gOutlawDefeatedMsg, 1);
    sub_804178C_Async(TRUE);
    while (TRUE) {
        if (DisplayDungeonYesNoMessage_Async(0, gUnknown_80FA36C, 1) == 1) {
            if (DisplayDungeonYesNoMessage_Async(0, gUnknown_80FA394, 0) == 1) {
                gDungeon->unk4 = 1;
                gDungeon->unk11 = 2;
                return;
            }
        }
        else if (DisplayDungeonYesNoMessage_Async(0, gUnknown_80FA3B8, 0) == 1) {
            return;
        }
    }
}

void sub_8084424(void)
{
    s32 i;

    for (i = 0; i < MAX_ACCEPTED_JOBS; i++) {
        WonderMail *jobSlot = GetJobSlotInfo(i);
        if (jobSlot->mailType == MAIL_TYPE_UNK8) {
            jobSlot->mailType = MAIL_TYPE_UNK9;
        }
    }
}

void sub_8084448(Entity *pokemon)
{
    s32 i;
    const u8 *str;
    EntityInfo *entInfo = GetEntInfo(pokemon);
    struct MonDialogueSpriteInfo dialogueInfo;
    struct MonDialogueSpriteInfo *portrait;

    SubstitutePlaceholderStringTags(gFormatBuffer_Monsters[0],GetLeader(),0);
    SubstitutePlaceholderStringTags(gFormatBuffer_Monsters[1],pokemon,0);
    if (!sub_8070BC0(pokemon)) {
        DisplayDungeonMessage_Async(0,gUnknown_80FA464,1);
        return;
    }

    portrait = JobThankYouPortrait(&dialogueInfo, entInfo->apparentID);

    if (gDungeon->unk644.unk46 != 0) {
        if (DisplayDungeonYesNoMessage_Async(0, gUnknown_80FA32C, 1) != 1)
            return;
        BufferItemName(gFormatBuffer_Items[0], gDungeon->unk644.unk46, 0);
        for (i = 0; i < INVENTORY_SIZE; i++) {
            Item *item = &gTeamInventoryRef->teamItems[i];
            if (ItemExists(item)
                && !(item->flags & ITEM_FLAG_IN_SHOP)
                && !(item->flags & ITEM_FLAG_STICKY && (item->flags & ITEM_FLAG_SET))
                && item->id == gDungeon->unk644.unk46)
            {
                break;
            }
        }

        if (i == INVENTORY_SIZE) {
            DisplayDungeonMessage_Async(0, gUnknown_80FA448, 1);
            return;
        }
        ZeroOutItem(&gTeamInventoryRef->teamItems[i]);
        FillInventoryGaps();
        DisplayJobCompletionDialogue_Async(portrait, gUnknown_80FA2B0,
                                           gJobDeliverThankYouMsg, gJobDeliverLeftMsg);
        str = gUnknown_80FA370;
    }
    else {
        if (DisplayDungeonYesNoMessage_Async(0, gUnknown_80FA2F0, 1) != 1)
            return;
        DisplayJobCompletionDialogue_Async(portrait, gUnknown_80FA260,
                                           gJobRescueThankYouMsg, gJobRescueEscapedMsg);
        str = gUnknown_80FA36C;
    }

    sub_80843BC(entInfo->id);
    sub_8042A34(&pokemon->pos);
    HandleFaint_Async(pokemon,DUNGEON_EXIT_DELETED_FOR_EVENT,0);
    sub_804178C_Async(TRUE);
    while (TRUE) {
        if (DisplayDungeonYesNoMessage_Async(0,str,1) == 1) {
            if (DisplayDungeonYesNoMessage_Async(0,gUnknown_80FA394,0) == 1) {
                gDungeon->unk4 = 1;
                gDungeon->unk11 = 2;
                return;
            }
        }
        else if (DisplayDungeonYesNoMessage_Async(0,gUnknown_80FA3B8,0) == 1) {
            return;
        }
    }
}

void sub_80845E0(Entity *pokemon)
{
    s32 i;
    EntityInfo *info1 = GetEntInfo(pokemon);
    Entity *entity = NULL;
    EntityInfo *info2 = NULL;
    SubstitutePlaceholderStringTags(gFormatBuffer_Monsters[0],GetLeader(),0);
    SubstitutePlaceholderStringTags(gFormatBuffer_Monsters[1],pokemon,0);
    if (!sub_8070BC0(pokemon)) {
        DisplayDungeonMessage_Async(0,gUnknown_80FA530,1);
        return;
    }

    for (i = 0; i < MAX_TEAM_MEMBERS; i++) {
        Entity *teamMon = gDungeon->teamPokemon[i];
        if (EntityIsValid(teamMon)) {
            if (IsExperienceLocked(GetEntInfo(teamMon)->joinedAt.id)) {
                entity = teamMon;
                info2 = GetEntInfo(teamMon);
                break;
            }
        }
    }
    if (entity == NULL) {
        DisplayDungeonMessage_Async(0,gUnknown_80FA52C,1);
        return;
    }

    SubstitutePlaceholderStringTags(gFormatBuffer_Monsters[2],entity,0);
    if (!sub_8070BC0(entity)) {
        DisplayDungeonMessage_Async(0,gUnknown_80FA54C,1);
        return;
    }
    if (!CanSeeTarget(pokemon,entity)) {
        DisplayDungeonMessage_Async(0,gUnknown_80FA500,1);
        return;
    }

    {
        struct MonDialogueSpriteInfo dialogueInfo;
        /* Escort thank-you is from the client (POKEMON_2 / entity). */
        DisplayJobCompletionDialogue_Async(JobThankYouPortrait(&dialogueInfo, info2->apparentID),
                                           gUnknown_80FA4D4, gJobEscortThankYouMsg, gJobEscortLeftMsg);
    }
    sub_80843BC(info1->id);
    info2->joinedAt.id = gDungeon->unk644.dungeonLocation.id;
    sub_8042A34(&pokemon->pos);
    sub_8042A34(&entity->pos);
    HandleFaint_Async(pokemon,DUNGEON_EXIT_DELETED_FOR_EVENT,0);
    HandleFaint_Async(entity,DUNGEON_EXIT_DELETED_FOR_EVENT,0);
    sub_804178C_Async(TRUE);
    while (TRUE) {
        if (DisplayDungeonYesNoMessage_Async(0,gUnknown_80FA4D8,1) == 1) {
            if (DisplayDungeonYesNoMessage_Async(0,gUnknown_80FA394,0) == 1) {
                gDungeon->unk4 = 1;
                gDungeon->unk11 = 2;
                return;
            }
        }
        else if (DisplayDungeonYesNoMessage_Async(0,gUnknown_80FA3B8,0) == 1) {
            return;
        }
    }
}

void sub_8084778(void)
{
    s32 i;
    WonderMail *wm;

    InlineStrcpy(gFormatBuffer_Monsters[3], "??????");

    for (i = 0; i < MAX_ACCEPTED_JOBS; i++) {
        wm = GetJobSlotInfo(i);
        if (wm->mailType == MAIL_TYPE_TAKEN_JOB && gDungeon->unk644.dungeonLocation.id == wm->dungeonSeed.location.id && wm->missionType == WONDER_MAIL_MISSION_TYPE_ESCORT_CLIENT) {
            CopyCyanMonsterNametoBuffer(gFormatBuffer_Monsters[3], wm->targetSpecies);
            break;
        }
    }
}
