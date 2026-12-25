#include "global.h"
#include "globaldata.h"
#include "constants/bg_music.h"
#include "constants/friend_area.h"
#include "constants/ground_map.h"
#include "constants/main_menu.h"
#include "structs/str_dungeon_setup.h"
#include "adventure_info.h"
#include "achievements.h"
#include "spinda_cafe.h"
#include "bg_control.h"
#include "bg_palette_buffer.h"
#include "window_buffer.h"
#include "code_800C9CC.h"
#include "code_800D090_1.h"
#include "code_8094F88.h"
#include "code_80958E8.h"
#include "code_8099360.h"
#include "code_80A26CC.h"
#include "cpu.h"
#include "custom_title_backgrounds.h"
#include "debug.h"
#include "decompress_at.h"
#include "def_filearchives.h"
#include "dungeon_info.h"
#include "debug_boot.h"
#include "event_flag.h"
#include "exclusive_pokemon.h"
#include "friend_area.h"
#include "friend_areas_map.h"
#include "game_options.h"
#include "graphics_memory.h"
#include "ground_main.h"
#include "main_loops.h"
#include "main_menu1.h"
#include "main_menu2.h"
#include "memory.h"
#include "moves.h"
#include "music.h"
#include "music_util.h"
#include "palette_util.h"
#include "play_time.h"
#include "pokemon.h"
#include "pokemon_3.h"
#include "quick_save_read.h"
#include "quick_save_write.h"
#include "random.h"
#include "rescue_team_info.h"
#include "run_dungeon.h"
#include "runtime.h"
#include "ui_style.h"
#include "save.h"
#include "sky_story.h"
#include "save_read.h"
#include "sprite.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"
#include "text_util.h"
#include "world_map.h"

typedef struct unkTalkTable
{
    u32 unk0;
    s16 species;
} unkTalkTable;

static EWRAM_DATA s32 sTitleBrightness = 0; // NDS=210FAC0
// TODO: I think there's a 2nd s32 here for the bottom screen TitleBrightness.

static EWRAM_INIT OpenedFile *sTitlePaletteFile = NULL;
#ifdef SKY_STORY
/* The title background on show, so the CG Gallery can put it back
 * (MainLoops_SkyReloadTitleBg). */
static EWRAM_DATA s8 sSkyTitleBgIndex = 0;
static EWRAM_DATA bool8 sSkyTitleBgKeep = FALSE;
#define SKY_KEEP_TITLE_BG(rnd) do { if (sSkyTitleBgKeep) rnd = sSkyTitleBgIndex; sSkyTitleBgIndex = rnd; } while (0)
#else
#define SKY_KEEP_TITLE_BG(rnd) do { } while (0)
#endif
static EWRAM_INIT u32 sMainLoopsUnk = MAINLOOPS_UNK_0;
static EWRAM_INIT TeamBasicInfo sTeamBasicInfo_203B040 = {
    .unk0 = 0,
#if defined(DEBUG_BOOT_STARTER) && defined(DEBUG_BOOT_PARTNER)
    /* Test hook (make DEBUG_BOOT_STARTER=... DEBUG_BOOT_PARTNER=...): the
     * team DEBUG_BOOT_EVENT creates. */
    .StarterID = DEBUG_BOOT_STARTER,
    .PartnerID = DEBUG_BOOT_PARTNER,
#else
    .StarterID = MONSTER_CHARMANDER,
    .PartnerID = MONSTER_SQUIRTLE,
#endif
    .StarterName = {""},
    .PartnerNick = {""},
};

static const unkTalkTable sBaseKindTable[17] = {
    [ 0] = { .unk0 =  0, .species = MONSTER_PIKACHU },
    [ 1] = { .unk0 =  1, .species = MONSTER_MEOWTH },
    [ 2] = { .unk0 =  2, .species = MONSTER_EEVEE },
    [ 3] = { .unk0 =  3, .species = MONSTER_SKITTY },
    [ 4] = { .unk0 =  4, .species = MONSTER_SQUIRTLE },
    [ 5] = { .unk0 =  5, .species = MONSTER_TOTODILE },
    [ 6] = { .unk0 =  6, .species = MONSTER_MUDKIP },
    [ 7] = { .unk0 =  7, .species = MONSTER_PSYDUCK },
    [ 8] = { .unk0 =  8, .species = MONSTER_CHARMANDER },
    [ 9] = { .unk0 =  9, .species = MONSTER_TORCHIC },
    [10] = { .unk0 = 10, .species = MONSTER_CYNDAQUIL },
    [11] = { .unk0 = 11, .species = MONSTER_CUBONE },
    [12] = { .unk0 = 12, .species = MONSTER_MACHOP },
    [13] = { .unk0 = 13, .species = MONSTER_BULBASAUR },
    [14] = { .unk0 = 14, .species = MONSTER_CHIKORITA },
    [15] = { .unk0 = 15, .species = MONSTER_TREECKO },
    [16] = { .unk0 =  0, .species = MONSTER_NONE },
};

static const unkTalkTable sTalkKindTable[5] = {
    [0] = { .unk0 = 1, .species = MONSTER_SQUIRTLE },
    [1] = { .unk0 = 1, .species = MONSTER_TOTODILE },
    [2] = { .unk0 = 3, .species = MONSTER_TORCHIC },
    [3] = { .unk0 = 3, .species = MONSTER_CHIKORITA },
    [4] = { .unk0 = 2, .species = MONSTER_NONE },
};

static void LoadAndRunDungeon_Async(DungeonSetupStruct *r0);
static void LoadAndRunQuickSaveDungeon_Async(DungeonSetupStruct *param_1);
static void LoadTitleScreen(void);
static void MainLoops_RunFrameActions(u32 unused);
static void NDS_LoadOverlay_GroundMain();
static void RemoveAllMoneyAndItems(void);
static void RemoveMoneyAndRandomItems(void);
static u32 RunGameMode_Async(u32 param_1);
static u32 xxx_script_related_8001334_Async(u32 startMode);
static u8 sub_8001170(void);
static void sub_80011CC(DungeonSetupSubstruct *info, u8 dungId);
static void sub_80011E8(DungeonSetupSubstruct *info);

#ifdef DEBUG_BOOT_MAP
/* Test hook (make DEBUG_BOOT_MAP=MAP_xxx): New Game skips the story and
 * enters that map with the default leader/partner and post-game progress. */
