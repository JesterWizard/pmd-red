#include "global.h"
#include "globaldata.h"
#include "constants/dungeon.h"
#include "constants/monster.h"
#include "structs/menu.h"
#include "structs/str_file_system.h"
#include "structs/str_mon_portrait.h"
#include "window_buffer.h"
#include "code_800D090.h"
#include "code_8015080.h"
#include "code_801B60C.h"
#include "code_801D014.h"
#include "code_803B050.h"
#include "code_80958E8.h"
#include "code_8099360.h"
#include "code_80A26CC.h"
#include "confirm_name_menu.h"
#include "credits1.h"
#include "credits2.h"
#include "custom_debug_menu.h"
#include "dungeon_list_menu.h"
#include "event_flag.h"
#include "felicity_bank.h"
#include "flash.h"
#include "friend_list_menu.h"
#include "game_options.h"
#include "ground_lives.h"
#include "ground_main.h"
#include "custom_portraits.h"
#include "runtime.h"
#include "spinda_cafe.h"
#ifdef SKY_STORY
#include "sky_assembly.h"
#ifdef SKY_STORY
#include "sky_treasure.h"
#include "sky_swap.h"
#endif
#include "sky_story.h"
#endif
#include "ground_map.h"
#include "ground_script.h"
#include "gulpin_shop_801FB50.h"
#include "input.h"
#include "kangaskhan_storage1.h"
#include "kangaskhan_storage2.h"
#include "kecleon_bros1.h"
#include "kecleon_bros4.h"
#include "luminous_cave.h"
#include "mailbox.h"
#include "main_loops.h"
#include "makuhita_dojo1.h"
#include "makuhita_dojo2.h"
#include "memory.h"
#include "music_util.h"
#include "naming_screen.h"
#include "palette_util.h"
#include "pelipper_board.h"
#include "personality_test1.h"
#include "pokemon.h"
#include "portrait_placement.h"
#include "post_office_guide1.h"
#include "save.h"
#include "save_write.h"
#include "script_item.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"
#include "textbox.h"
#include "thank_you_messages.h"
#include "thank_you_wonder_mail.h"
#include "wigglytuff_shop1.h"
#include "wigglytuff_shop3.h"
#include "wonder_mail.h"
#include "wonder_mail_2.h"

#define TEXTBOX_FLAG_NONE 0x0
#define TEXTBOX_FLAG_x1 (1 << 0)
// Unused, but set for almost all flag sets
#define TEXTBOX_FLAG_UNUSED_x2 (1 << 1)
#define TEXTBOX_FLAG_x4 (1 << 2)
#define TEXTBOX_FLAG_x8 (1 << 3)
#define TEXTBOX_FLAG_UNUSED_x10 (1 << 4)
#define TEXTBOX_FLAG_INSTANT_TEXT (1 << 5)
// Both need to be set to wait for the player's button press. One flag would be sufficient in my opinion, but what can you do?
#define TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2 (1 << 6)
#define TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS (1 << 7)
// Speaker's name + dialogue sound
#define TEXTBOX_FLAG_SPEAKER (1 << 8)
// Only dialogue sound
#define TEXTBOX_FLAG_DIALOGUE_SOUND (1 << 9)

// Size: 0x24
typedef struct TextboxPortrait
{
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 speciesID;
    /* 0x04 */ bool8 showPortrait;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ s8 spriteId;
    /* 0x07 */ u8 placementId; // See enum "PortraitPlacementID"
    /* 0x08 */ PixelPos posDelta; // By default 0, 0. Allows to modify the position of the portrait. Can be changed by the scripting command 0x2f.
    /* 0x10 */ MonPortraitMsg monPortrait;
    /* 0x20 */ OpenedFile *faceFile;
} TextboxPortrait;

// Size: 0x408
typedef struct TextboxText
{
    /* 0x0 */ u16 flags;
    /* 0x4 */ u32 unk4;
    /* 0x8 */ u8 buffer[0x400];
} TextboxText;

// Size: 0x10
typedef struct unkStruct_3001B64_unk418
{
    /* 0x0 */ u16 unk0;
    /* 0x4 */ u8 (*unk4)(void);
    /* 0x8 */ void (*unk8)(void);
    /* 0xC */ u32 (*unkC)(void);
} unkStruct_3001B64_unk418;

#define MAX_TEXTBOX_PORTRAITS 10

enum TextboxTypeID
{
    TEXTBOX_TYPE_0,
    TEXTBOX_TYPE_NORMAL,
    TEXTBOX_TYPE_ON_BG_PRESS, // Prints text on a bg without window, waits for the player button press
    TEXTBOX_TYPE_ON_BG_AUTO, // Prints text on a bg, waits 32 frames and then fades out the text
    TEXTBOX_TYPE_4,
};

// Size: R=0x5A8 | B=0x5A6
typedef struct Textbox
{
    /* 0x000 */ u32 type; // See enum "TextboxTypeID"
    /* 0x004 */ s32 endMsgFrames;
    /* 0x008 */ s32 midMsgFrames;
    /* 0x00C */ TextboxText text;
    /* 0x414 */ u32 specialTextKind; // See enum "SpecialTextKind"
    /* 0x418 */ const unkStruct_3001B64_unk418 *unk418;
    /* 0x41C */ const MenuItem *unk41C;
    /* 0x420 */ u32 unk420;
    /* 0x424 */ u32 unk424;
    /* 0x428 */ u32 unk428;
    /* 0x42C */ MonOrStringPtr unk42C;
    /* 0x430 */ s32 unk430; // See enum "ScriptID". Could also be a friend area ID...
    /* 0x434 */ s32 unk434;
    /* 0x438 */ u32 unused438;
    /* 0x43C */ TextboxPortrait portraits[MAX_TEXTBOX_PORTRAITS];
    /* 0x5A4 */ s16 unk5A4; // See enum "ScriptID"
} Textbox;

static IWRAM_INIT Textbox *sTextbox = { NULL };

EWRAM_DATA u16 gUnknown_20399DC = 0; // Some flags
EWRAM_DATA u16 gUnknown_20399DE = 0; // Some flags (set but never read)

#include "data/portrait_placements.h"

static const MenuItem gUnknown_81160E8[] =
{
    { "*Yes", 1 },
    { "No", 0 },
    { NULL, 0 },
};

static const MenuItem gUnknown_811610C[] =
{
    { "Yes", 1 },
    { "*No", 0 },
    { NULL, 0 },
};

static const MenuItem sEmptyMenuItems[] =
{
    { NULL, 0 },
};

static const u32 sScriptTextboxTypes[5] =
{
    [SCRIPT_TEXT_TYPE_INSTANT] =   TEXTBOX_TYPE_NORMAL,
    [SCRIPT_TEXT_TYPE_QUIET] =     TEXTBOX_TYPE_NORMAL,
    [SCRIPT_TEXT_TYPE_NPC] =       TEXTBOX_TYPE_NORMAL,
    [SCRIPT_TEXT_TYPE_LETTER] =    TEXTBOX_TYPE_NORMAL,
    [SCRIPT_TEXT_TYPE_OVERHEARD] = TEXTBOX_TYPE_NORMAL,
};

static const u16 sScriptFlagSets[10] =
{
    [SCRIPT_TEXT_TYPE_INSTANT] =   TEXTBOX_FLAG_UNUSED_x2 | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2 | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS | TEXTBOX_FLAG_INSTANT_TEXT,
    [SCRIPT_TEXT_TYPE_QUIET] =     TEXTBOX_FLAG_UNUSED_x2 | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2 | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS,
    [SCRIPT_TEXT_TYPE_NPC] =       TEXTBOX_FLAG_UNUSED_x2 | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2 | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS | TEXTBOX_FLAG_SPEAKER,
    [SCRIPT_TEXT_TYPE_LETTER] =    TEXTBOX_FLAG_UNUSED_x2 | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2 | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS | TEXTBOX_FLAG_DIALOGUE_SOUND,
    [SCRIPT_TEXT_TYPE_OVERHEARD] = TEXTBOX_FLAG_x1,
    // Are these unused? Potentially they can be used.
    TEXTBOX_FLAG_x1 | TEXTBOX_FLAG_INSTANT_TEXT | TEXTBOX_FLAG_SPEAKER,
    TEXTBOX_FLAG_x1 | TEXTBOX_FLAG_SPEAKER,
    TEXTBOX_FLAG_x1 | TEXTBOX_FLAG_x4 | TEXTBOX_FLAG_x8 | TEXTBOX_FLAG_SPEAKER,
    TEXTBOX_FLAG_x1 | TEXTBOX_FLAG_x4 | TEXTBOX_FLAG_SPEAKER,
    TEXTBOX_FLAG_NONE
};

ALIGNED(4) static const u8 sInvalidText[] = _("{COLOR RED_W}invalidity{RESET}");
ALIGNED(4) static const u8 sUndefineText[] = _("{COLOR RED_W}undefine{RESET}");
ALIGNED(4) static const u8 sSpeechBubbleText[] = _("{SPEECH_BUBBLE}");
ALIGNED(4) static const u8 sYellowSpeechBubbleText[] = _("{COLOR YELLOW_N}{SPEECH_BUBBLE}{RESET}");
ALIGNED(4) static const u8 sYellowStringText[] = _("{COLOR YELLOW_N}%s{RESET}");
#ifdef SKY_STORY
/* EoS: the hero and partner speak in yellow, everyone else in light blue. */
ALIGNED(4) static const u8 sCyanStringText[] = _("{color CYAN_RAW}%s{reset}");

static const u8 *SkySpeakerNameFormat(s32 speakerId)
{
    s16 species = sTextbox->portraits[speakerId].speciesID;
    Pokemon *leader = GetLeaderMon2();
    Pokemon *partner = GetPartnerMon2();

    if (speakerId <= 1
        || (leader != NULL && leader->speciesNum == species)
        || (partner != NULL && partner->speciesNum == species))
        return sYellowStringText;
    return sCyanStringText;
}
#define SPEAKER_NAME_FORMAT(id) SkySpeakerNameFormat(id)

/* EoS's crowd lines ("Everyone: HOORAY!") are written without a speaker: they
 * take "Everyone" as their name, in the others' light blue, not the speech
 * bubble of an unseen voice. */
ALIGNED(4) static const u8 sEveryonePrefix[] = _("Everyone: ");
ALIGNED(4) static const u8 sEveryoneName[] = _("{color CYAN_RAW}Everyone{reset}");
#else
#define SPEAKER_NAME_FORMAT(id) sYellowStringText
#endif

static bool8 IsTextboxOpen_809B40C(TextboxText *a0);
static void ResetAllTextboxPortraits(void);
static void ResetTextbox(void);
static bool8 ScriptPrintTextInternal(TextboxText *ptr, u32 flags_, s32 a2_, const char *text);
// textboxType: See enum "TextboxTypeID"
static bool8 SetTextboxType(u32 textboxType, bool8 unused);
static u8 *sub_809B428(u8 *a0, s32 a1, u8 *a2);
static bool8 sub_809B648(void);
static void sub_809C39C(void);
static void sub_809C3D8(void);
#ifndef SKY_STORY
static void sub_809C414(void);
#endif
static void sub_809C464(void);
static void sub_809C478(void);
static void sub_809C4B0(void);
#ifndef SKY_STORY
static void sub_809C504(void);
#endif
static void sub_809C550(void);

void TextboxInit(void)
{
    ResetDialogueBox();
    sTextbox = MemoryAlloc(sizeof(Textbox), MEMALLOC_GROUP_6);
    sTextbox->type = 0;
    sTextbox->endMsgFrames = -1;
    sTextbox->midMsgFrames = -1;
    gUnknown_20399DC = 0;
    gUnknown_20399DE = 0;
    sub_80095CC(0,0x14);
    ShowWindows(0,1,1);
    sub_8009408(0,0x14);
    ResetTextbox();
    sTextbox->specialTextKind = SPECIAL_TEXT_UNK_0;
    sTextbox->unk418 = NULL;
    sTextbox->unk41C = 0;
    sTextbox->unk420 = 0;
    sTextbox->unk424 = 0;
    sTextbox->unk428 = 0;
    sTextbox->unk42C.str = NULL;
    sTextbox->unk430 = -1;
    sTextbox->unk434 = -1;
    ResetAllTextboxPortraits();
    sTextbox->unk5A4 = -1;
}

void TextboxFree(void)
{
    TextboxResetAll();
    FREE_AND_SET_NULL(sTextbox);
}

void TextboxResetAll(void)
{
    s32 index;

    sTextbox->type = 0;
    sTextbox->endMsgFrames = -1;
    sTextbox->midMsgFrames = -1;
    gUnknown_20399DC = 0;
    gUnknown_20399DE = 0;
    for (index = 0; index < MAX_TEXTBOX_PORTRAITS; index++) {
        ResetTextboxPortrait(index);
    }
    sTextbox->specialTextKind = SPECIAL_TEXT_UNK_0;
    SetTextboxType(TEXTBOX_TYPE_0, TRUE);
}

static bool8 SetTextboxType(u32 textboxType, bool8 unused)
{
    switch (textboxType) {
        case TEXTBOX_TYPE_0:
            ResetTextbox();
            ShowWindows(0,1,1);
            break;
        case TEXTBOX_TYPE_NORMAL:
            ResetTextbox();
            break;
        case TEXTBOX_TYPE_ON_BG_PRESS:
            ResetTextbox();
            break;
        case TEXTBOX_TYPE_ON_BG_AUTO:
            ResetTextbox();
            break;
        case TEXTBOX_TYPE_4:
            ResetTextbox();
            break;
        default:
            ResetTextbox();
            ShowWindows(0,1,1);
            break;
    }
    sTextbox->type = textboxType;
    return TRUE;
}

void sub_809A6E4(u16 r0)
{
    gUnknown_20399DC |= r0;
}

void sub_809A6F8(u16 r0)
{
    gUnknown_20399DC &= ~r0;
}

UNUSED static u16 sub_809A70C(u16 r0)
{
    return gUnknown_20399DC;
}

UNUSED static void nullsub_209(void)
{
}

void SetAutoPressTextboxFrames(s32 frames)
{
    sTextbox->endMsgFrames = frames;
    sTextbox->midMsgFrames = frames;
    SetDialogueBoxAutoPressFrames(frames, frames);
}

void SetAutoPressTextboxMidEndMsgFrames(s32 endMsgFrames, s32 midMsgFrames)
{
    sTextbox->endMsgFrames = endMsgFrames;
    sTextbox->midMsgFrames = midMsgFrames;
    SetDialogueBoxAutoPressFrames(endMsgFrames, midMsgFrames);
}

bool8 IsTextboxOpen_809A750(void)
{
    return IsTextboxOpen_809B40C(&sTextbox->text);
}

bool8 sub_809A768(void)
{
    return FALSE;
}

bool8 ScriptClearTextbox(void)
{
    switch (sTextbox->type) {
        case TEXTBOX_TYPE_ON_BG_AUTO:
            return ScriptPrintTextInternal(&sTextbox->text, TEXTBOX_FLAG_x4, -1, 0);
        case TEXTBOX_TYPE_NORMAL:
        case TEXTBOX_TYPE_ON_BG_PRESS:
            return ScriptPrintTextInternal(&sTextbox->text, TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS | TEXTBOX_FLAG_x4, -1, 0);
        default:
            SetTextboxType(TEXTBOX_TYPE_0, TRUE);
            return FALSE;
    }
}

bool8 ScriptClearTextbox2(void)
{
    switch (sTextbox->type) {
        case TEXTBOX_TYPE_ON_BG_AUTO:
        case TEXTBOX_TYPE_NORMAL:
        case TEXTBOX_TYPE_ON_BG_PRESS:
            return ScriptPrintTextInternal(&sTextbox->text, TEXTBOX_FLAG_x4, -1, 0);
        default:
            SetTextboxType(TEXTBOX_TYPE_0, TRUE);
            return FALSE;
    }
}

static void ResetAllTextboxPortraits(void)
{
    s32 i;
    TextboxPortrait *ptr = &sTextbox->portraits[0];

    for (i = 0; i < MAX_TEXTBOX_PORTRAITS; i++, ptr++) {
        ptr->unk0 = -1;
        ptr->speciesID = MONSTER_NONE;
        ptr->showPortrait = 0;
        ptr->unk5 = 0;
        ptr->spriteId = -1;
        ptr->placementId = 0;
        ptr->posDelta.x = 0;
        ptr->posDelta.y = 0;
        ptr->monPortrait.faceFile = NULL;
        ptr->monPortrait.faceData = NULL;
        ptr->monPortrait.spriteId = 0;
        ptr->faceFile = NULL;
    }
}

void ResetTextboxPortrait(s16 id_)
{
    s32 id = id_;
    TextboxPortrait *ptr = &sTextbox->portraits[id];

    ptr->unk0 = -1;
    ptr->speciesID = MONSTER_NONE;
    ptr->showPortrait = 0;
    ptr->unk5 = 0;
    ptr->spriteId = -1;
    ptr->placementId = 0;
    ptr->posDelta.x = 0;
    ptr->posDelta.y = 0;
    ptr->monPortrait.faceFile = NULL;
    ptr->monPortrait.faceData = NULL;
    ptr->monPortrait.spriteId = 0;
    strcpy(gFormatBuffer_Monsters[id_], sInvalidText);
    strcpy(gFormatBuffer_Names[id_], sInvalidText);
    TRY_CLOSE_FILE_AND_SET_NULL(ptr->faceFile);
}

static bool8 sub_809A8B8(s32 param_1, s32 param_2)
{
    bool8 ret;
    s16 speciesId;
    s32 portraitId = (s16) param_1;
    s16 local_28 = (s16) param_2;
    TextboxPortrait *portraitPtr = &sTextbox->portraits[portraitId];
    bool8 showPortrait = TRUE;
    bool8 byte1 = FALSE;

    TRY_CLOSE_FILE_AND_SET_NULL(portraitPtr->faceFile);

    sub_80A7DDC(&local_28, &speciesId);
    if (local_28 >= 10 && local_28 <= 29) {
        Pokemon *pPVar6 = sub_80A8D54(local_28);
        if (pPVar6 == NULL) {
            showPortrait = FALSE;
        }
        else if (pPVar6 == GetLeaderMon2()) {
            local_28 = 33;
        }
        else if (pPVar6 == GetPartnerMon2()) {
            local_28 = 34;
        }
        else if (pPVar6->dungeonLocation.id == DUNGEON_FROSTY_GROTTO_2
                 || pPVar6->dungeonLocation.id == DUNGEON_HOWLING_FOREST_2
                 || pPVar6->dungeonLocation.id == DUNGEON_POKEMON_SQUARE
                 || pPVar6->dungeonLocation.id == DUNGEON_POKEMON_SQUARE_2)
        {
            switch (speciesId) {
                case MONSTER_SMEARGLE:
                case MONSTER_GARDEVOIR:
                case MONSTER_ABSOL:
                case MONSTER_LATIAS:
                case MONSTER_LATIOS:
                    break;
                default:
                    showPortrait = FALSE;
                    break;
            }
        }
        else {
            switch (speciesId) {
                case MONSTER_ARTICUNO:
                case MONSTER_ZAPDOS:
                case MONSTER_MOLTRES:
                case MONSTER_MEWTWO:
                case MONSTER_RAIKOU:
                case MONSTER_ENTEI:
                case MONSTER_SUICUNE:
                case MONSTER_LUGIA:
                case MONSTER_HO_OH:
                case MONSTER_KYOGRE:
                case MONSTER_GROUDON:
                case MONSTER_RAYQUAZA:
                case MONSTER_JIRACHI:
                case MONSTER_DEOXYS_NORMAL:
                case MONSTER_RAYQUAZA_CUTSCENE:
                    break;
                default:
                    showPortrait = FALSE;
                    break;
            }
        }
    }

    switch (local_28) {
        case 1:
        case 2:
        case 6:
        case 7:
        case 33:
        case 34:
        if (IsStarterMonster(speciesId)
            || (gRuntimeConfig.custom_portraits && HasCustomPortrait(speciesId))) {
            byte1 = TRUE;
        }
        else {
            showPortrait = FALSE;
        }
        break;
    }

    if (local_28 != -1) {
        s32 sVar3 = (s16) sub_80A7AE8(local_28);
        if (sVar3 >= 0) {
            portraitPtr->unk0 = local_28;
            portraitPtr->speciesID = sub_80A8BFC(sVar3);
            strcpy(gFormatBuffer_Monsters[portraitId], sUndefineText);
            strcpy(gFormatBuffer_Names[portraitId], sUndefineText);
            portraitPtr->showPortrait = showPortrait;
            portraitPtr->unk5 = byte1;
            portraitPtr->spriteId = -1;
            portraitPtr->placementId = 0;
            portraitPtr->posDelta.x = 0;
            portraitPtr->posDelta.y = 0;
            portraitPtr->monPortrait.faceFile = NULL;
            portraitPtr->monPortrait.faceData = NULL;
            portraitPtr->monPortrait.spriteId = 0;
            ret = TRUE;
        }
        else if (speciesId != 0) {
            portraitPtr->unk0 = local_28;
            portraitPtr->speciesID = speciesId;
            strcpy(gFormatBuffer_Monsters[portraitId], sUndefineText);
            strcpy(gFormatBuffer_Names[portraitId], sUndefineText);
            portraitPtr->showPortrait = showPortrait;
            portraitPtr->unk5 = byte1;
            portraitPtr->spriteId = -1;
            portraitPtr->placementId = 0;
            portraitPtr->posDelta.x = 0;
            portraitPtr->posDelta.y = 0;
            portraitPtr->monPortrait.faceFile = NULL;
            portraitPtr->monPortrait.faceData = NULL;
            portraitPtr->monPortrait.spriteId = 0;
            ret = TRUE;
        }
        else {
            ResetTextboxPortrait(portraitId);
            ret = FALSE;
        }
    }
    else {
        ResetTextboxPortrait(portraitId);
        ret = FALSE;
    }

    return ret;
}