static void DebugBootMap_Setup(void)
{
    sub_8001064();
    ScenarioCalc(SCENARIO_MAIN, 18, 3);
    SetScriptVarValue(NULL, START_MODE, STARTMODE_CONTINUE_GAME);
    SetScriptVarValue(NULL, GROUND_ENTER, DEBUG_BOOT_MAP);
    SetScriptVarValue(NULL, GROUND_ENTER_LINK, 0);
}
#endif

#if defined(DEBUG_BOOT_RUNTIME) || (defined(DEBUG_BOOT_EVENT) && defined(DEBUG_BOOT_LEVEL))
/* Test hook (make DEBUG_BOOT_EVENT=... DEBUG_BOOT_LEVEL=n, or the runtime
 * DEBUG_BOOT_RUNTIME build's level): the team starts at level n, with the
 * level-up stat gains and moves of every level on the way (as
 * ApplyMaxLevelStatsToTeam, up to n). */
static void DebugBootLevel_Apply(s32 target)
{
    s32 monId;

    for (monId = 0; monId < NUM_MONSTERS; monId++) {
        Pokemon *mon = &gRecruitedPokemonRef->pokemon[monId];
        s32 level;

        if (!PokemonExists(mon) || (!IsMonTeamLeader(mon) && !IsMonPartner(mon)))
            continue;
        for (level = mon->level + 1; level <= target && level <= 100; level++) {
            LevelData levelData;
            u16 learnedMoves[16];
            s32 movesCount, i, slot;

            GetLvlUpEntry(&levelData, mon->speciesNum, level);
            mon->level = level;
            mon->currExp = levelData.expRequired;
            mon->pokeHP = min(mon->pokeHP + levelData.gainHP, 999);
            mon->offense.att[0] = min(mon->offense.att[0] + levelData.gainAtt[0], 255);
            mon->offense.att[1] = min(mon->offense.att[1] + levelData.gainAtt[1], 255);
            mon->offense.def[0] = min(mon->offense.def[0] + levelData.gainDef[0], 255);
            mon->offense.def[1] = min(mon->offense.def[1] + levelData.gainDef[1], 255);
            movesCount = GetMovesLearnedAtLevel(learnedMoves, mon->speciesNum, level, 999);
            for (i = 0; i < movesCount; i++) {
                for (slot = 0; slot < MAX_MON_MOVES; slot++) {
                    if (!MoveFlagExists(&mon->moves[slot])) {
                        InitZeroedPPPokemonMove(&mon->moves[slot], learnedMoves[i]);
                        break;
                    }
                }
            }
        }
    }
}
#endif

// arm9.bin::0200E0A8
void GameLoop_Async(void)
{
    u32 tmp;
    u8 tmp3 = 1;
    u32 nextMenu;
    u32 flag;

    InitHeap();
    InitializeRuntimeConfigFromRom();
    NDS_DebugInit();
    ResetSoundEffectCounters();
    NDS_LoadOverlay_GroundMain();
    ResetDialogueBox();
    LoadMonsterParameters();
    sub_8097670();
    InitAchievements();
    InitSpindaCafe();
    InitializePlayTime();
    LoadGameOptions();
    SetWindowBGColor();
    /* InitGraphics loaded the chrome sheet before the runtime config existed. */
    ApplyUiStyle();
    LoadExclusivePokemon();
    LoadFriendAreas();
    LoadItemParameters();
    LoadRescueTeamInfo();
    LoadWazaParameters();
    sub_80950BC();
    LoadMailInfo();
    sub_800CD64(0x8000, FALSE);
    sub_8012284();
    InitializeGameOptions(TRUE);
    SetWindowTitle(_("PKDi ver 1.0 [Apr 28 2006] 16:37:54"));
    sub_800DAAC();
    SetSavingIconCoords(NULL);

    tmp = 0;
    if (ReadSaveFromPak(&tmp))
        ThoroughlyResetScriptVars();
    LoadCharmaps();

    xxx_script_related_8001334_Async(STARTMODE_14);
    xxx_script_related_8001334_Async(STARTMODE_15);
    ClearScriptVarArray(NULL, EVENT_LOCAL);
    xxx_script_related_8001334_Async(STARTMODE_16);

    if (GetScriptVarValue(NULL, EVENT_LOCAL) == 0)
        xxx_script_related_8001334_Async(STARTMODE_17);

    while (TRUE) {
        sMainLoopsUnk = MAINLOOPS_UNK_0;
        SetFileSystemUnk(FILESYSTEM_UNK_2);
        ResetSprites(TRUE);
        UpdateFadeInTile(0);
        InitFontPalette();
        sub_800CDA8(2);
        ShowWindows(NULL, TRUE, TRUE);
        gUnknown_2026E4E = 0x1000;
        LoadTitleScreen();
        SetBG2RegOffsets(0, 0);
        SetBG3RegOffsets(0, 0);

        sTitleBrightness = 0;
        while (sTitleBrightness < 32) {
            s32 i;

            sTitleBrightness++;

            for (i = 0; i < 240; i++) {
                SetBGPaletteBufferColorRGB(i, &((RGB_Struct*)sTitlePaletteFile->data)[i], sTitleBrightness, NULL);
            }

            MainLoops_RunFrameActions(0);
        }

        if (tmp3) {
            PrepareSavePakRead();
            while ((tmp3 = ReadSavePak()))
                MainLoops_RunFrameActions(0);
            FinishReadSavePak();
        }

        tmp3 = 1;
#ifdef SKY_STORY
        StartNewBGM(MUS_SKY_TOP_MENU_THEME);
#else
        StartNewBGM(MUS_FILE_SELECT);
#endif
        flag = TRUE;
        sub_80095CC(0, 20);
        InitMainMenu();

        while (TRUE) {
            if (sub_80363E0()) {
                if (gRealInputs.pressed & L_BUTTON) {
                    flag = FALSE;
                    SetBGOBJEnableFlags(19);
                }
                else if (!flag && !(gRealInputs.held & L_BUTTON)) {
                    flag = TRUE;
                    SetBGOBJEnableFlags(0);
                }

                if (!flag) {
                    MainLoops_RunFrameActions(0);
                    continue;
                }
            }

            SetUpMenu();
            MainLoops_RunFrameActions(0);
            nextMenu = UpdateMenu();
            CleanUpMenu();

            if (nextMenu == 2)
                break;
            if (nextMenu == 4)
                break;
            if (nextMenu == MENU_NEW_GAME)
                break;
        }

        DeleteMainMenu();

        while (sTitleBrightness > 0) {
            s32 i;

            sTitleBrightness--;

            for (i = 0; i < 240; i++) {
                SetBGPaletteBufferColorRGB(i, &((RGB_Struct*)sTitlePaletteFile->data)[i], sTitleBrightness, NULL);
            }

            MainLoops_RunFrameActions(0);
        }

        CloseFile(sTitlePaletteFile);
        SetTitleBg8bpp(FALSE);
        ClearTitleBgMapsForGround();
        /* Hide BG2/BG3 until ground SELECT_MAP rebuilds them — otherwise one
         * frame can show title tilemap indices over new CHARBASE2 tiles. */
        SetBGOBJEnableFlags(0xC);
        MainLoops_RunFrameActions(0);

        switch (nextMenu) {
            case 2: {
                s32 mailIndex = GetFirstIndexofMailType(7);
                if (mailIndex != -1) {
                    DeleteMailAtIndex(mailIndex);
                    tmp3 = RunGameMode_Async(2);
                }
                else
                    tmp3 = RunGameMode_Async(1);

                break;
            }
            case 4: {
                tmp3 = RunGameMode_Async(3);
                break;
            }
            case MENU_NEW_GAME: {
                sub_80122A8();
                nullsub_33();
#ifdef DEBUG_BOOT_MAP
                DebugBootMap_Setup();
#endif
#if defined(DEBUG_BOOT_EVENT) || defined(DEBUG_BOOT_RUNTIME)
                /* Test hook: skip the quiz; ground_main runs the debug event. */
                if (DEBUG_BOOT_IS_ON()) {
                    sub_8001064();
                    ScenarioCalc(SCENARIO_MAIN, 2, 0);
#if defined(DEBUG_BOOT_LEVEL) || defined(DEBUG_BOOT_RUNTIME)
                    if (DEBUG_BOOT_GET_LEVEL() > 0)
                        DebugBootLevel_Apply(DEBUG_BOOT_GET_LEVEL());
#endif
                }
#endif
                tmp3 = RunGameMode_Async(0);
                break;
            }
        }

    }
}