bool8 sub_809AB4C(s32 a0_, s32 a1_)
{
    s32 a0 = (s16) a0_;
    s32 a1 = (s16) a1_;
    TextboxPortrait *portrait = &sTextbox->portraits[a0];

    if (sub_809A8B8(a0, a1)) {
        CopyCyanMonsterNametoBuffer(gFormatBuffer_Monsters[a0], portrait->speciesID);
        strcpy(gFormatBuffer_Names[a0], sSpeechBubbleText);
        return TRUE;
    }
    else {
        return FALSE;
    }
}

bool8 sub_809ABB4(s32 id_, s32 a1_)
{
    s32 id = (s16) id_;
    s32 a1 = (s16) a1_;
    TextboxPortrait *portrait = &sTextbox->portraits[id];

    if (sub_809A8B8(id, a1)) {
        CopyCyanMonsterNametoBuffer(gFormatBuffer_Monsters[id], portrait->speciesID);
        strcpy(gFormatBuffer_Names[id], gFormatBuffer_Monsters[id]);
        return TRUE;
    }
    else {
        return FALSE;
    }
}

bool8 sub_809AC18(s32 a0_, s32 a1_)
{
    s32 a0 = (s16) a0_;
    s32 a1 = (s16) a1_;
    TextboxPortrait *portrait = &sTextbox->portraits[a0];

    if (sub_809A8B8(a0, a1)) {
        CopyCyanMonsterNametoBuffer(gFormatBuffer_Monsters[a0], portrait->speciesID);
        sub_80A8EC0(gFormatBuffer_Names[a0], portrait->unk0);
        return TRUE;
    }
    else {
        return FALSE;
    }
}

/*
 * A few NPCs use extra kao slots: the purple Kecleon (lives 0x47) takes slots
 * 6+, and Lombre / Absol / Spinda have pre-drawn mirrored faces (+4 / +1 / +2)
 * for flipped placements. Returns the slot to show and sets *preMirrored
 * when that face replaces the hardware flip.
 * The slot is picked before the file is opened, so a custom portrait without
 * it falls back to the vanilla kao, and a custom face whose mirror slot is
 * missing keeps the custom face and is flipped in hardware instead.
 */
static s32 GetSpecialPortraitFaceId(TextboxPortrait *portraitPtr, s32 spriteId, bool8 *preMirrored)
{
    s32 emotion = PORTRAIT_EMOTION(spriteId);
    s32 offset;

    *preMirrored = FALSE;

    // first 4 bits are actually spriteId, there's also some 0x40 flag which isn't really used. I assume it marks that the spriteId was changed?
    switch (portraitPtr->unk0) {
        case 0x47:
            if (emotion < 6)
                return (s8) ((spriteId + 6) | 0x40);
            return spriteId;
#ifdef SKY_STORY
        case SKY_LIVES_KECLEON_PURPLE:
            // EoS's purple brother (NPC_KAKUREON2) has one face, Normal, kept in
            // the sky Kecleon pack's slot 6 (tools/make_sky_gen4_portraits.py,
            // SKY_RED_EXTRA_FACES): every emotion shows it. Without it, the
            // green brother's face.
            if (CustomPortraitHasEmotion(portraitPtr->speciesID, EMOTION_CRYING))
                return (s8) (EMOTION_CRYING | 0x40);
            return spriteId;
#endif
        case 0x4D:
            offset = 4;
            break;
        case 0x53:
            offset = 1;
            break;
        case 0x73:
            offset = 2;
            break;
        default:
            return spriteId;
    }

    if (!portraitPtr->monPortrait.flip || emotion >= offset)
        return spriteId;
    if (CustomPortraitHasEmotion(portraitPtr->speciesID, emotion)
        && !CustomPortraitHasEmotion(portraitPtr->speciesID, emotion + offset))
        return spriteId;
    *preMirrored = TRUE;
    return (s8) ((spriteId + offset) | 0x40);
}

bool8 ScriptSetPortraitInfo(s32 portraitId_, s32 spriteId_, s32 placementId_)
{
    s32 portraitId = (s16) portraitId_;
    s32 spriteId = (s8) spriteId_;
    u8 placementId = (u8) placementId_;
    TextboxPortrait *portraitPtr = &sTextbox->portraits[portraitId];

    TRY_CLOSE_FILE_AND_SET_NULL(portraitPtr->faceFile);

    if (portraitPtr->speciesID >= 0 && spriteId != -1 && portraitPtr->speciesID != 0) {
        // Keep previous placementId if PLACEMENT_KEEP (aka PLACEMENT_COUNT) is passed.
        if (placementId != PLACEMENT_KEEP) {
            portraitPtr->placementId = placementId;
            portraitPtr->posDelta.x = 0;
            portraitPtr->posDelta.y = 0;
        }
        portraitPtr->monPortrait.pos.x = sPortraitPlacements[portraitPtr->placementId].pos.x + portraitPtr->posDelta.x;
        portraitPtr->monPortrait.pos.y = sPortraitPlacements[portraitPtr->placementId].pos.y + portraitPtr->posDelta.y;
        portraitPtr->monPortrait.flip = sPortraitPlacements[portraitPtr->placementId].flip;
        portraitPtr->monPortrait.unkE = 0;
        if (spriteId == -2) {
            portraitPtr->spriteId = -2;
            portraitPtr->monPortrait.faceFile = NULL;
            portraitPtr->monPortrait.faceData = NULL;
            portraitPtr->monPortrait.spriteId = 0;
            return FALSE;
        }

        if (portraitPtr->showPortrait) {
            bool8 preMirrored;
            s32 faceId;

#ifdef SKY_STORY
            // EoS's emotions past Red's 13 exist only as custom faces; a species
            // without one shows Normal (Red's kao files stop at 13).
            if (PORTRAIT_EMOTION(spriteId) >= NUM_RED_PORTRAIT_EMOTIONS
                && !CustomPortraitHasEmotion(portraitPtr->speciesID, spriteId))
                spriteId = EMOTION_NORMAL;
#endif
            faceId = GetSpecialPortraitFaceId(portraitPtr, spriteId, &preMirrored);

            portraitPtr->faceFile = OpenPokemonDialogueSpriteFile(portraitPtr->speciesID, faceId);
            if (portraitPtr->faceFile != NULL) {
                portraitPtr->spriteId = spriteId;
                portraitPtr->monPortrait.faceFile = portraitPtr->faceFile;
                GetFileDataPtr(portraitPtr->faceFile, 0);
                if (preMirrored)
                    portraitPtr->monPortrait.flip = FALSE;
                spriteId = faceId;

                portraitPtr->monPortrait.faceData = (void *) portraitPtr->faceFile->data;
                portraitPtr->monPortrait.spriteId = PORTRAIT_EMOTION(spriteId);
            }
            else {
                portraitPtr->monPortrait.faceFile = NULL;
                portraitPtr->monPortrait.faceData = NULL;
                portraitPtr->monPortrait.spriteId = 0;
            }
            return TRUE;
        }
    }

    portraitPtr->spriteId = -1;
    portraitPtr->placementId = 0;
    portraitPtr->posDelta.x = 0;
    portraitPtr->posDelta.y = 0;
    portraitPtr->monPortrait.faceFile = NULL;
    portraitPtr->monPortrait.faceData = NULL;
    portraitPtr->monPortrait.spriteId = 0;
    return FALSE;
}

bool8 ScriptSetPortraitPosDelta(s32 portraitId_, PixelPos *newPosDelta)
{
    s32 portraitId = (s16) portraitId_;
    TextboxPortrait *portraitPtr = &sTextbox->portraits[portraitId];

    if (portraitPtr->speciesID < 0)
        return FALSE;
    if (portraitPtr->speciesID == MONSTER_NONE)
        return FALSE;

    portraitPtr->posDelta = *newPosDelta;
    portraitPtr->monPortrait.pos.x = sPortraitPlacements[portraitPtr->placementId].pos.x + portraitPtr->posDelta.x;
    portraitPtr->monPortrait.pos.y = sPortraitPlacements[portraitPtr->placementId].pos.y + portraitPtr->posDelta.y;
    return TRUE;
}

static MonPortraitMsg *GetSpeakerPortrait(s32 portraitId_)
{
    s32 portraitId = (s16) portraitId_;

    if (portraitId >= 0) {
        TextboxPortrait *portraitPtr = &sTextbox->portraits[portraitId];
        if (portraitPtr->speciesID != MONSTER_NONE && portraitPtr->spriteId == -1) {
            ScriptSetPortraitInfo(portraitId, 0, 0);
        }
        if (portraitPtr->monPortrait.faceFile != NULL) {
            return &portraitPtr->monPortrait;
        }
    }

    return NULL;
}

bool8 ScriptPrintText(s32 scriptMsgType, s32 speakerId_, const u8 *text)
{
    s32 speakerId = (s16) speakerId_;

    if (text == NULL) {
        return ScriptClearTextbox();
    }
    else if (text[0] == '\0') {
        return ScriptClearTextbox2();
    }
    else {
        SetTextboxType(sScriptTextboxTypes[scriptMsgType], FALSE);
        return ScriptPrintTextInternal(&sTextbox->text, sScriptFlagSets[scriptMsgType], speakerId, text);
    }
}

// These 2 functions are identical.
bool8 ScriptPrintTextOnBg(const u8 *text)
{
    if (text == NULL)
        return ScriptClearTextbox();

    if (text[0] == '\0')
        return ScriptClearTextbox();

    SetTextboxType(TEXTBOX_TYPE_ON_BG_PRESS, TRUE);
    return ScriptPrintTextInternal(&sTextbox->text, TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2 | TEXTBOX_FLAG_UNUSED_x2, -1, text);
}

bool8 ScriptPrintTextOnBg2(const u8 *text)
{
    if (text == NULL)
        return ScriptClearTextbox();

    if (text[0] == '\0')
        return ScriptClearTextbox();

    SetTextboxType(TEXTBOX_TYPE_ON_BG_PRESS, TRUE);
    return ScriptPrintTextInternal(&sTextbox->text, TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2 | TEXTBOX_FLAG_UNUSED_x2, -1, text);
}

bool8 ScriptPrintTextOnBgAuto(s32 unused, const u8 *text)
{
    if (text == NULL)
        return ScriptClearTextbox();

    if (text[0] == '\0')
        return ScriptClearTextbox();

    SetTextboxType(TEXTBOX_TYPE_ON_BG_AUTO, TRUE);
    return ScriptPrintTextInternal(&sTextbox->text, TEXTBOX_FLAG_x1 | TEXTBOX_FLAG_x4 | TEXTBOX_FLAG_INSTANT_TEXT | TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2, -1, text);
}

bool8 sub_809AFAC(void)
{
    return (sTextbox->type == 4);
}

void sub_809AFC8(s32 a0_, s32 a1, s32 a2_, const u8 *text)
{
    s32 a0 = (u8) a0_;
    s32 a2 = (s16) a2_;

    sub_809B028(gUnknown_81160E8, 0, (a0 != 0), a1, a2, text);
}

bool8 sub_809AFFC(u8 *a0)
{
    s32 sp;
    bool8 ret = sub_809B18C(&sp);

    if (a0 != NULL) {
        *a0 = (sp == 1);
    }
    return ret;
}

void sub_809B028(const MenuItem * menuItems, s32 a1_, s32 a2, s32 a3, s32 a4_, const u8 *text)
{
    s32 a1 = (u8) a1_;
    s32 a4 = (s16) a4_;

    SetTextboxType(sScriptTextboxTypes[a3], FALSE);
    sTextbox->specialTextKind = SPECIAL_TEXT_UNK_1;
    sTextbox->unk418 = NULL;
    sTextbox->unk41C = menuItems;
    sTextbox->unk420 = 2;
    sTextbox->unk424 = (a1 != 0) ? 2 : 0;
    sTextbox->unk428 = 0;
    sTextbox->unk430 = a2;
    if (sScriptFlagSets[a3] & TEXTBOX_FLAG_SPEAKER) {
        if (a4 < 0) {
            strcpy(gSpeakerNameBuffer, sYellowSpeechBubbleText);
        }
        else {
            sprintfStatic(gSpeakerNameBuffer, SPEAKER_NAME_FORMAT(a4), gFormatBuffer_Names[a4]);
        }
    }

    CreateMenuDialogueBoxAndPortrait(text, sub_809B428, a2, menuItems, 0, 4, 0, GetSpeakerPortrait(a4),
         ((sScriptFlagSets[a3] & TEXTBOX_FLAG_SPEAKER) ? STR_FORMAT_FLAG_SPEAKER_NAME | STR_FORMAT_FLAG_DIALOGUE_SOUND : 0)
        | ((sScriptFlagSets[a3] & TEXTBOX_FLAG_DIALOGUE_SOUND) ? STR_FORMAT_FLAG_DIALOGUE_SOUND : 0)
        | ((sScriptFlagSets[a3] & TEXTBOX_FLAG_INSTANT_TEXT) ? STR_FORMAT_FLAG_INSTANT_TEXT | STR_FORMAT_FLAG_WAIT_FOR_BUTTON_PRESS_2 : STR_FORMAT_FLAG_WAIT_FOR_BUTTON_PRESS_2));

    if (sTextbox->unk424 & 2) {
        sub_809A6E4(1);
    }
}

bool8 sub_809B18C(s32 *sp)
{
    if (sp != NULL) {
        *sp = sTextbox->unk430;
    }

    return (sTextbox->unk420 == 3);
}

bool8 ScriptSpecialTextHandler2(s32 kind, u32 a1, MonOrStrPtr_Arg monOrStr)
{
    return ScriptSpecialTextHandler(kind, a1, 0, monOrStr);
}

bool8 ScriptSpecialTextHandler(s32 kind, u32 a1, s32 a2, MonOrStrPtr_Arg monOrStr)
{
    switch (kind) {
#ifndef SKY_STORY
        case SPECIAL_TEXT_BUY_FRIEND_AREAS:
            if (sub_8021700(a1)) {
                return FALSE;
            }
            break;
#endif
        case SPECIAL_TEXT_DUNGEON_LIST:
            sub_8001D88();
            if (HasZeroAvailableDungeons()) {
                return FALSE;
            }
            break;
    }

    SetTextboxType(TEXTBOX_TYPE_4, FALSE);
    sTextbox->specialTextKind = kind;
    sTextbox->unk418 = NULL;
    sTextbox->unk41C = NULL;
    sTextbox->unk420 = 1;
    sTextbox->unk424 = a1;
    sTextbox->unk428 = a2;
    SET_MONORSTRPTR(sTextbox->unk42C, monOrStr);
    sTextbox->unk430 = -1;
    return TRUE;
}

// The same as sub_809B18C
bool8 sub_809B260(s32 *a0)
{
    if (a0 != NULL) {
        *a0 = sTextbox->unk430;
    }

    return (sTextbox->unk420 == 3);
}

static void ResetTextbox(void)
{
    SetCharacterMask(3);
    ScriptPrintTextInternal(&sTextbox->text, TEXTBOX_FLAG_NONE, -1, NULL);
}

static bool8 ScriptPrintTextInternal(TextboxText *textboxText, u32 flags_, s32 speakerId_, const char *text)
{
    u16 flags = (u16) flags_;
    s32 speakerId = (s16) speakerId_;
#ifdef SKY_STORY
    /* EoS message_SetFaceOnly: the speaker's face, the speech bubble for a name
     * (a speaker not met yet) */
    s32 portraitId = speakerId;

    if (speakerId >= SKY_SPEAKER_NO_NAME) {
        portraitId = speakerId - SKY_SPEAKER_NO_NAME;
        speakerId = -1;
        if (flags & TEXTBOX_FLAG_SPEAKER)
            flags = (flags & ~TEXTBOX_FLAG_SPEAKER) | TEXTBOX_FLAG_DIALOGUE_SOUND;
    }
    else if (speakerId >= SKY_SPEAKER_FACE_ONLY) {
        portraitId = speakerId - SKY_SPEAKER_FACE_ONLY;
        speakerId = -1;
    }
    else if (speakerId < 0 && (flags & TEXTBOX_FLAG_SPEAKER) && text != NULL
             && strncmp(text, sEveryonePrefix, sizeof(sEveryonePrefix) - 1) != 0) {
        /* no speaker: EoS shows the line alone (message_EmptyActor), without
         * Red's speech bubble for a name */
        flags = (flags & ~TEXTBOX_FLAG_SPEAKER) | TEXTBOX_FLAG_DIALOGUE_SOUND;
    }
#define SKY_PORTRAIT_ID portraitId
#else
#define SKY_PORTRAIT_ID speakerId
#endif

    textboxText->flags = flags;
    if (text == NULL) {
        if (flags == TEXTBOX_FLAG_NONE) {
            textboxText->unk4 = 0;
            return FALSE;
        }

        if (flags & TEXTBOX_FLAG_x4) {
            sub_8014490();
            SetTextboxType(TEXTBOX_TYPE_0, TRUE);
        }
        return TRUE;
    }

    textboxText->unk4 = 1;
    if (flags & TEXTBOX_FLAG_SPEAKER) {
#ifdef SKY_STORY
        if (speakerId < 0 && strncmp(text, sEveryonePrefix, sizeof(sEveryonePrefix) - 1) == 0) {
            strcpy(gSpeakerNameBuffer, sEveryoneName);
            text += sizeof(sEveryonePrefix) - 1;
        }
        else
#endif
        if (speakerId < 0) {
            strcpy(gSpeakerNameBuffer, sYellowSpeechBubbleText);
        }
        else {
            sprintfStatic(gSpeakerNameBuffer, SPEAKER_NAME_FORMAT(speakerId), gFormatBuffer_Names[speakerId]);
        }
    }

    if (sTextbox->type == TEXTBOX_TYPE_ON_BG_AUTO) {
        sprintfStatic(textboxText->buffer, _("%s#[I]{WAIT_FRAMES 0x20}{0x81}{0x40}{WAIT_PRESS}\n#[O]{WAIT_FRAMES 0x20}{0x81}{0x40}"), text); // #[I] and #[O] are text macros to be documented
        text = textboxText->buffer;
    }

    CreateMenuDialogueBoxAndPortrait(text, sub_809B428, -1, NULL, 0, 3, 0, GetSpeakerPortrait(SKY_PORTRAIT_ID),
         ((flags & TEXTBOX_FLAG_SPEAKER) ? STR_FORMAT_FLAG_SPEAKER_NAME | STR_FORMAT_FLAG_DIALOGUE_SOUND : 0)
         | ((flags & TEXTBOX_FLAG_DIALOGUE_SOUND) ? STR_FORMAT_FLAG_DIALOGUE_SOUND : 0)
         | ((sTextbox->type == TEXTBOX_TYPE_ON_BG_AUTO) ? STR_FORMAT_FLAG_ONLY_TEXT : 0)
         | ((sTextbox->type == TEXTBOX_TYPE_ON_BG_PRESS) ? STR_FORMAT_FLAG_ONLY_TEXT : 0)
         | ((flags & TEXTBOX_FLAG_INSTANT_TEXT) ? STR_FORMAT_FLAG_INSTANT_TEXT : 0)
         | ((flags & TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS_2) ? STR_FORMAT_FLAG_WAIT_FOR_BUTTON_PRESS_2 : 0)
         | ((flags & TEXTBOX_FLAG_WAIT_FOR_BUTTON_PRESS) ? STR_FORMAT_FLAG_WAIT_FOR_BUTTON_PRESS : 0)
         | ((flags & TEXTBOX_FLAG_x4) ? STR_FORMAT_FLAG_x200 : 0)
         | ((sTextbox->endMsgFrames != -1) ? STR_FORMAT_FLAG_TIMED_AUTO_MSG_CLOSE : 0)
                                     );

    return TRUE;
}
#undef SKY_PORTRAIT_ID