// arm9.bin::0200E02C
static void MainLoops_RunFrameActions(u32 unused)
{
    DrawDialogueBoxString_Async();
    CopyWindowBgBuffer(NULL, COPY_WINDOW_BG_BUFFER_WIN0);
    nullsub_8(gGameOptionsRef->touchScreen);

    sub_8005180();
    // Extra call here in blue. Seems to be for 2nd screen sprites

    ToggleWindowBgBuffer();
    UpdateSoundEffectCounters();
    WaitForNextFrameAndAdvanceRNG();
    LoadBufferedInputs();

    CopySpritesToOam();
    sub_8005304();
    // 2 extra calls here in blue. They seem to be copies of the 2 above funcs, but for 2nd screen sprites

    TransferBGPaletteBuffer();
    xxx_call_update_bg_vram();
    DoScheduledMemCopies();
    xxx_call_update_bg_sound_input();

    ResetSprites(FALSE);
    // Extra call here in blue. Seems to be for 2nd screen sprites
}

typedef struct TitleMenuFile
{
    /* 0x0 */ u16 tilemap[2 * 32 * 32];
    /* 0x1000 */ u8 vramStuff[0x4B20];
} TitleMenuFile;

/* Max 8bpp tiles (CHARBASE1 tile 128 @ 0x6000 → 0xF600; 0xF800 in the sky
 * build, TITLE_BG_8BPP_MAX_TILES).
 * Indices 0–127 left free so VRAM 0x4F00–0x5FFF (window chrome) stays intact.
 * Title mode: BG0–2 maps at screenbases 6–8 (0x3000–0x47FF, above Continue
 * window GFX); BG3 map at screenbase 31 (0xF800, after the tile blob). */
#define CUSTOM_TITLE_8BPP_TILE_BASE 128
#define CUSTOM_TITLE_8BPP_MAX_TILES TITLE_BG_8BPP_MAX_TILES