static bool8 IsTextboxOpen_809B40C(TextboxText *a0)
{
    switch (a0->unk4) {
        case 0:
        case 2:
        case 3:
            return FALSE;
    }
    return TRUE;
}

// It seems this function is effectively unused. It could be different in Blue however. The u8 * arguments most likely are pointers to some text drawing structures.
static u8 *sub_809B428(u8 *a0, s32 a1, u8 *a2)
{
    switch (a0[2]) {
        case 0x49:
            sub_8099A34(0x1E);
            a2[0x21] = 1;
            return NULL;
        case 0x4F:
            sub_8099A48(0x1E);
            a2[0x21] = 1;
            return NULL;
        case 0x57:
            if (sub_8099B94()) {
                return a0;
            }
            a2[0x21] = 1;
            return NULL;
        default:
            return NULL;
    }
}

void sub_809B474_Async(void)
{
    const unkStruct_3001B64_unk418 *unkStructPtr;

    switch (sTextbox->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        default:
            break;
        case 4:
            switch (sTextbox->unk420) {
                case 1:
                    if (!sub_809B648()) {
                        sTextbox->unk420 = 3;
                        SetTextboxType(TEXTBOX_TYPE_0, TRUE);
                        break;
                    }

                    unkStructPtr = sTextbox->unk418;
                    if (unkStructPtr != NULL) {
                        if (unkStructPtr->unk4 != NULL) {
                            ResetTextbox();
                            if (!unkStructPtr->unk4()) {
                                sTextbox->unk430 = -1;
                                sTextbox->unk420 = 3;
                                SetTextboxType(TEXTBOX_TYPE_0, TRUE);
                                break;
                            }
                        }
                        sub_809A6E4(unkStructPtr->unk0);
                    }
                    sTextbox->unk420 = 2;
                    // Fallthrough
                case 2:
                    unkStructPtr = sTextbox->unk418;
                    if (unkStructPtr != NULL) {
                        s32 retVal = unkStructPtr->unkC();
                        if (retVal == 0 || retVal == 1)
                            break;
                        sTextbox->unk430 = (retVal == 2) ? -1 : 0;
                        if (unkStructPtr->unk8 != NULL) {
                            unkStructPtr->unk8();
                        }
                        sub_809A6F8(unkStructPtr->unk0);
                    }
                    else if (sub_809B648()) {
                        break;
                    }
                    sTextbox->unk420 = 3;
                    SetTextboxType(TEXTBOX_TYPE_0, TRUE);
                    break;
            }
            break;
    }
    sub_809B57C_Async();
}

void sub_809B57C_Async(void)
{
    DrawDialogueBoxString_Async();

    switch (sTextbox->type) {
        case 1:
        case 2:
        case 3:
            switch (sTextbox->unk420) {
                default: {
                    s32 sp;
                    if (sub_80144A4(&sp) == 0) {
                        GroundScriptLock(1, sp);
                        sTextbox->unk420 = 3;
                        sTextbox->unk430 = sp;
                    }
                    break;
                }
                case 0:
                case 3: {
                    s32 sp;
                    if (sub_80144A4(&sp) == 0) {
                        GroundScriptLockJumpZero(0);
                        sTextbox->type = 0;
                    }
                    break;
                }
            }
            break;
    }

    if (sTextbox->unk434 < 0) {
        CopyWindowBgBuffer(0, COPY_WINDOW_BG_BUFFER_WIN0);
    }
    else {
        CopyWindowBgBuffer(0, COPY_WINDOW_BG_BUFFER_UNK5);
    }
}

void sub_809B614(void)
{
    ToggleWindowBgBuffer();
    gUnknown_20399DE = gUnknown_20399DC;
    gUnknown_20399DC &= ~2;
}

void sub_809B638(void)
{
    xxx_call_update_bg_vram();
}

UNUSED static void nullsub_210(void)
{

}

static const unkStruct_3001B64_unk418 gUnknown_81161A8 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = sub_809C39C,
    .unkC = sub_801D0DC,
};

static const unkStruct_3001B64_unk418 gUnknown_81161B8 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = sub_809C3D8,
    .unkC = sub_801D0DC,
};

static const unkStruct_3001B64_unk418 gUnknown_81161C8 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DeleteKangaskhanStorage,
    .unkC = KangaskhanStorageCallback,
};

static const unkStruct_3001B64_unk418 gUnknown_81161D8 =
{
    .unk0 = 1,
    .unk4 = sub_8017E1C,
    .unk8 = sub_8017EF4,
    .unkC = sub_8017E54,
};

static const unkStruct_3001B64_unk418 gUnknown_81161E8 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DestroyFelicityBank,
    .unkC = FelicityBankCallback,
};

static const unkStruct_3001B64_unk418 gUnknown_81161F8 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DeleteKecleonBros,
    .unkC = KecleonBrosCallback,
};

static const unkStruct_3001B64_unk418 gUnknown_8116208 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = sub_801FD7C,
    .unkC = sub_801FC40,
};

#ifndef SKY_STORY /* Wigglytuff's Friend Area shop: no Friend Areas in the sky build */
static const unkStruct_3001B64_unk418 gUnknown_8116218 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = CleanWigglytuffShop,
    .unkC = sub_8021C5C,
};
#endif

/* Wonder Mail, friend rescue and the Pelipper Post Office: not in the sky build. */
#ifndef SKY_STORY
static const unkStruct_3001B64_unk418 gUnknown_8116228 =
{
    .unk0 = 1,
    .unk4 = sub_8027F88,
    .unk8 = sub_809C504,
    .unkC = sub_8028078,
};

static const unkStruct_3001B64_unk418 gUnknown_8116238 =
{
    .unk0 = 1,
    .unk4 = WM2_Create,
    .unk8 = WM2_Destroy,
    .unkC = WM2_Update,
};

static const unkStruct_3001B64_unk418 gUnknown_8116248 =
{
    .unk0 = 1,
    .unk4 = CreateThankYouMailPelipper,
    .unk8 = CleanThankYouMailPelipper,
    .unkC = ThankYouMailPelipperCallback,
};

static const unkStruct_3001B64_unk418 gUnknown_8116258 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = CleanHelperPelipper,
    .unkC = HelperPelipperCallback,
};

#endif
/* the job board (EoS's guild boards in the sky build) */
static const unkStruct_3001B64_unk418 gUnknown_8116268 =
{
    .unk0 = 1,
    .unk4 = sub_802E864,
    .unk8 = sub_809C550,
    .unkC = sub_802E890,
};

static const unkStruct_3001B64_unk418 gUnknown_8116278 =
{
    .unk0 = 1,
    .unk4 = sub_802DFB0,
    .unk8 = sub_802E06C,
    .unkC = sub_802DFD8,
};

static const unkStruct_3001B64_unk418 gUnknown_8116288 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = TYM_Destroy,
    .unkC = TYM_Update,
};

// These 3 are identical
static const unkStruct_3001B64_unk418 gUnknown_8116298 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = MakuhitaDojo_Delete,
    .unkC = HandleMakuhitaDojoState,
};

static const unkStruct_3001B64_unk418 gUnknown_81162A8 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = MakuhitaDojo_Delete,
    .unkC = HandleMakuhitaDojoState,
};

static const unkStruct_3001B64_unk418 gUnknown_81162B8 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = MakuhitaDojo_Delete,
    .unkC = HandleMakuhitaDojoState,
};

static const unkStruct_3001B64_unk418 gUnknown_81162C8 =
{
    .unk0 = 0,
    .unk4 = CreateTestTracker,
    .unk8 = sub_809C464,
    .unkC = HandleTestTrackerState,
};

static const unkStruct_3001B64_unk418 gUnknown_81162D8 =
{
    .unk0 = 0,
    .unk4 = sub_8035678,
    .unk8 = sub_809C478,
    .unkC = sub_80356A0,
};

static const unkStruct_3001B64_unk418 gUnknown_81162E8 =
{
    .unk0 = 0,
    .unk4 = NULL,
    .unk8 = sub_809C4B0,
    .unkC = sub_803B120,
};

#ifndef SKY_STORY
static const unkStruct_3001B64_unk418 gUnknown_81162F8 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = sub_809C414,
    .unkC = sub_8025354,
};
#endif

static const unkStruct_3001B64_unk418 gUnknown_8116308 =
{
    .unk0 = 0,
    .unk4 = NULL,
    .unk8 = NULL,
    .unkC = ScriptItemTextboxFunc,
};