static void LoadTitleScreen(void)
{
#ifndef SKY_STORY
    static const u8 *const sVanillaBG[3] = {"titlen0", "titlen1", "titlen2"};
    static const u8 *const sVanillaPal[3] = {"titlen0p", "titlen1p", "titlen2p"};
#endif
    static const u8 *const sCustomBG[CUSTOM_TITLE_BG_COUNT] = {
        "ctitle0", "ctitle1", "ctitle2", "ctitle3", "ctitle4", "ctitle5",
#ifdef SKY_STORY
        "ctitle6", "ctitle7", "ctitle8", "ctitle9",
#endif
    };
    static const u8 *const sCustomPal[CUSTOM_TITLE_BG_COUNT] = {
        "ctitle0p", "ctitle1p", "ctitle2p", "ctitle3p", "ctitle4p", "ctitle5p",
#ifdef SKY_STORY
        "ctitle6p", "ctitle7p", "ctitle8p", "ctitle9p",
#endif
    };
    OpenedFile *bgFile;
    s32 i, j;
    s32 rnd;

#ifndef SKY_STORY
    if (gRuntimeConfig.custom_title_backgrounds)
#endif
    {
        const u8 *srcData;
        u32 outLen;
        u8 *buf;
        u32 decompSize;
        u32 tileBytes;
        u16 *tilemap;

        rnd = RandInt(CUSTOM_TITLE_BG_COUNT);
        SKY_KEEP_TITLE_BG(rnd);
        sTitlePaletteFile = OpenFileAndGetFileDataPtr(sCustomPal[rnd], &gCustomTitleBgArchive);
        bgFile = OpenFileAndGetFileDataPtr(sCustomBG[rnd], &gCustomTitleBgArchive);

        srcData = bgFile->data;
        /* AT4PX bytes 5..6 are the compressed length; size from the output length at 0x10. */
        if (srcData[4] == 'N')
            outLen = srcData[5] | (srcData[6] << 8);
        else
            outLen = srcData[0x10] | (srcData[0x11] << 8);
        buf = MemoryAlloc((outLen + 3) & ~3, MEMALLOC_GROUP_0);
        decompSize = DecompressAT(buf, 0, srcData);
        if (decompSize < 0x1000)
            decompSize = 0x1000;
        tilemap = (u16 *)buf;
        tileBytes = decompSize - 0x1000;
        if (tileBytes > CUSTOM_TITLE_8BPP_MAX_TILES * 64)
            tileBytes = CUSTOM_TITLE_8BPP_MAX_TILES * 64;
        tileBytes = (tileBytes + 3) & ~3;

        for (i = 0; i < 32; i++) {
            for (j = 0; j < 32; j++) {
                u16 entry = tilemap[i * 32 + j + (32 * 32)];

                gBgTilemaps[2][i][j] = 0;
                gBgTilemaps[3][i][j] = (entry & ~0x3FF)
                    | ((entry & 0x3FF) + CUSTOM_TITLE_8BPP_TILE_BASE);
            }
        }

        SetTitleBg8bpp(TRUE);
        /* Hide the text system's 8px left gutter so full-bleed title art shows. */
        for (i = 0; i < 20; i++) {
            gBgTilemaps[0][i][0] = 0;
            gBgTilemaps[1][i][0] = 0;
        }
        ScheduleBgTilemapCopy(0);
        ScheduleBgTilemapCopy(1);
        ScheduleBgTilemapCopy(2);
        ScheduleBgTilemapCopy(3);
        CpuCopy((u32 *)(VRAM + 0x6000), buf + 0x1000, tileBytes);

        CloseFile(bgFile);
        MemoryFree(buf);
    }
#ifndef SKY_STORY
    else {
        TitleMenuFile *stru = MemoryAlloc(sizeof(TitleMenuFile), MEMALLOC_GROUP_0);

        SetTitleBg8bpp(FALSE);
        rnd = RandInt(3);
        SKY_KEEP_TITLE_BG(rnd);
        sTitlePaletteFile = OpenFileAndGetFileDataPtr(sVanillaPal[rnd], &gTitleMenuFileArchive);
        bgFile = OpenFileAndGetFileDataPtr(sVanillaBG[rnd], &gTitleMenuFileArchive);
        DecompressATFile(&stru->tilemap, 0, bgFile);

        for (i = 0; i < 32; i++) {
            for (j = 0; j < 32; j++) {
                u16 *ptr = stru->tilemap;
                gBgTilemaps[2][i][j] = ptr[i * 32 + j];
                gBgTilemaps[3][i][j] = ptr[i * 32 + j + (32 * 32)];
            }
        }

        ScheduleBgTilemapCopy(2);
        ScheduleBgTilemapCopy(3);
        CpuCopy((u32 *)(VRAM + 0x8000), stru->vramStuff, sizeof(stru->vramStuff));
        CloseFile(bgFile);
        MemoryFree(stru);
    }
#endif
}

#ifdef SKY_STORY
/* The CG Gallery (src/sky_cg_gallery.c) shows its CGs where the title
 * background is: this puts the same background back, its palette black (the
 * caller fades it in with MainLoops_SkyTitlePalette). */
void MainLoops_SkyReloadTitleBg(void)
{
    s32 i;

    if (sTitlePaletteFile != NULL)
        CloseFile(sTitlePaletteFile);
    sSkyTitleBgKeep = TRUE;
    LoadTitleScreen();
    sSkyTitleBgKeep = FALSE;
    for (i = 0; i < 240; i++)
        SetBGPaletteBufferColorRGB(i, &((RGB_Struct*)sTitlePaletteFile->data)[i], 0, NULL);
}

const RGB_Struct *MainLoops_SkyTitlePalette(void)
{
    return (const RGB_Struct *)sTitlePaletteFile->data;
}
#endif

#include "data/main_loops.h"

// arm9.bin::0200ED08
s32 GetMainLoopsUnk(void)
{
    return sMainLoopsUnk;
}

// arm9.bin::0200DB58
static void QuickSave_Async(u32 mode)
{
    s32 saveStatus;
    s32 counter;

    saveStatus = 0;
    counter = 0;
    UpdateFadeInTile(0);
    ResetDialogueBox();
    InitFontPalette();
    sub_800CDA8(2);
    sub_80095CC(0, 20);
    ShowWindows(NULL, TRUE, TRUE);
    sub_8009408(0, 20);
    gUnknown_2026E4E = 0x1000;
    sub_8099648();
    SetWindowBGColor();
    sub_8099690(0);
    sub_8099744();
    sub_8099750();
    SetCharacterMask(3);
    CopyWindowBgBuffer(NULL, COPY_WINDOW_BG_BUFFER_WIN0);
    ToggleWindowBgBuffer();
    CreateDialogueBoxAndPortrait(sSaveTextQuicksaving, 0, 0, 0x20);

    while (TRUE) {
        MainLoops_RunFrameActions(0);

        if (saveStatus < SAVE_COMPLETED) {
            sub_8014490();
            MainLoops_RunFrameActions(0);
            ShowWindows(NULL, TRUE, TRUE);
            MainLoops_RunFrameActions(0);
            break;
        }

        switch (saveStatus) {
            case SAVE_COMPLETED: {
                s32 local_18 = 0;
                DungeonLocation dl = { .id = DUNGEON_OUT_ON_RESCUE, .floor = 0 };

                SetDungeonLocationInfo(&dl);

                sub_80140DC();
                if (mode < 4)
                    saveStatus = WriteSavetoPak(&local_18, 1);
                else
                    saveStatus = SAVE_FAILED;

                if (saveStatus == SAVE_COMPLETED)
                    saveStatus = sub_80121E0(0xF1206);

                sub_8014114();

                if (saveStatus == SAVE_COMPLETED) {
                    switch (mode) {
                        case 1:
                        case 3: {
                            CreateDialogueBoxAndPortrait(sSaveTextYourAdventureHasBeenSaved, 0, 0, 0x321);
                            counter = 60;
                            saveStatus = SAVE_NOT_WRTTEN;
                            break;
                        }
                        case 0:
                        case 2:
                        default: {
                            CreateDialogueBoxAndPortrait(sSaveTextYourAdventureHasBeenSavedLong, 0, 0, 0x321);
                            counter = 60;
                            saveStatus = SAVE_NOT_WRTTEN;
                            break;
                        }
                    }
                }
                else if (saveStatus == SAVE_NOT_WRTTEN) {
                    CreateDialogueBoxAndPortrait(sSaveTextTheDataCouldNotBeWritten, 0, 0, 0);
                    saveStatus = SAVE_UNK3;
                }
                else {
                    CreateDialogueBoxAndPortrait(sSaveTextFailed, 0, 0, 0x301);
                    saveStatus = SAVE_FAILED;
                }
                break;
            }
            case SAVE_NOT_WRTTEN: {
                if (counter < 1)
                    saveStatus = SAVE_FAILED;
                else {
                    u16 pressed = gRealInputs.pressed;
                    counter--;
                    if (pressed & 3)
                        saveStatus = SAVE_FAILED;
                }
                break;
            }
            case SAVE_FAILED: {
                s32 temp;

                if (sub_80144A4(&temp) == 0)
                    saveStatus = SAVE_NO_STATUS;
                break;
            }
            case SAVE_UNK3: {
                break;
            }
            default: {
                saveStatus = SAVE_NO_STATUS;
                break;
            }
        }
    }
}

// arm9.bin::0200D998
static void sub_80008C0_Async(u32 errorKind)
{
    s32 saveStatus = SAVE_COMPLETED;
    s32 counter = 0;

    UpdateFadeInTile(0);
    ResetDialogueBox();
    InitFontPalette();
    sub_800CDA8(2);
    sub_80095CC(0, 20);
    ShowWindows(NULL, TRUE, TRUE);
    sub_8009408(0, 20);
    gUnknown_2026E4E = 0x1000;
    sub_8099648();
    SetWindowBGColor();
    sub_8099690(0);
    sub_8099744();
    sub_8099750();
    SetCharacterMask(3);

    switch (errorKind) {
        case 0: {
            CreateDialogueBoxAndPortrait(sSaveTextError, 0, 0, 0x20);
            saveStatus = SAVE_FAILED;
            break;
        }
        case 1: {
            CreateDialogueBoxAndPortrait(sSaveTextCantResume, 0, 0, 0x301);
            saveStatus = SAVE_NOT_WRTTEN;
            break;
        }
        case 2: {
            CreateDialogueBoxAndPortrait(sSaveTextMayNotResume, 0, 0, 0x301);
            saveStatus = SAVE_NOT_WRTTEN;
            break;
        }
        case 3: {
            CreateDialogueBoxAndPortrait(sSaveTextMayNotResume, 0, 0, 0x301);
            saveStatus = SAVE_NOT_WRTTEN;
            break;
        }
    }

    while (TRUE) {
        MainLoops_RunFrameActions(0);

        if (saveStatus < 0)
            break;

        switch (saveStatus) {
            case 0: {
                if (counter <= 0)
                    saveStatus = SAVE_NOT_WRTTEN;
                else {
                    u16 pressed = gRealInputs.pressed;
                    counter--;
                    if (pressed & 3)
                        saveStatus = SAVE_NOT_WRTTEN;
                }
                break;
            }
            case 1: {
                s32 temp;
                if (sub_80144A4(&temp) == 0)
                    saveStatus = SAVE_NO_STATUS;
                break;
            }
            case 2: {
                break;
            }
            default: {
                saveStatus = SAVE_NO_STATUS;
                break;
            }
        }
    }

    sub_8014490();
    MainLoops_RunFrameActions(0);
    ShowWindows(NULL ,TRUE, TRUE);
    MainLoops_RunFrameActions(0);
}