static const unkStruct_3001B64_unk418 gUnknown_8116318 =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = sub_801B72C,
    .unkC = sub_801B6AC,
};

static const unkStruct_3001B64_unk418 gSpindaJuiceBarHandlers =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DestroySpindaJuiceBar,
    .unkC = SpindaJuiceBarCallback,
};

static const unkStruct_3001B64_unk418 gRecycleShopHandlers =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DestroyRecycleShop,
    .unkC = RecycleShopCallback,
};

#ifdef SKY_STORY
static const unkStruct_3001B64_unk418 gSkyAssemblyHandlers =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DestroySkyAssembly,
    .unkC = SkyAssemblyCallback,
};

static const unkStruct_3001B64_unk418 gSkyAppraisalHandlers =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DestroySkyAppraisal,
    .unkC = SkyAppraisalCallback,
};

static const unkStruct_3001B64_unk418 gSkyDayCareHandlers =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DestroySkyDayCare,
    .unkC = SkyDayCareCallback,
};

static const unkStruct_3001B64_unk418 gSkySwapHandlers =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DestroySkySwap,
    .unkC = SkySwapCallback,
};
#endif

static const unkStruct_3001B64_unk418 gCustomDebugMenuHandlers =
{
    .unk0 = 1,
    .unk4 = NULL,
    .unk8 = DeleteCustomDebugMenu,
    .unkC = UpdateCustomDebugMenu,
};

static bool8 sub_809B648(void)
{
    switch (sTextbox->specialTextKind) {
        case SPECIAL_TEXT_WAITING:
            if (sTextbox->unk420 != 1) {
                u32 pressed = gRealInputs.pressed;
                if ((pressed & AB_BUTTONS) != 0) {
                    sTextbox->unk430 = 1;
                    return 0;
                }

                if (sub_8094D14()) {
                    sTextbox->unk430 = 2;
                    return 0;
                }
                else {
                    return 1;
                }
            }
            ResetTextbox();
            return 1;
        case SPECIAL_TEXT_UNK_3:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                return 1;
            }
            else {
                u32 held = gRealInputs.held;
                u32 pressed = gRealInputs.pressed;
                if ((!(pressed & B_BUTTON)) && ((held & B_BUTTON))) {
                    return 1;
                }
                return 0;
             }
            break;
        case SPECIAL_TEXT_PLAYER_NAME_INPUT:
             if (sTextbox->unk420 == 1) {
                ResetTextbox();
                if (sTextbox->unk424 == 0) {
                    CreateConfirmNameMenu(0, sTextbox->unk42C.str);
                }
                else {
                    CreateConfirmNameMenu(2, sTextbox->unk42C.str);
                }
                return 1;
             }
             else {
                s32 var = sub_8016080();
                if (var == 3) {
                    CleanConfirmNameMenu();
                    sTextbox->unk430 = 1;
                }
                else if (var == 2)  {
                    if (sTextbox->unk424 == 0) {
                        return 1;
                    }
                    CleanConfirmNameMenu();
                    sTextbox->unk430 = 0;
                    return 0;
                }
                else {
                    return 1;
                }
             }
             break;
          case SPECIAL_TEXT_TEAM_NAME_INPUT:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                CreateConfirmNameMenu(1, sTextbox->unk42C.str);
            }
            else {
                s32 var = sub_8016080();
                if (var == 3) {
                    CleanConfirmNameMenu();
                    sTextbox->unk430 = 1;
                    return 0;
                }
                else if (var == 2) {
                    if (sTextbox->unk424 == 0) {
                        return 1;
                    }
                    CleanConfirmNameMenu();
                    sTextbox->unk430 = 0;
                    return 0;
                }
            }
            return 1;
        case SPECIAL_TEXT_PASSWORD_INPUT:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                NamingScreen_Init(4,sTextbox->unk42C.str);
            }
            else {
                s32 var = NamingScreen_HandleInput();
                if (var == 3)
                {
                    NamingScreen_Free();
                    sTextbox->unk430 = 1;
                    return 0;
                }
                else if (var == 2)
                {
                    if (sTextbox->unk424 == 0) {
                        return 1;
                    }
                    NamingScreen_Free();
                    sTextbox->unk430 = 0;
                    return 0;
                }
            }
            return 1;
          case SPECIAL_TEXT_FRIEND_MENU:
            sub_801D014(sTextbox->unk42C.mon);
            sTextbox->unk418 = &gUnknown_81161A8;
            PlayMenuSoundEffect(MENU_SFX_INFO);
            return 1;
          case SPECIAL_TEXT_MENU:
            sub_801D014(sTextbox->unk42C.mon);
            sTextbox->unk418 = &gUnknown_81161B8;
            PlayMenuSoundEffect(MENU_SFX_INFO);
            return 1;
          case SPECIAL_TEXT_YES_NO_WITH_LARGE_BOX:
            ResetTextbox();
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                if (!sub_8015080(sTextbox->unk42C.str, gUnknown_811610C)) {
                    sTextbox->unk430 = -1;
                    return 0;
                }
                PlayMenuSoundEffect(MENU_SFX_INFO);
            }
            else {
                switch( sub_801516C())
                {
                    case 3:
                        sTextbox->unk430 = sub_8015198();
                        sub_80151A4();
                        return 0;
                    case 2:
                        sTextbox->unk430 = -1;
                        sub_80151A4();
                        return 0;
                }
            }
            return 1;
          case SPECIAL_TEXT_LARGE_TEXT_BOX:
            ResetTextbox();
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                if (!sub_8015080(sTextbox->unk42C.str, sEmptyMenuItems)) {
                    sTextbox->unk430 = -1;
                    return 0;
                }
                PlayMenuSoundEffect(MENU_SFX_INFO);
            }
            else {
                switch( sub_801516C()) {
                    case 3:
                        sTextbox->unk430 = sub_8015198();
                        sub_80151A4();
                        return 0;
                    case 2:
                        sTextbox->unk430 = -1;
                        sub_80151A4();
                        return 0;
                }
            }
            return 1;
#ifndef SKY_STORY
          case SPECIAL_TEXT_BUY_FRIEND_AREAS:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                if (!sub_80211AC(sTextbox->unk424,3)) {
                    sTextbox->unk430 = -1;
                    return 0;
                }
                PlayMenuSoundEffect(MENU_SFX_INFO);
            }
            else {
                switch (sub_8021274(1)) {
                    case 3:
                        sTextbox->unk430 = sub_802132C();
                        sub_80213A0();
                        return 0;
                    case 2:
                        sTextbox->unk430 = -1;
                        sub_80213A0();
                        return 0;
                }
            }
            return 1;
#endif
        case SPECIAL_TEXT_DUNGEON_LIST:
            if (sTextbox->unk420 == 1) {
                s32 rescueDungeonID = ScriptDungeonIDToRescueDungeonID(GetScriptVarValue(NULL, DUNGEON_SELECT));
                ResetTextbox();
                if (!DungeonListMenu_Init(3,0,10,TRUE)) {
                    sTextbox->unk430 = -1;
                    return 0;
                }
                if (rescueDungeonID != -1 && !DungeonListMenu_MoveMenuTo(rescueDungeonID)) {
                    SetScriptVarValue(NULL, DUNGEON_SELECT, -1);
                }
                PlayMenuSoundEffect(MENU_SFX_INFO);
            }
            else {
                switch (DungeonListMenu_GetInput(1)) {
                    case 3: {
                        s32 rescueDungeonId = DungeonListMenu_GetCurrentRescueDungeonId();
                        SetScriptVarValue(NULL, 0x12, RescueDungeonToScriptDungeonId(rescueDungeonId));
                        sTextbox->unk430 = rescueDungeonId;
                        DungeonListMenu_Free();
                        return 0;
                    }
                    case 2:
                        sTextbox->unk430 = -1;
                        DungeonListMenu_Free();
                        return 0;
                }
            }
            return 1;
          case SPECIAL_TEXT_DOJO_LIST:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                if (!sub_80302E8(3,0,10)) {
                    sTextbox->unk430 = -1;
                    return 0;
                }
                PlayMenuSoundEffect(MENU_SFX_INFO);
            }
            else {
                switch(sub_80303AC(1)) {
                    case 3:
                        sTextbox->unk430 = sub_8030418();
#ifdef SKY_STORY
                        /* Marowak Dojo (EoS main_EnterTraining): the maze picked; the
                         * script's DUNGEON_ENTER_VAR enters it after EoS's caution. */
                        SetScriptVarValue(NULL, DUNGEON_ENTER, sTextbox->unk430);
#endif
                        sub_8030480();
                        return 0;
                    case 2:
                        sTextbox->unk430 = -1;
                        sub_8030480();
                        return 0;
                }
            }
            return 1;
          case SPECIAL_TEXT_SAVE_1:
          case SPECIAL_TEXT_SAVE_2:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                if (sTextbox->specialTextKind == SPECIAL_TEXT_SAVE_1) {
                    SetScriptVarValue(NULL,0x18,1);
                }
                sub_8011C28(1);
                PrepareSavePakWrite(0);

                return 1;
            }
            if (WriteSavePak()) {
                return 1;
            }
            FinishWriteSavePak();
            return 0;
          case SPECIAL_TEXT_STORAGE_WITH_DIALOG: {
            u32 mode = CheckQuest(QUEST_SQUARE_ASLEEP) ? 1 : 0;
            ResetTextbox();
            if (CreateKangaskhanStorage(mode)) {
                sTextbox->unk418 = &gUnknown_81161C8;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
          }
          case SPECIAL_TEXT_STORAGE:
            sTextbox->unk418 = &gUnknown_81161D8;
            return 1;
          case SPECIAL_TEXT_BANK: {
            u32 mode = CheckQuest(QUEST_SQUARE_ASLEEP) ? 1 : 0;
            ResetTextbox();
            if (CreateFelicityBank(mode)) {
                sTextbox->unk418 = &gUnknown_81161E8;
                return 1;
            }
            else {
                sTextbox->unk430 = -1;
                return 0;
            }
          }
          case SPECIAL_TEXT_GREEN_KECLEON_SHOP:
          case SPECIAL_TEXT_PURPLE_KECLEON_SHOP: {
            u8 var;
            bool8 unkBool = CheckQuest(QUEST_SQUARE_ASLEEP);
            ResetTextbox();
            if (sTextbox->specialTextKind == SPECIAL_TEXT_GREEN_KECLEON_SHOP) {
                var = (unkBool == 0) ? 0 : 1;
            }
            else {
                var = 2;
                if (unkBool) {
                    var = 3;
                }
            }

            if (CreateKecleonBros(var)) {
                sTextbox->unk418 = &gUnknown_81161F8;
                return 1;
            }
            else {
               sTextbox->unk430 = -1;
                return 0;
            }
          }
          case SPECIAL_TEXT_LINK_SHOP: {
#ifdef SKY_STORY
            u32 mode = 0; /* Electivire's shop: Red's asleep-square mode is Gulpin's */
#else
            u32 mode = CheckQuest(QUEST_SQUARE_ASLEEP) ? 1 : 0;
#endif
            ResetTextbox();
            if (sub_801FB50(mode)) {
                sTextbox->unk418 = &gUnknown_8116208;
                return 1;
            }
            else {
                sTextbox->unk430 = -1;
                return 0;
            }
          }
        case SPECIAL_TEXT_LUMINOUS_CAVE:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                ClearScriptVarArray(0,0x39);
                sub_802465C();
                return 1;
            }
            else {
                s32 iVar10 = sub_80246F0();
                if (GetScriptVarValue(NULL, EVENT_LOCAL) == 0 && HasEvolutionCompleted()) {
                    SetScriptVarValue(NULL, EVENT_LOCAL, 1);
                    GroundMap_ExecuteEvent(EVOLUTION_HERO, FALSE);
                }

                if (iVar10 == 3) {
                    CleanLuminousCave();
                    sTextbox->unk430 = 1;
                    return 0;
                }
                else if (iVar10 == 2) {
                    CleanLuminousCave();
                    sTextbox->unk430 = 0;
                    return 0;
                }
                else {
                    return 1;
                }
            }
           return 0;