// arm9.bin::0200D1E0
static u32 RunGameMode_Async(u32 a0)
{
    s32 mode = GetScriptVarValue(NULL, START_MODE);
    bool8 ret = FALSE;

    ResetSoundEffectCounters();
    FadeOutAllMusic(0x10);
    if (mode == STARTMODE_CONTINUE_QUICKSAVE) {
        if (a0 == 2) {
            mode = STARTMODE_8;
        }
        else if (a0 == 3) {
            mode = STARTMODE_11;
            SetScriptVarValue(NULL, START_MODE, 11);
            sub_8096BD0();
            QuickSave_Async(3);
        }
    }
    else if (mode != STARTMODE_NEW_GAME && mode != STARTMODE_11) {
        mode = STARTMODE_CONTINUE_GAME;
    }

    ClearScriptVarArray(NULL, EVENT_S08E01);
    while (TRUE) {
        s32 r5;
#ifndef SKY_STORY
        struct FriendAreasMapSetupStruct friendAreasSetup;
#endif
        struct WorldMapSetupStruct worldMapSetup;
        DungeonSetupStruct dungeonSetup;
        s16 scriptDungeon;

        if (mode == STARTMODE_FRIEND_AREAS) {
#ifdef SKY_STORY
            /* No Friend Areas map in the sky build (no ground script asks
             * for it): back to the ground map that was left. */
            mode = STARTMODE_GROUND;
            continue;
#else
            u8 friendAreaId = MapIdToFriendAreaId(GetScriptVarValue(NULL,GROUND_ENTER));

            friendAreasSetup.friendAreasMapPtr = MemoryAlloc(sizeof(*friendAreasSetup.friendAreasMapPtr), MEMALLOC_GROUP_8);
            friendAreasSetup.startingFriendAreaId = friendAreaId;
            friendAreasSetup.unk5 = CheckQuest(QUEST_CAN_DEPOSIT_PARTNER);
            ShowFriendAreasMap_Async(&friendAreasSetup);
            MemoryFree(friendAreasSetup.friendAreasMapPtr);
            if (friendAreasSetup.chosenAreaId != FRIEND_AREA_COUNT) {
                s32 mapId;
                u32 areaId = friendAreasSetup.chosenAreaId;
                if (areaId != FRIEND_AREA_NONE) {
                    mapId = FriendAreaIdToMapId(areaId);
                }
                else {
                    mapId = MAP_TEAM_BASE;
                }
                SetScriptVarValue(NULL,GROUND_ENTER,mapId);
                SetScriptVarValue(NULL,GROUND_ENTER_LINK,0);
            }
            mode = STARTMODE_GROUND;
            continue;
#endif
        }
        else if (mode == STARTMODE_DUNGEON_FROM_WORLD_MAP) {
            s32 i;

            s32 scriptDungeonId = (s16) GetScriptVarValue(NULL, DUNGEON_SELECT);
            u8 dungeonId = ScriptDungeonIdToDungeonId(scriptDungeonId);
            for (i = 0; i < WORLD_MAP_UNK_6D_COUNT; i++) {
                worldMapSetup.info.unk6D[i] = sub_80A28F0(i);
            }

            if (dungeonId == DUNGEON_INVALID) {
                mode = STARTMODE_GROUND;
                continue;
            }

            worldMapSetup.info.startLocation.id = DUNGEON_OUT_ON_RESCUE;
            sub_80011CC(&worldMapSetup.info.unk4, dungeonId);
            worldMapSetup.info.canChangeLeader = worldMapSetup.info.unk4.canChangeLeader;
            switch ((s16) sub_80A2750(scriptDungeonId)) {
                case 1:
                    if (sub_80990EC(&dungeonSetup.info, scriptDungeonId)) {
                        worldMapSetup.info.unk4.unkC = dungeonSetup.info.sub0.unkC;
                        worldMapSetup.info.mon = dungeonSetup.info.mon;
                    }
                    break;
                case 2:
                    if (sub_8096A08(worldMapSetup.info.unk4.unk0.id, &worldMapSetup.info.mon)) {
                        worldMapSetup.info.unk4.unkC = 1;
                    }
                    else {
                        worldMapSetup.info.unk4.unkC = 0;
                    }
                    break;
            }

            worldMapSetup.worldMap = MemoryAlloc(sizeof(*worldMapSetup.worldMap), MEMALLOC_GROUP_8);
            ShowWorldMap_Async(&worldMapSetup);
            MemoryFree(worldMapSetup.worldMap);
            if (!worldMapSetup.dungeonEntered) {
                mode = STARTMODE_GROUND;
                continue;
            }
            SetScriptVarValue(NULL, DUNGEON_ENTER, scriptDungeonId);
            sMainLoopsUnk = MAINLOOPS_UNK_2;
            SetFileSystemUnk(FILESYSTEM_UNK_4);
            r5 = xxx_script_related_8001334_Async(STARTMODE_DUNGEON_FROM_WORLD_MAP);
        }
        else if (mode == STARTMODE_8) {
            r5 = 0;
        }
        else if (mode == STARTMODE_CONTINUE_QUICKSAVE) {
            r5 = 2;
        }
        else {
            if (mode == STARTMODE_11) {
                RemoveAllMoneyAndItems();
            }
            else if (mode == STARTMODE_DUNGEON_LOST) {
                RemoveMoneyAndRandomItems();
            }
            sMainLoopsUnk = MAINLOOPS_UNK_2;
            SetFileSystemUnk(FILESYSTEM_UNK_4);
            r5 = xxx_script_related_8001334_Async(mode);
            if (r5 == 14) {
                break;
            }
            else if (r5 == 5) {
                mode = STARTMODE_FRIEND_AREAS;
                continue;
            }
            else if (r5 == 6) {
                mode = STARTMODE_DUNGEON_FROM_WORLD_MAP;
                continue;
            }
        }

        dungeonSetup.info.sub0.unkD = 0;
        dungeonSetup.info.sub0.unkC = 0;
        MemoryFill8(&dungeonSetup.info.mon, 0, sizeof(dungeonSetup.info.mon));
        dungeonSetup.info.mon.speciesNum = 0;
        if (r5 == 7) {
            if (!sub_80991E0(&dungeonSetup.info, &scriptDungeon)) {
                r5 = 13;
                mode = STARTMODE_DUNGEON_WON;
            }
        }
        else if (r5 == 8) {
            if (!sub_80991E0(&dungeonSetup.info, &scriptDungeon)) {
                r5 = 13;
                mode = STARTMODE_DUNGEON_WON;
            }
            else if (sub_8096A08(dungeonSetup.info.sub0.unk0.id, &dungeonSetup.info.mon)) {
                dungeonSetup.info.sub0.unkC = 1;
            }
        }
        else if (r5 == 10) {
            if (!sub_80991E0(&dungeonSetup.info, &scriptDungeon)) {
                r5 = 13;
                mode = STARTMODE_DUNGEON_WON;
            }
        }
        else if (r5 == 9) {
            if (!sub_80991E0(&dungeonSetup.info, &scriptDungeon)) {
                r5 = 11;
                mode = STARTMODE_DUNGEON_LOST;
            }
        }
        else if (r5 == 0) {
            u32 var = sub_8011FA8();
            if (var == 0xF1207) {
                dungeonSetup.info.sub0.unkD = 1;
                dungeonSetup.info.sub0.unk4 = 1;
                dungeonSetup.info.sub0.missionKind = DUNGEON_MISSION_UNK0;
                if (gUnknown_203B484->unk4.speciesNum != 0) {
                    dungeonSetup.info.sub0.unkC = 1;
                    dungeonSetup.info.mon = gUnknown_203B484->unk4;
                }
                else {
                    dungeonSetup.info.sub0.unkC = 0;
                }
                MemoryFill8(&gUnknown_203B484->unk4, 0, sizeof(gUnknown_203B484->unk4));
                gUnknown_203B484->unk4.speciesNum = 0;
            }
            else if (var == 0xF1208) {
                r5 = 1;
                mode = STARTMODE_11;
                sub_8096BD0();
            }
            else {
                r5 = 1;
                mode = STARTMODE_11;
                sub_8096BD0();
            }

            if (r5 == 1) {
                MemoryFill8(&gUnknown_203B484->unk4, 0, sizeof(gUnknown_203B484->unk4));
                gUnknown_203B484->unk4.speciesNum = 0;
            }
        }
        else if (r5 == 2) {
            if (sub_8011C1C() == 2) {
                u32 var = sub_8011FA8();
                dungeonSetup.info.sub0.unk4 = 1;
                dungeonSetup.info.sub0.unkD = 0;
                if (var == 0xF1207) {
                    ;
                }
                else if (var == 0xF1208) {
                    r5 = 1;
                    mode = STARTMODE_11;
                    sub_8096BD0();
                }
                else {
                    r5 = 1;
                    mode = STARTMODE_11;
                    sub_8096BD0();
                }
            }
            else {
                r5 = 3;
            }

            if (r5 == 3) {
                u8 r4 = sub_8001170();
                r5 = 1;
                mode = STARTMODE_11;
                sub_8096BD0();
                if (r4 != 63 && r4 != 99 && IsEnterWithoutGameSave(r4)) {
                    if (sub_8011C1C() == 2) {
                        r5 = 3;
                        mode = STARTMODE_CONTINUE_QUICKSAVE;
                    }
                    else {
                        r5 = 12;
                        mode = STARTMODE_10;
                    }
                }

                if (r5 == 1) {
                    sub_8011C1C();
                }
            }
            else if (r5 == 4) {
                r5 = 1;
                mode = STARTMODE_11;
                sub_8096BD0();
                sub_80008C0_Async(1);
            }
            else if (r5 == 1) {
                mode = STARTMODE_11;
                sub_8096BD0();
            }
        }

        if (r5 == 7 || r5 == 8 || r5 == 9 || r5 == 10 || r5 == 0 || r5 == 2 || r5 == 3) {
            if (r5 != 0 && r5 != 2 && r5 != 3) {
                u8 r6 = sub_8001170();

                IncrementNumAdventures();
                if (r5 == 9) {
                    u8 sp554;

                    if (sub_8099394(&sp554)) {
                        unkStruct_203B480 *mail = GetMailatIndex(sp554);
                        mail->rescuesAllowed = (mail->rescuesAllowed > 1) ? mail->rescuesAllowed - 1 : 0;
                    }
                }

                if (r6 == 63) {
                    QuickSave_Async(0);
                }
                else if (!IsEnterWithoutGameSave(r6)) {
                    QuickSave_Async(0);
                }
            }

            sMainLoopsUnk = MAINLOOPS_UNK_1;
            SetFileSystemUnk(FILESYSTEM_UNK_3);
            dungeonSetup.unk0 = 1;
            sub_80011E8(&dungeonSetup.info.sub0);
            LoadAndRunQuickSaveDungeon_Async(&dungeonSetup);
            if (dungeonSetup.info.unk7C == 3) {
                ret = TRUE;
                break;
            }
            if (dungeonSetup.info.unk7C == -2) {
                ret = TRUE;
                break;
            }

            ClearScriptVarArray(NULL, EVENT_S08E01);
            switch (dungeonSetup.info.unk7C) {
                case 1:
                case 4:
                    mode = STARTMODE_DUNGEON_WON;
                    SetScriptVarArrayValue(NULL, EVENT_S08E01, 0, (dungeonSetup.info.unk7E != 0) ? 2 : 1);
                    break;
                case 2:
                    mode = STARTMODE_10;
                    break;
                case -1:
                    mode = STARTMODE_DUNGEON_LOST;
                    sub_8096BD0();
                    break;
                case 5:
                    mode = STARTMODE_11;
                    sub_8096BD0();
                    break;
                default:
                    mode = STARTMODE_11;
                    sub_8096BD0();
                    break;
            }
        }
    }

    return ret;
}

// This func is probably used for running the dungeon in general (and updating RNG mechanics), not just quicksave.
// More documentation needed to be sure
// It'd also be cool to see what happens if a quicksave load fails and the dungeon is skipped entirely
// arm9.bin::0200D01C
static void LoadAndRunQuickSaveDungeon_Async(DungeonSetupStruct *setupStr)
{
    u8 quickSaveValid;
    s32 quickSaveStatus;
    s32 local_1c; // 0x4800
    s32 dungeonStructSize; // sizeof(Dungeon)

    quickSaveValid = TRUE;
    sMainLoopsUnk = MAINLOOPS_UNK_1;

    SetFileSystemUnk(FILESYSTEM_UNK_3);
    ResetDialogueBox();
    sub_8043D50(&local_1c, &dungeonStructSize);

#ifdef SKY_STORY
    /* the save buffer: only to read a saved run here; RunDungeon_Async
     * allocates it at a run's end */
    setupStr->info.dungeon = MemoryAlloc(dungeonStructSize, MEMALLOC_GROUP_7);
    setupStr->info.unk74 = setupStr->info.sub0.unk4 ? MemoryAlloc(local_1c, MEMALLOC_GROUP_7) : NULL;
#else
    setupStr->info.unk74 = MemoryAlloc(local_1c, MEMALLOC_GROUP_7); // size: 0x4800
    setupStr->info.dungeon = MemoryAlloc(dungeonStructSize, MEMALLOC_GROUP_7); // size: sizeof(Dungeon)
#endif

    if (setupStr->info.sub0.unk4) {
        PrepareQuickSaveRead(setupStr->info.unk74, local_1c);

        while (TRUE) {
            if (!ReadQuickSave())
                break;
            MainLoops_RunFrameActions(0);
        }

        quickSaveValid = IsQuickSaveValid();
        FinishQuickSaveRead();
        StopBGMResetSoundEffectCounters();

        if (quickSaveValid)
            sub_80121E0(0xF1208);
        else
            sub_80121E0(0xF1209);

        StartBGMusic();
    }
    else {
        #ifndef SKY_STORY
        /* the sky build fills its boards when they are opened (refresh_bulletin_on_exit):
         * a roll here would move the story's random sequence (the dungeons' seeds) */
        GeneratePelipperJobs();
#else
        SkyBoards_NewDay();
#endif
        sub_80961B4();
        sub_808ED00();
    }

    if (quickSaveValid) {
        LoadAndRunDungeon_Async(setupStr);
        sub_8099648();
        SetWindowBGColor();
        sub_8099690(0);
    }
    else
        setupStr->info.unk7C = 5;

    if (setupStr->info.unk7C == -2)
        sub_809542C(&setupStr->info.unk84);

    if (setupStr->info.unk7C == 3 || setupStr->info.unk7C == -2) {
        SetDungeonLocationInfo(&setupStr->info.unk80);
        StopBGMusic();

        if (setupStr->info.unk7C == -2)
            PrepareQuickSaveWrite(setupStr->info.unk74, local_1c, 1);
        else
            PrepareQuickSaveWrite(setupStr->info.unk74, local_1c, 0);

        while ((quickSaveStatus = WriteQuickSave(), (quickSaveStatus != 2))) {
            if (quickSaveStatus == 3)
                break;
            if (quickSaveStatus == 1) {
                MemoryFree(setupStr->info.dungeon);
                MemoryFree(setupStr->info.unk74);
            }

            MainLoops_RunFrameActions(0);
        }
        FinishQuickSaveWrite();
    }
    else {
        sub_808ED00();
        MemoryFree(setupStr->info.dungeon);
        MemoryFree(setupStr->info.unk74);
    }
}

// arm9.bin::0200CFF4
void ReadTeamBasicInfo(TeamBasicInfo *dst)
{
    *dst = sTeamBasicInfo_203B040;
}