#ifndef SKY_STORY
        case SPECIAL_TEXT_FRIEND_SHOP: {
            u32 mode = CheckQuest(QUEST_SQUARE_ASLEEP) ? 1 : 0;
            ResetTextbox();
            if (CreateWigglytuffShop(mode)) {
                sTextbox->unk418 = &gUnknown_8116218;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        }
#endif
#ifndef SKY_STORY
          case SPECIAL_TEXT_FRIEND_RESCUE:
            sTextbox->unk418 = &gUnknown_8116228;
            return 1;
          case SPECIAL_TEXT_UNK_1D:
            sTextbox->unk418 = &gUnknown_8116238;
            return 1;
          case SPECIAL_TEXT_THANK_YOU_MAIL:
            sTextbox->unk418 = &gUnknown_8116248;
            return 1;
          case SPECIAL_TEXT_PPO_HELP_COUNTER:
            ResetTextbox();
            if (!CreateHelperPelipperMenu(MONSTER_PELIPPER)) {
                sTextbox->unk430 = -1;
                return 0;
            }
            sTextbox->unk418 = &gUnknown_8116258;
            return 1;
#endif /* the job boards: EoS's guild boards use them in the sky build */
          case SPECIAL_TEXT_BULLETIN_BOARD_JOBS:
            PlayMenuSoundEffect(MENU_SFX_INFO);
            SetPelipperBoardMode(PELIPPER_BOARD_MODE_ALL);
            SetPelipperBoardDirectToJobs(FALSE);
            sTextbox->unk418 = &gUnknown_8116268;
            return 1;
          case SPECIAL_TEXT_OUTLAW_BOARD:
            /* Wanted-only: EoS's Outlaw Notice Board (guild B1F) */
            PlayMenuSoundEffect(MENU_SFX_INFO);
            SetPelipperBoardMode(PELIPPER_BOARD_MODE_OUTLAW);
            SetPelipperBoardDirectToJobs(TRUE);
            sTextbox->unk418 = &gUnknown_8116268;
            return 1;
#ifdef SKY_STORY
          case SPECIAL_TEXT_JOB_BOARD:
            /* EoS's Job Bulletin Board (guild B1F): the usual jobs only; the
             * Outlaw Notice Board next to it is SPECIAL_TEXT_OUTLAW_BOARD */
            PlayMenuSoundEffect(MENU_SFX_INFO);
            SetPelipperBoardMode(PELIPPER_BOARD_MODE_USUAL);
            SetPelipperBoardDirectToJobs(TRUE);
            sTextbox->unk418 = &gUnknown_8116268;
            return 1;
#endif
          case SPECIAL_TEXT_BULLETIN_BOARD:
            PlayMenuSoundEffect(MENU_SFX_INFO);
            sTextbox->unk418 = &gUnknown_8116278;
            return 1;
#ifndef SKY_STORY
          case SPECIAL_TEXT_UNK_22: {
            u8 local_34;
            u32 local_30;
            s32 local_2c;
            struct unkStruct_8096AF8 local_28;

            if (sub_8099328(&local_34)) {
                GetScriptVarScenario(2,&local_30,&local_2c);
                while (local_2c < 8) {
                    sub_8096AF8(&local_28,local_2c,local_34);
                    if (local_28.unk0) {
                        ScenarioCalc(2,local_30,local_2c);
                        sTextbox->unk430 = (local_28.clientSpecies == 0 ? 0 : 1) + ((local_28.targetSpecies != 0) ? 2 : 0);
                        if (sTextbox->unk430 != 0) {
                            return 0;
                        }
                        else {
                            sTextbox->unk430 = 3;
                            return 0;
                        }
                    }
                    local_2c++;
                }
            }
            sTextbox->unk430 = 0;
            sub_8096BD0();
            ScenarioCalc(2,0,0);
            return 0;
          }
          case SPECIAL_TEXT_UNK_23: {
            u32 local_20;
            u32 local_1c;
            struct unkStruct_8096AF8 local_18;
            u8 local_33;

            if (!sub_8099328(&local_33)) {
                return 0;
            }
            GetScriptVarScenario(2,&local_20,&local_1c);
            sub_8096AF8(&local_18,local_1c,local_33);
            if (!local_18.unk0) {
                return 0;
            }
            else if (!TYM_Create(local_1c,local_33)) {
                return 0;
            }
            else {
                s32 iVar14 = GetScriptVarValue(NULL,0x19);
                if (iVar14 < 100) {
                    SetScriptVarValue(NULL,0x19,iVar14 + 1);
                }
                SetScriptVarValue(NULL,0x39,1);
                ScenarioCalc(2,local_20,local_1c + 1);
                sTextbox->unk418 = &gUnknown_8116288;
                return 1;
            }
          }
#else
          /* EoS's job rewards (SCRIPT/G01P03A/request.ssb, the guild's B1F):
           * SkyJobRewards in src/data/ground/sky/sky_ch4_events.h runs gs181's
           * group SKY_JOB_REWARD_GROUP once for each job done in the dungeon
           * just left while SCENARIO_SELECT is (56, slot). UNK_22 finds the next
           * one (from the slot on): 1 the client alone, 3 the client and the
           * target, 4 an outlaw (Officer Magnezone's arrest); 0 none left: the
           * done jobs leave the Job List and SCENARIO_SELECT goes back to (0, 0).
           * UNK_23 plays the thank-you and the reward (src/thank_you_messages.c,
           * src/mission_reward.c). The job was counted (CLEAR_COUNT) when it was
           * done in the dungeon (src/dungeon_jobs.c), so not here. */
          case SPECIAL_TEXT_UNK_22: {
            u8 dungeon;
            u32 main, slot;
            struct unkStruct_8096AF8 job;

            if (sub_8099328(&dungeon)) {
                GetScriptVarScenario(SCENARIO_SELECT, &main, &slot);
                for (; slot < MAX_ACCEPTED_JOBS; slot++) {
                    sub_8096AF8(&job, slot, dungeon);
                    if (job.unk0) {
                        ScenarioCalc(SCENARIO_SELECT, main, slot);
                        if (GetJobSlotInfo(slot)->missionType == WONDER_MAIL_MISSION_TYPE_OUTLAW_HUNT)
                            sTextbox->unk430 = 4;
                        else if (job.targetSpecies != MONSTER_NONE)
                            sTextbox->unk430 = 3;
                        else
                            sTextbox->unk430 = 1;
                        return 0;
                    }
                }
            }
            sTextbox->unk430 = 0;
            sub_8096BD0();
            ScenarioCalc(SCENARIO_SELECT, 0, 0);
            return 0;
          }
          case SPECIAL_TEXT_UNK_23: {
            u8 dungeon;
            u32 main, slot;

            if (!sub_8099328(&dungeon))
                return 0;
            GetScriptVarScenario(SCENARIO_SELECT, &main, &slot);
            if (!TYM_Create(slot, dungeon))
                return 0;
            ScenarioCalc(SCENARIO_SELECT, main, slot + 1);
            sTextbox->unk418 = &gUnknown_8116288;
            return 1;
          }
#endif
          case SPECIAL_TEXT_DOJO_ENTER:
            if (sTextbox->unk420 == 1) {
              u32 uVar19 = CheckQuest(QUEST_SQUARE_ASLEEP) == FALSE ? 0 : 4;
              ResetTextbox();
              if (MakuhitaDojo_New(uVar19)) {
                   return 1;
              }
              else
              {
                  sTextbox->unk430 = -1;
                  return 0;
              }
            }
            else
            {
                 switch(HandleMakuhitaDojoState())
                {
                    default:
                        return 1;
                    case 3:
                        sTextbox->unk430 = sub_802FED0();
                        MakuhitaDojo_Delete();
                        return 0;
                    case 2:
                        sTextbox->unk430 = -1;
                        MakuhitaDojo_Delete();
                        return 0;

                }
            }
            return 0;
          case SPECIAL_TEXT_DOJO_SUCCESS: {
            s32 var = 1;
            if (CheckQuest(QUEST_SQUARE_ASLEEP)) {
                var = 5;
            }
            ResetTextbox();
            if (MakuhitaDojo_New(var)) {
                sTextbox->unk418 = &gUnknown_8116298;
                return 1;
            }
            else {
                sTextbox->unk430 = -1;
                return 0;
            }
          }
          case SPECIAL_TEXT_DOJO_FAILURE: {
            s32 var = 2;
            if (CheckQuest(QUEST_SQUARE_ASLEEP)) {
                var = 6;
            }
            ResetTextbox();
            if (MakuhitaDojo_New(var)) {
                sTextbox->unk418 = &gUnknown_81162A8;
                return 1;
            }
            else {
                sTextbox->unk430 = -1;
                return 0;
            }
          }
          case SPECIAL_TEXT_DOJO_ALL_CLEARED: {
            s32 var = 3;
            if (CheckQuest(QUEST_SQUARE_ASLEEP)) {
                var = 7;
            }
            ResetTextbox();
            if (MakuhitaDojo_New(var)) {
                sTextbox->unk418 = &gUnknown_81162B8;
                return 1;
            }
            else {
               sTextbox->unk430 = -1;
                return 0;
            }
          }
        case SPECIAL_TEXT_PERSONALITY_QUIZ:
            sTextbox->unk418 = &gUnknown_81162C8;
            return 1;
        case SPECIAL_TEXT_UNK_29:
            sTextbox->unk418 = &gUnknown_81162D8;
            return 1;
        case SPECIAL_TEXT_SCRIPTING_MENU:
            ResetTextbox();
            if (sub_803B050()) {
                sub_803B100(sTextbox->unk5A4);
                sTextbox->unk418 = &gUnknown_81162E8;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        case SPECIAL_TEXT_UNK_12:
            sTextbox->unk430 = 1;
            break;
        case SPECIAL_TEXT_UNK_14:
        case SPECIAL_TEXT_UNK_15:
            ResetTextbox();
            return 0;
#ifndef SKY_STORY /* pick a Friend Area to warp to: no Friend Areas in the sky build */
          case 0x16:
            if (CreateFriendListMenu(2)) {
                sTextbox->unk418 = &gUnknown_81162F8;
                return 1;
            }
            sTextbox->unk430 = -2;
            return 0;
#endif
        case SPECIAL_TEXT_ITEM_REWARD:
            sTextbox->unk430 = TryGiveScriptItem(sTextbox->unk424, sTextbox->unk428);
            sTextbox->unk418 = &gUnknown_8116308;
            return 1;
        case SPECIAL_TEXT_UNK_2C: {
            s32 uVar13 = sTextbox->unk428;
            u8 uVar1 = sTextbox->unk424;
            ResetTextbox();
            if (sub_801B60C(uVar13,uVar1,1)) {
                sTextbox->unk418 = &gUnknown_8116318;
                return 1;
            }
            else {
                sTextbox->unk430 = -1;
                return 0;
            }
        }
        case SPECIAL_TEXT_TOOL_BOX:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                ShowWindows(NULL, 1, 1);
                if (sub_801A5D8(0,0,NULL,10)) {
                    return 1;
                }
                else {
                    sTextbox->unk430 = -1;
                    return 0;
                }
            }
            else {
                switch(sub_801A6E8(TRUE)) {
                    case 3: {
                        s32 itemArrayId = sub_801A8AC();
                        s32 itemId = gTeamInventoryRef->teamItems[itemArrayId].id;
                        if (IsEdibleItem(itemId)) {
                            BufferItemName(gFormatBuffer_Items[0],itemId,0);
                            ShiftItemsDownFrom(itemArrayId);
                            sTextbox->unk430 = 1;
                        }
                        else {
                            sTextbox->unk430 = -1;
                        }
                        sub_801A928();
                        return 0;
                    }
                    case 2:
                        sTextbox->unk430 = -1;
                        sub_801A928();
                        return 0;
                    default:
                        return 1;
                }
            }
            break;
        case SPECIAL_TEXT_CREDITS_NAME:
            if (sTextbox->unk420 == 1) {
                ResetTextbox();
                if (DrawCredits(sTextbox->unk424, sTextbox->unk428)) {
                    return 1;
                }
                sTextbox->unk430 = -1;
                return 0;
            }
            else {
                switch (sub_8035574()) {
                    case 2:
                    case 3:
                        sTextbox->unk430 = -1;
                        sub_803565C();
                        return 0;
                    default:
                        return 1;
                }
            }
            break;
        case SPECIAL_TEXT_SPINDA_JUICE_BAR: {
            u32 mode = CheckQuest(QUEST_SQUARE_ASLEEP) ? 1 : 0;

            ResetTextbox();
            if (CreateSpindaJuiceBar(mode)) {
                sTextbox->unk418 = &gSpindaJuiceBarHandlers;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        }
        case SPECIAL_TEXT_SPINDA_JUICE_SERVE:
            ResetTextbox();
            if (CreateSpindaJuiceServe()) {
                sTextbox->unk418 = &gSpindaJuiceBarHandlers;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        case SPECIAL_TEXT_RECYCLE_SHOP: {
            u32 mode = CheckQuest(QUEST_SQUARE_ASLEEP) ? 1 : 0;

            ResetTextbox();
            if (CreateRecycleShop(mode)) {
                sTextbox->unk418 = &gRecycleShopHandlers;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        }
#ifdef SKY_STORY
        case SPECIAL_TEXT_RECYCLE_SHOP_RESUME:
            ResetTextbox();
            if (ResumeRecycleShop()) {
                sTextbox->unk418 = &gRecycleShopHandlers;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        case SPECIAL_TEXT_TEAM_ASSEMBLY:
            ResetTextbox();
            if (CreateSkyAssembly()) {
                sTextbox->unk418 = &gSkyAssemblyHandlers;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        case SPECIAL_TEXT_SKY_APPRAISAL:
            ResetTextbox();
            if (CreateSkyAppraisal()) {
                sTextbox->unk418 = &gSkyAppraisalHandlers;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        case SPECIAL_TEXT_SKY_SWAP:
            ResetTextbox();
            if (CreateSkySwap()) {
                sTextbox->unk418 = &gSkySwapHandlers;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
        case SPECIAL_TEXT_SKY_DAY_CARE:
            ResetTextbox();
            if (CreateSkyDayCare()) {
                sTextbox->unk418 = &gSkyDayCareHandlers;
                return 1;
            }
            sTextbox->unk430 = -1;
            return 0;
#endif
        case SPECIAL_TEXT_CUSTOM_DEBUG_MENU:
            CreateCustomDebugMenu();
            sTextbox->unk418 = &gCustomDebugMenuHandlers;
            PlayMenuSoundEffect(MENU_SFX_INFO);
            return 1;
    }

    return 0;
}

static void sub_809C39C(void)
{
    sTextbox->unk430 = sub_801D178();
    if(sTextbox->unk430 == 3)
        GroundMainGroundRequest(FriendAreaIdToMapId(sub_801D1D4()), 0, -1);
    sub_801D1E0();
}

static void sub_809C3D8(void)
{
    sTextbox->unk430 = sub_801D178();
    if(sTextbox->unk430 == 3)
        GroundMainGroundRequest(FriendAreaIdToMapId(sub_801D1D4()), 0, -1);
    sub_801D1E0();
}

#ifndef SKY_STORY
static void sub_809C414(void)
{
    u8 val;

    val = sub_802540C();

    if(val != 0)
    {
        sTextbox->unk430 = val;
        GroundMainGroundRequest(FriendAreaIdToMapId(val), 0, -1);
    }
    else
{
        sTextbox->unk430 = -1;
    }
    CleanFriendListMenu();

}
#endif

static void sub_809C464(void)
{
	DeleteTestTracker();
	sub_8001064();
	sub_809965C();
}

static void sub_809C478(void)
{
    s32 temp;
    s32 temp1;

    if(sub_80356A0() == 0x3)
    {
        PlaySound(0x313);
        InitFlash();
        ClearFlashData();
    }

    sub_8035758();

    GetScriptVarScenario(SCENARIO_MAIN, &temp, &temp1);
    sub_80993C0(FALSE);
}

static void sub_809C4B0(void)
{
    s16 scriptID_s16;
    s32 scriptID = -1;

    if (sTextbox->unk430 == 0) {
        scriptID = sub_803B168();

        ASM_MATCH_TRICK(sTextbox->unk5A4);
        scriptID_s16 = scriptID;

        sTextbox->unk5A4 = scriptID_s16;
        sTextbox->unk430 = scriptID;
    }
    else {
        sTextbox->unk430 = -1;
    }

    sub_803B1BC();

    if (scriptID != -1)
        GroundMap_ExecuteEvent(scriptID, FALSE);
}

#ifndef SKY_STORY
static void sub_809C504(void)
{
    u8 temp;

    if(sub_80282DC(&temp) == 1)
    {
        sub_809927C(temp);
        sTextbox->unk430 = 1;
    }
    else
    {
        sTextbox->unk430 = -1;
    }
    sub_80282FC();
}

#endif
/* the job board's cleanup (EoS's guild boards in the sky build) */
static void sub_809C550(void)
{
    u32 ret;
    s32 val;

    ret = sub_802E90C();
    val = 0;
    sub_802E918();

    switch(ret)
    {
        case 1:
            if(ScriptVarScenarioBefore(SCENARIO_SUB1, 0x1D, 0x3))
               val = 1;
            break;
        case 2:
            if(ScriptVarScenarioBefore(SCENARIO_SUB1, 0x1F, 0x2))
                val = 2;
            break;
        case 3:
            if(ScriptVarScenarioBefore(SCENARIO_SUB8, 0x33, 0x8))
               val = 3;
            break;
    }
    sTextbox->unk430 = val;
}

#ifdef SKY_STORY
/* A question or a menu (not a plain message) wants the player: START's scene
 * skip stops there (sky_scene_skip.c). */
bool8 Textbox_WaitsForChoice(void)
{
    if (sTextbox == NULL)
        return FALSE;
    if (sTextbox->type == TEXTBOX_TYPE_4)
        return TRUE;
    return sTextbox->type != TEXTBOX_TYPE_0 && sTextbox->unk420 != 0 && sTextbox->unk420 != 3;
}
#endif