// arm9.bin::0200CFA4
void WriteTeamBasicInfo(TeamBasicInfo *src)
{
    sTeamBasicInfo_203B040 = *src;
}

// arm9.bin::0200CE48
void sub_8001064(void)
{
    const unkTalkTable *psVar2;
    u8 buffer2 [20];
    u8 buffer1 [20];

    if (GetLeaderMon1() == NULL) {
        if (sTeamBasicInfo_203B040.StarterName[0] == '\0') {
            CopyMonsterNameToBuffer(buffer1, sTeamBasicInfo_203B040.StarterID);
            CopyStringtoBuffer(buffer2, buffer1);
            CreateLeaderPartnerData(sTeamBasicInfo_203B040.StarterID, TRUE, buffer2);
        }
        else
            CreateLeaderPartnerData(sTeamBasicInfo_203B040.StarterID, TRUE, sTeamBasicInfo_203B040.StarterName);
    }

    if (GetPartnerMon() == NULL) {
        if (sTeamBasicInfo_203B040.PartnerNick[0] == '\0') {
            CopyMonsterNameToBuffer(buffer1, sTeamBasicInfo_203B040.PartnerID);
            CopyStringtoBuffer(buffer2, buffer1);
            CreateLeaderPartnerData(sTeamBasicInfo_203B040.PartnerID, FALSE, buffer2);
        }
        else
            CreateLeaderPartnerData(sTeamBasicInfo_203B040.PartnerID, FALSE, sTeamBasicInfo_203B040.PartnerNick);
    }

    if (sTeamBasicInfo_203B040.StarterID != MONSTER_NONE) {
        psVar2 = &sBaseKindTable[0];
        while (psVar2->species != MONSTER_NONE && sTeamBasicInfo_203B040.StarterID != psVar2->species) {
            psVar2++;
        }
        SetScriptVarValue(NULL, BASE_KIND, psVar2->unk0);
    }

    if (sTeamBasicInfo_203B040.PartnerID != MONSTER_NONE) {
        psVar2 = &sTalkKindTable[0];
        while (psVar2->species != MONSTER_NONE && sTeamBasicInfo_203B040.PartnerID != psVar2->species) {
            psVar2++;
        }
        SetScriptVarValue(NULL, PARTNER_TALK_KIND, psVar2->unk0);
    }

    ApplyMaxLevelStatsToTeam();
}

// arm9.bin::0200CDD4
static u8 sub_8001170(void)
{
    s16 local_10;
    s16 rescueDungeonId;
    u8 auStack_b;
    u8 dungeonID = NUM_DUNGEONS + 1;

    if (sub_80992E0(&local_10, &rescueDungeonId))
        dungeonID = ScriptDungeonIdToDungeonId(local_10);
    else if (!sub_8099328(&dungeonID) && !sub_8099360(&dungeonID) && sub_8099394(&auStack_b))
        dungeonID = DUNGEON_OUT_ON_RESCUE;

    return dungeonID;
}

// arm9.bin::0200CDA4
static void sub_80011CC(DungeonSetupSubstruct *info, u8 dungId)
{
    info->unk0.id = dungId;
    info->unk0.floor = 0;

    sub_80011E8(info);

    info->missionKind = DUNGEON_MISSION_UNK0;
    info->unk4 = 0;
    info->unkC = 0;
    info->unkD = 0;
}

// arm9.bin::0200CD1C
static void sub_80011E8(DungeonSetupSubstruct *info)
{
    info->canChangeLeader = CheckQuest(QUEST_CAN_CHANGE_LEADER);
    info->canRecruit = CheckQuest(QUEST_CAN_RECRUIT);
    info->unlockedEvolutions = CheckQuest(QUEST_UNLOCKED_EVOLUTIONS);
    info->hasInventory = CheckQuest(QUEST_SET_TEAM_NAME);
    info->unkA = CheckQuest(QUEST_UNK5);

    if (CheckQuest(QUEST_LEGEND_HO_OH) && CheckQuest(QUEST_LEGEND_MEWTWO) && CheckQuest(QUEST_LEGEND_MEW))
        info->canRecruitRescueTeamMazeBosses = TRUE;
    else
        info->canRecruitRescueTeamMazeBosses = FALSE;
}

// arm9.bin::0200CC4C
static void RemoveMoneyAndRandomItems(void)
{
    s32 i;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        if (RandInt(100) < 50)
            ZeroOutItem(&gTeamInventoryRef->teamItems[i]);
    }

    FillInventoryGaps();

    for (i = 0; i < NUM_MONSTERS; i++) {
        Pokemon *mon = &gRecruitedPokemonRef->pokemon[i];
        if (PokemonExists(mon) && PokemonIsOnTeam(mon))
            mon->heldItem.id = ITEM_NOTHING;
    }

    gTeamInventoryRef->teamMoney = 0;
}

// arm9.bin::0200CB88
static void RemoveAllMoneyAndItems(void)
{
    s32 i;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        ZeroOutItem(&gTeamInventoryRef->teamItems[i]);
    }

    FillInventoryGaps();

    for (i = 0; i < NUM_MONSTERS; i++) {
        Pokemon *mon = &gRecruitedPokemonRef->pokemon[i];
        if (PokemonExists(mon) && PokemonIsOnTeam(mon))
            mon->heldItem.id = ITEM_NOTHING;
    }

    gTeamInventoryRef->teamMoney = 0;
}

// arm9.bin::0200CB14
static void NDS_LoadOverlay_GroundMain()
{

}

// arm9.bin::0200CADC
static void nullsub_2(DungeonSetupStruct *r0)
{
    // (not a nullsub in the NDS)
    // Probably loads the dungeon overlay?
}

// arm9.bin::0200CAD0
// startMode: See enum "StartModeVal"
static u32 xxx_script_related_8001334_Async(u32 startMode)
{
    return xxx_script_related_8098468_Async(startMode);
}

// arm9.bin::0200CA1C
static void LoadAndRunDungeon_Async(DungeonSetupStruct *setupPtr)
{
    nullsub_2(setupPtr);
    RunDungeon_Async(setupPtr);
    NDS_LoadOverlay_GroundMain();
}

// TODO: NDS has another func here (arm9.bin::0200C970)

// arm9.bin::0200C96C
void nullsub_3(s32 yPos, s32 a1)
{

}
