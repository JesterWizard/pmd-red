/*
 * Explorers of Sky demake: dungeons use the EoS Beach Cave tileset
 * (dungeon.bin #1), converted by tools/convert_eos_dungeon_tileset.py into
 * the five pieces Red loads per tileset (fon/cel/cex/pal/canm). Game logic
 * keeps the Lapis Cave tileset id (water terrain etc.); only the graphics,
 * palette and autotile table are swapped.
 *
 * The sky ROM has no Red dungeon tilesets (b##fon/cel/cex/pal/canm/emap are
 * left out of its dungeon archive, tools/make_sky_dungeon_archive.py), so
 * every tileset id draws Beach Cave: pre-drawn background tilesets (ids 0x40+,
 * Red's boss rooms) the Beach Cave Pit background, the rest the Beach Cave
 * floors. Dungeon-type ground maps (Red's dungeon entrances and summits) draw
 * the Beach Cave floor tiles too. Drenched Bluff's floors (tileset id
 * SKY_DRENCHED_BLUFF_TILESET) draw EoS dungeon.bin #2, Mt. Bristle's
 * (SKY_MT_BRISTLE_TILESET) EoS dungeon.bin #3, and Mt. Bristle Peak
 * (SKY_MT_BRISTLE_PEAK_TILESET, a pre-drawn background id) EoS's fixed-floor
 * background dungeon_bg1. Waterfall Cave's floors (SKY_WATERFALL_CAVE_TILESET)
 * draw EoS dungeon.bin #4, Apple Woods' (SKY_APPLE_WOODS_TILESET) #5; chapter 7's
 * dungeons #6-#9, chapter 8's Foggy Forest and Forest Path #10 and #11.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "sky_story.h"
#include "cpu.h"
#include "structs/rgb.h"
#include "structs/str_dungeon.h"
#include "structs/str_file_system.h"

#include "data/sky_beach_cave_tileset.h"
#include "data/sky_beach_cave_pit_tileset.h"
#include "data/sky_drenched_bluff_tileset.h"
#include "data/sky_mt_bristle_tileset.h"
#include "data/sky_mt_bristle_peak_tileset.h"
#include "data/sky_waterfall_cave_tileset.h"
#include "data/sky_apple_woods_tileset.h"
#include "data/sky_craggy_coast_tileset.h"
#include "data/sky_side_path_tileset.h"
#include "data/sky_mt_horn_tileset.h"
#include "data/sky_rock_path_tileset.h"
#include "data/sky_foggy_forest_tileset.h"
#include "data/sky_forest_path_tileset.h"
#include "data/sky_steam_cave_tileset.h"
#include "data/sky_steam_cave_peak_tileset.h"
#include "data/sky_amp_plains_tileset.h"
#include "data/sky_far_amp_plains_tileset.h"
#include "data/sky_amp_clearing_tileset.h"
#include "data/sky_northern_desert_tileset.h"
#include "data/sky_northern_desert_deep_tileset.h"
#include "data/sky_quicksand_cave_tileset.h"
#include "data/sky_quicksand_pit_tileset.h"
#include "data/sky_underground_lake_tileset.h"
#include "data/sky_crystal_cave_tileset.h"
#include "data/sky_crystal_cave_deep_tileset.h"
#include "data/sky_crystal_crossing_tileset.h"
#include "data/sky_crystal_lake_tileset.h"
#include "data/sky_chasm_cave_tileset.h"
#include "data/sky_chasm_cave_deep_tileset.h"
#include "data/sky_dark_hill_tileset.h"
#include "data/sky_dark_hill_deep_tileset.h"
#include "data/sky_sealed_ruin_tileset.h"
#include "data/sky_sealed_ruin_pit_tileset.h"
#include "data/sky_brine_cave_tileset.h"
#include "data/sky_brine_cave_deep_tileset.h"
#include "data/sky_brine_sea_cave_tileset.h"
#include "data/sky_lower_brine_tileset.h"
#include "data/sky_brine_pit_tileset.h"
#include "data/sky_hidden_land_tileset.h"
#include "data/sky_temporal_tower_tileset.h"
#include "data/sky_temporal_summit_tileset.h"
#include "data/sky_dusk_forest_tileset.h"
#include "data/sky_dusk_forest_deep_tileset.h"
#include "data/sky_deep_dusk_forest_tileset.h"
#include "data/sky_deep_dusk_forest_deep_tileset.h"
#include "data/sky_dojo_normal_fly_tileset.h"
#include "data/sky_dojo_dark_fire_tileset.h"
#include "data/sky_dojo_rock_water_tileset.h"
#include "data/sky_dojo_grass_tileset.h"
#include "data/sky_dojo_elec_steel_tileset.h"
#include "data/sky_dojo_ice_ground_tileset.h"
#include "data/sky_dojo_fight_psych_tileset.h"
#include "data/sky_dojo_poison_bug_tileset.h"
#include "data/sky_dojo_dragon_tileset.h"
#include "data/sky_dojo_ghost_tileset.h"
#include "data/sky_dojo_explorer_tileset.h"
#include "data/sky_dojo_final_tileset.h"

static const OpenedFile sPaletteFile = { NULL, sBeachCavePalette };
static const OpenedFile sAnimFile = { NULL, sBeachCaveAnim };
static const OpenedFile sPitPaletteFile = { NULL, sBeachCavePitPalette };
static const OpenedFile sPitAnimFile = { NULL, sBeachCavePitAnim };
static const OpenedFile sDrenchedBluffPaletteFile = { NULL, sDrenchedBluffPalette };
static const OpenedFile sDrenchedBluffAnimFile = { NULL, sDrenchedBluffAnim };
static const OpenedFile sMtBristlePaletteFile = { NULL, sMtBristlePalette };
static const OpenedFile sMtBristleAnimFile = { NULL, sMtBristleAnim };
static const OpenedFile sMtBristlePeakPaletteFile = { NULL, sMtBristlePeakPalette };
static const OpenedFile sMtBristlePeakAnimFile = { NULL, sMtBristlePeakAnim };
static const OpenedFile sWaterfallCavePaletteFile = { NULL, sWaterfallCavePalette };
static const OpenedFile sWaterfallCaveAnimFile = { NULL, sWaterfallCaveAnim };
static const OpenedFile sAppleWoodsPaletteFile = { NULL, sAppleWoodsPalette };
static const OpenedFile sAppleWoodsAnimFile = { NULL, sAppleWoodsAnim };
static const OpenedFile sCraggyCoastPaletteFile = { NULL, sCraggyCoastPalette };
static const OpenedFile sCraggyCoastAnimFile = { NULL, sCraggyCoastAnim };
static const OpenedFile sSidePathPaletteFile = { NULL, sSidePathPalette };
static const OpenedFile sSidePathAnimFile = { NULL, sSidePathAnim };
static const OpenedFile sMtHornPaletteFile = { NULL, sMtHornPalette };
static const OpenedFile sMtHornAnimFile = { NULL, sMtHornAnim };
static const OpenedFile sRockPathPaletteFile = { NULL, sRockPathPalette };
static const OpenedFile sRockPathAnimFile = { NULL, sRockPathAnim };
static const OpenedFile sFoggyForestPaletteFile = { NULL, sFoggyForestPalette };
static const OpenedFile sFoggyForestAnimFile = { NULL, sFoggyForestAnim };
static const OpenedFile sForestPathPaletteFile = { NULL, sForestPathPalette };
static const OpenedFile sForestPathAnimFile = { NULL, sForestPathAnim };
static const OpenedFile sSteamCavePaletteFile = { NULL, sSteamCavePalette };
static const OpenedFile sSteamCaveAnimFile = { NULL, sSteamCaveAnim };
static const OpenedFile sSteamCavePeakPaletteFile = { NULL, sSteamCavePeakPalette };
static const OpenedFile sSteamCavePeakAnimFile = { NULL, sSteamCavePeakAnim };
static const OpenedFile sAmpPlainsPaletteFile = { NULL, sAmpPlainsPalette };
static const OpenedFile sAmpPlainsAnimFile = { NULL, sAmpPlainsAnim };
static const OpenedFile sFarAmpPlainsPaletteFile = { NULL, sFarAmpPlainsPalette };
static const OpenedFile sFarAmpPlainsAnimFile = { NULL, sFarAmpPlainsAnim };
static const OpenedFile sAmpClearingPaletteFile = { NULL, sAmpClearingPalette };
static const OpenedFile sAmpClearingAnimFile = { NULL, sAmpClearingAnim };
static const OpenedFile sNorthernDesertPaletteFile = { NULL, sNorthernDesertPalette };
static const OpenedFile sNorthernDesertAnimFile = { NULL, sNorthernDesertAnim };
static const OpenedFile sNorthernDesertDeepPaletteFile = { NULL, sNorthernDesertDeepPalette };
static const OpenedFile sNorthernDesertDeepAnimFile = { NULL, sNorthernDesertDeepAnim };
static const OpenedFile sQuicksandCavePaletteFile = { NULL, sQuicksandCavePalette };
static const OpenedFile sQuicksandCaveAnimFile = { NULL, sQuicksandCaveAnim };
static const OpenedFile sQuicksandPitPaletteFile = { NULL, sQuicksandPitPalette };
static const OpenedFile sQuicksandPitAnimFile = { NULL, sQuicksandPitAnim };
static const OpenedFile sUndergroundLakePaletteFile = { NULL, sUndergroundLakePalette };
static const OpenedFile sUndergroundLakeAnimFile = { NULL, sUndergroundLakeAnim };
static const OpenedFile sCrystalCavePaletteFile = { NULL, sCrystalCavePalette };
static const OpenedFile sCrystalCaveAnimFile = { NULL, sCrystalCaveAnim };
static const OpenedFile sCrystalCaveDeepPaletteFile = { NULL, sCrystalCaveDeepPalette };
static const OpenedFile sCrystalCaveDeepAnimFile = { NULL, sCrystalCaveDeepAnim };
static const OpenedFile sCrystalCrossingPaletteFile = { NULL, sCrystalCrossingPalette };
static const OpenedFile sCrystalCrossingAnimFile = { NULL, sCrystalCrossingAnim };
static const OpenedFile sCrystalLakePaletteFile = { NULL, sCrystalLakePalette };
static const OpenedFile sCrystalLakeAnimFile = { NULL, sCrystalLakeAnim };
static const OpenedFile sChasmCavePaletteFile = { NULL, sChasmCavePalette };
static const OpenedFile sChasmCaveAnimFile = { NULL, sChasmCaveAnim };
static const OpenedFile sChasmCaveDeepPaletteFile = { NULL, sChasmCaveDeepPalette };
static const OpenedFile sChasmCaveDeepAnimFile = { NULL, sChasmCaveDeepAnim };
static const OpenedFile sDarkHillPaletteFile = { NULL, sDarkHillPalette };
static const OpenedFile sDarkHillAnimFile = { NULL, sDarkHillAnim };
static const OpenedFile sDarkHillDeepPaletteFile = { NULL, sDarkHillDeepPalette };
static const OpenedFile sDarkHillDeepAnimFile = { NULL, sDarkHillDeepAnim };
static const OpenedFile sSealedRuinPaletteFile = { NULL, sSealedRuinPalette };
static const OpenedFile sSealedRuinAnimFile = { NULL, sSealedRuinAnim };
static const OpenedFile sSealedRuinPitPaletteFile = { NULL, sSealedRuinPitPalette };
static const OpenedFile sSealedRuinPitAnimFile = { NULL, sSealedRuinPitAnim };
static const OpenedFile sBrineCavePaletteFile = { NULL, sBrineCavePalette };
static const OpenedFile sBrineCaveAnimFile = { NULL, sBrineCaveAnim };
static const OpenedFile sBrineCaveDeepPaletteFile = { NULL, sBrineCaveDeepPalette };
static const OpenedFile sBrineCaveDeepAnimFile = { NULL, sBrineCaveDeepAnim };
static const OpenedFile sBrineSeaCavePaletteFile = { NULL, sBrineSeaCavePalette };
static const OpenedFile sBrineSeaCaveAnimFile = { NULL, sBrineSeaCaveAnim };
static const OpenedFile sLowerBrineTsPaletteFile = { NULL, sLowerBrineTsPalette };
static const OpenedFile sLowerBrineTsAnimFile = { NULL, sLowerBrineTsAnim };
static const OpenedFile sHiddenLandPaletteFile = { NULL, sHiddenLandPalette };
static const OpenedFile sHiddenLandAnimFile = { NULL, sHiddenLandAnim };
static const OpenedFile sTemporalTowerPaletteFile = { NULL, sTemporalTowerPalette };
static const OpenedFile sTemporalTowerAnimFile = { NULL, sTemporalTowerAnim };
static const OpenedFile sTemporalSummitPaletteFile = { NULL, sTemporalSummitPalette };
static const OpenedFile sTemporalSummitAnimFile = { NULL, sTemporalSummitAnim };
static const OpenedFile sBrinePitBgPaletteFile = { NULL, sBrinePitBgPalette };
static const OpenedFile sBrinePitBgAnimFile = { NULL, sBrinePitBgAnim };
static const OpenedFile sDuskForestPaletteFile = { NULL, sDuskForestPalette };
static const OpenedFile sDuskForestAnimFile = { NULL, sDuskForestAnim };
static const OpenedFile sDuskForestDeepPaletteFile = { NULL, sDuskForestDeepPalette };
static const OpenedFile sDuskForestDeepAnimFile = { NULL, sDuskForestDeepAnim };
static const OpenedFile sDeepDuskForestPaletteFile = { NULL, sDeepDuskForestPalette };
static const OpenedFile sDeepDuskForestAnimFile = { NULL, sDeepDuskForestAnim };
static const OpenedFile sDeepDuskForestDeepPaletteFile = { NULL, sDeepDuskForestDeepPalette };
static const OpenedFile sDeepDuskForestDeepAnimFile = { NULL, sDeepDuskForestDeepAnim };

#define DOJO_FILES(prefix) \
    static const OpenedFile prefix##PaletteFile = { NULL, prefix##Palette }; \
    static const OpenedFile prefix##AnimFile = { NULL, prefix##Anim }
DOJO_FILES(sDojoNormalFly);
DOJO_FILES(sDojoDarkFire);
DOJO_FILES(sDojoRockWater);
DOJO_FILES(sDojoGrass);
DOJO_FILES(sDojoElecSteel);
DOJO_FILES(sDojoIceGround);
DOJO_FILES(sDojoFightPsych);
DOJO_FILES(sDojoPoisonBug);
DOJO_FILES(sDojoDragon);
DOJO_FILES(sDojoGhost);
DOJO_FILES(sDojoExplorer);
DOJO_FILES(sDojoFinal);
#undef DOJO_FILES

#define LOAD_DOJO(prefix) do { \
    CpuCopy((void *)0x06008000, prefix##Tiles, sizeof(prefix##Tiles)); \
    CpuCopy(cel, prefix##Chunks, sizeof(prefix##Chunks)); \
    CpuCopy(cex, prefix##Cex, sizeof(prefix##Cex)); \
    *paletteFile = (OpenedFile *)&prefix##PaletteFile; \
    *animFile = (OpenedFile *)&prefix##AnimFile; \
    return; \
} while (0)

bool8 SkyStory_IsSkyTilesetFile(const OpenedFile *file)
{
    return file == &sPaletteFile || file == &sAnimFile
        || file == &sPitPaletteFile || file == &sPitAnimFile
        || file == &sDrenchedBluffPaletteFile || file == &sDrenchedBluffAnimFile
        || file == &sMtBristlePaletteFile || file == &sMtBristleAnimFile
        || file == &sMtBristlePeakPaletteFile || file == &sMtBristlePeakAnimFile
        || file == &sWaterfallCavePaletteFile || file == &sWaterfallCaveAnimFile
        || file == &sAppleWoodsPaletteFile || file == &sAppleWoodsAnimFile
        || file == &sCraggyCoastPaletteFile || file == &sCraggyCoastAnimFile
        || file == &sSidePathPaletteFile || file == &sSidePathAnimFile
        || file == &sMtHornPaletteFile || file == &sMtHornAnimFile
        || file == &sRockPathPaletteFile || file == &sRockPathAnimFile
        || file == &sFoggyForestPaletteFile || file == &sFoggyForestAnimFile
        || file == &sForestPathPaletteFile || file == &sForestPathAnimFile
        || file == &sSteamCavePaletteFile || file == &sSteamCaveAnimFile
        || file == &sSteamCavePeakPaletteFile || file == &sSteamCavePeakAnimFile
        || file == &sAmpPlainsPaletteFile || file == &sAmpPlainsAnimFile
        || file == &sFarAmpPlainsPaletteFile || file == &sFarAmpPlainsAnimFile
        || file == &sAmpClearingPaletteFile || file == &sAmpClearingAnimFile
        || file == &sNorthernDesertPaletteFile || file == &sNorthernDesertAnimFile
        || file == &sNorthernDesertDeepPaletteFile || file == &sNorthernDesertDeepAnimFile
        || file == &sQuicksandCavePaletteFile || file == &sQuicksandCaveAnimFile
        || file == &sQuicksandPitPaletteFile || file == &sQuicksandPitAnimFile
        || file == &sUndergroundLakePaletteFile || file == &sUndergroundLakeAnimFile
        || file == &sCrystalCavePaletteFile || file == &sCrystalCaveAnimFile
        || file == &sCrystalCaveDeepPaletteFile || file == &sCrystalCaveDeepAnimFile
        || file == &sCrystalCrossingPaletteFile || file == &sCrystalCrossingAnimFile
        || file == &sCrystalLakePaletteFile || file == &sCrystalLakeAnimFile
        || file == &sChasmCavePaletteFile || file == &sChasmCaveAnimFile
        || file == &sChasmCaveDeepPaletteFile || file == &sChasmCaveDeepAnimFile
        || file == &sDarkHillPaletteFile || file == &sDarkHillAnimFile
        || file == &sDarkHillDeepPaletteFile || file == &sDarkHillDeepAnimFile
        || file == &sSealedRuinPaletteFile || file == &sSealedRuinAnimFile
        || file == &sSealedRuinPitPaletteFile || file == &sSealedRuinPitAnimFile
        || file == &sBrineCavePaletteFile || file == &sBrineCaveAnimFile
        || file == &sBrineCaveDeepPaletteFile || file == &sBrineCaveDeepAnimFile
        || file == &sBrineSeaCavePaletteFile || file == &sBrineSeaCaveAnimFile
        || file == &sLowerBrineTsPaletteFile || file == &sLowerBrineTsAnimFile
        || file == &sHiddenLandPaletteFile || file == &sHiddenLandAnimFile
        || file == &sTemporalTowerPaletteFile || file == &sTemporalTowerAnimFile
        || file == &sTemporalSummitPaletteFile || file == &sTemporalSummitAnimFile
        || file == &sBrinePitBgPaletteFile || file == &sBrinePitBgAnimFile
        || file == &sDuskForestPaletteFile || file == &sDuskForestAnimFile
        || file == &sDuskForestDeepPaletteFile || file == &sDuskForestDeepAnimFile
        || file == &sDeepDuskForestPaletteFile || file == &sDeepDuskForestAnimFile
        || file == &sDeepDuskForestDeepPaletteFile || file == &sDeepDuskForestDeepAnimFile
        || file == &sDojoNormalFlyPaletteFile || file == &sDojoNormalFlyAnimFile
        || file == &sDojoDarkFirePaletteFile || file == &sDojoDarkFireAnimFile
        || file == &sDojoRockWaterPaletteFile || file == &sDojoRockWaterAnimFile
        || file == &sDojoGrassPaletteFile || file == &sDojoGrassAnimFile
        || file == &sDojoElecSteelPaletteFile || file == &sDojoElecSteelAnimFile
        || file == &sDojoIceGroundPaletteFile || file == &sDojoIceGroundAnimFile
        || file == &sDojoFightPsychPaletteFile || file == &sDojoFightPsychAnimFile
        || file == &sDojoPoisonBugPaletteFile || file == &sDojoPoisonBugAnimFile
        || file == &sDojoDragonPaletteFile || file == &sDojoDragonAnimFile
        || file == &sDojoGhostPaletteFile || file == &sDojoGhostAnimFile
        || file == &sDojoExplorerPaletteFile || file == &sDojoExplorerAnimFile
        || file == &sDojoFinalPaletteFile || file == &sDojoFinalAnimFile;
}

static void LoadBeachCaveFloorTiles(void *tiles, void *cel, u8 *cex, OpenedFile **paletteFile, OpenedFile **animFile)
{
    CpuCopy(tiles, sBeachCaveTiles, sizeof(sBeachCaveTiles));
    CpuCopy(cel, sBeachCaveChunks, sizeof(sBeachCaveChunks));
    CpuCopy(cex, sBeachCaveCex, sizeof(sBeachCaveCex));
    *paletteFile = (OpenedFile *)&sPaletteFile;
    *animFile = (OpenedFile *)&sAnimFile;
}

/* Fills the same destinations LoadDungeonTilesetAssets does. */
void SkyStory_LoadDungeonTileset(OpenedFile **paletteFile, OpenedFile **animFile, u16 (*cel)[9], u8 *cex)
{
    switch (SkyStory_GetDungeonEosTileset(gDungeon->unk644.dungeonLocation.id)) {
        case SKY_EOS_DOJO_NORMAL_FLY_TILESET: LOAD_DOJO(sDojoNormalFly); break;
        case SKY_EOS_DOJO_DARK_FIRE_TILESET: LOAD_DOJO(sDojoDarkFire); break;
        case SKY_EOS_DOJO_ROCK_WATER_TILESET: LOAD_DOJO(sDojoRockWater); break;
        case SKY_EOS_DOJO_GRASS_TILESET: LOAD_DOJO(sDojoGrass); break;
        case SKY_EOS_DOJO_ELEC_STEEL_TILESET: LOAD_DOJO(sDojoElecSteel); break;
        case SKY_EOS_DOJO_ICE_GROUND_TILESET: LOAD_DOJO(sDojoIceGround); break;
        case SKY_EOS_DOJO_FIGHT_PSYCH_TILESET: LOAD_DOJO(sDojoFightPsych); break;
        case SKY_EOS_DOJO_POISON_BUG_TILESET: LOAD_DOJO(sDojoPoisonBug); break;
        case SKY_EOS_DOJO_DRAGON_TILESET: LOAD_DOJO(sDojoDragon); break;
        case SKY_EOS_DOJO_GHOST_TILESET: LOAD_DOJO(sDojoGhost); break;
        case SKY_EOS_DOJO_EXPLORER_TILESET: LOAD_DOJO(sDojoExplorer); break;
        case SKY_EOS_DOJO_FINAL_TILESET: LOAD_DOJO(sDojoFinal); break;
        default: break;
    }
    if (gDungeon->tileset == SKY_MT_BRISTLE_PEAK_TILESET) {
        /* Mt. Bristle Peak: EoS fixed-floor background dungeon_bg1 (533
         * tiles: the grid tiles move after them, as for the Pit). */
        CpuCopy((void *)0x06008000, sMtBristlePeakTiles, sizeof(sMtBristlePeakTiles));
        CpuCopy(cel, sMtBristlePeakChunks, sizeof(sMtBristlePeakChunks));
        CpuCopy(cex, sMtBristlePeakEmap, sizeof(sMtBristlePeakEmap));
        if (sizeof(sMtBristlePeakTiles) > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sizeof(sMtBristlePeakTiles) / 0x20);
        *paletteFile = (OpenedFile *)&sMtBristlePeakPaletteFile;
        *animFile = (OpenedFile *)&sMtBristlePeakAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_STEAM_CAVE_PEAK_TILESET) {
        /* Steam Cave Peak: EoS fixed-floor background dungeon_bg2 (926
         * tiles: the grid tiles move after them). */
        CpuCopy((void *)0x06008000, sSteamCavePeakTiles, sizeof(sSteamCavePeakTiles));
        CpuCopy(cel, sSteamCavePeakChunks, sizeof(sSteamCavePeakChunks));
        CpuCopy(cex, sSteamCavePeakEmap, sizeof(sSteamCavePeakEmap));
        if (sizeof(sSteamCavePeakTiles) > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sizeof(sSteamCavePeakTiles) / 0x20);
        *paletteFile = (OpenedFile *)&sSteamCavePeakPaletteFile;
        *animFile = (OpenedFile *)&sSteamCavePeakAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_UNDERGROUND_LAKE_TILESET) {
        /* Underground Lake: EoS fixed-floor background dungeon_bg4 (the grid
         * tiles move after its tiles when they pass 512). */
        CpuCopy((void *)0x06008000, sUndergroundLakeTiles, sizeof(sUndergroundLakeTiles));
        CpuCopy(cel, sUndergroundLakeChunks, sizeof(sUndergroundLakeChunks));
        CpuCopy(cex, sUndergroundLakeEmap, sizeof(sUndergroundLakeEmap));
        if (sizeof(sUndergroundLakeTiles) > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sizeof(sUndergroundLakeTiles) / 0x20);
        *paletteFile = (OpenedFile *)&sUndergroundLakePaletteFile;
        *animFile = (OpenedFile *)&sUndergroundLakeAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRYSTAL_LAKE_TILESET) {
        /* Crystal Lake: EoS fixed-floor background dungeon_bg5 (the grid
         * tiles move after its tiles when they pass 512). */
        CpuCopy((void *)0x06008000, sCrystalLakeTiles, sizeof(sCrystalLakeTiles));
        CpuCopy(cel, sCrystalLakeChunks, sizeof(sCrystalLakeChunks));
        CpuCopy(cex, sCrystalLakeEmap, sizeof(sCrystalLakeEmap));
        if (sizeof(sCrystalLakeTiles) > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sizeof(sCrystalLakeTiles) / 0x20);
        *paletteFile = (OpenedFile *)&sCrystalLakePaletteFile;
        *animFile = (OpenedFile *)&sCrystalLakeAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_AMP_CLEARING_TILESET) {
        /* Amp Clearing: EoS fixed-floor background dungeon_bg3 (its top-left
         * 24x24 chunks; the grid tiles move after them). */
        CpuCopy((void *)0x06008000, sAmpClearingTiles, sizeof(sAmpClearingTiles));
        CpuCopy(cel, sAmpClearingChunks, sizeof(sAmpClearingChunks));
        CpuCopy(cex, sAmpClearingEmap, sizeof(sAmpClearingEmap));
        if (sizeof(sAmpClearingTiles) > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sizeof(sAmpClearingTiles) / 0x20);
        *paletteFile = (OpenedFile *)&sAmpClearingPaletteFile;
        *animFile = (OpenedFile *)&sAmpClearingAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BRINE_PIT_TILESET) {
        /* Brine Cave Pit: EoS fixed-floor background dungeon_bg7. Before the
         * Beach Cave Pit's >= test, which would take its id. */
        CpuCopy((void *)0x06008000, sBrinePitBgTiles, sizeof(sBrinePitBgTiles));
        CpuCopy(cel, sBrinePitBgChunks, sizeof(sBrinePitBgChunks));
        CpuCopy(cex, sBrinePitBgEmap, sizeof(sBrinePitBgEmap));
        if (sizeof(sBrinePitBgTiles) > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sizeof(sBrinePitBgTiles) / 0x20);
        *paletteFile = (OpenedFile *)&sBrinePitBgPaletteFile;
        *animFile = (OpenedFile *)&sBrinePitBgAnimFile;
        return;
    }
    if (gDungeon->tileset >= SKY_BEACH_CAVE_PIT_TILESET) {
        /* Beach Cave Pit: EoS fixed-floor background (dungeon_bg0) as a
         * pre-drawn 24x24 map, like Red's boss backgrounds. */
        CpuCopy((void *)0x06008000, sBeachCavePitTiles, sizeof(sBeachCavePitTiles));
        CpuCopy(cel, sBeachCavePitChunks, sizeof(sBeachCavePitChunks));
        CpuCopy(cex, sBeachCavePitEmap, sizeof(sBeachCavePitEmap));
        if (sizeof(sBeachCavePitTiles) > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sizeof(sBeachCavePitTiles) / 0x20);
        *paletteFile = (OpenedFile *)&sPitPaletteFile;
        *animFile = (OpenedFile *)&sPitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DRENCHED_BLUFF_TILESET) {
        /* Drenched Bluff: EoS dungeon.bin #2 (478 tiles; water colours
         * animated in palettes 10-11 like Beach Cave's). */
        CpuCopy((void *)0x06008000, sDrenchedBluffTiles, sizeof(sDrenchedBluffTiles));
        CpuCopy(cel, sDrenchedBluffChunks, sizeof(sDrenchedBluffChunks));
        CpuCopy(cex, sDrenchedBluffCex, sizeof(sDrenchedBluffCex));
        *paletteFile = (OpenedFile *)&sDrenchedBluffPaletteFile;
        *animFile = (OpenedFile *)&sDrenchedBluffAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_MT_BRISTLE_TILESET) {
        /* Mt. Bristle: EoS dungeon.bin #3 (381 tiles). */
        CpuCopy((void *)0x06008000, sMtBristleTiles, sizeof(sMtBristleTiles));
        CpuCopy(cel, sMtBristleChunks, sizeof(sMtBristleChunks));
        CpuCopy(cex, sMtBristleCex, sizeof(sMtBristleCex));
        *paletteFile = (OpenedFile *)&sMtBristlePaletteFile;
        *animFile = (OpenedFile *)&sMtBristleAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_WATERFALL_CAVE_TILESET) {
        /* Waterfall Cave: EoS dungeon.bin #4 (377 tiles). */
        CpuCopy((void *)0x06008000, sWaterfallCaveTiles, sizeof(sWaterfallCaveTiles));
        CpuCopy(cel, sWaterfallCaveChunks, sizeof(sWaterfallCaveChunks));
        CpuCopy(cex, sWaterfallCaveCex, sizeof(sWaterfallCaveCex));
        *paletteFile = (OpenedFile *)&sWaterfallCavePaletteFile;
        *animFile = (OpenedFile *)&sWaterfallCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_APPLE_WOODS_TILESET) {
        /* Apple Woods: EoS dungeon.bin #5 (466 tiles). */
        CpuCopy((void *)0x06008000, sAppleWoodsTiles, sizeof(sAppleWoodsTiles));
        CpuCopy(cel, sAppleWoodsChunks, sizeof(sAppleWoodsChunks));
        CpuCopy(cex, sAppleWoodsCex, sizeof(sAppleWoodsCex));
        *paletteFile = (OpenedFile *)&sAppleWoodsPaletteFile;
        *animFile = (OpenedFile *)&sAppleWoodsAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRAGGY_COAST_TILESET) {
        /* Craggy Coast: EoS dungeon.bin #6. */
        CpuCopy((void *)0x06008000, sCraggyCoastTiles, sizeof(sCraggyCoastTiles));
        CpuCopy(cel, sCraggyCoastChunks, sizeof(sCraggyCoastChunks));
        CpuCopy(cex, sCraggyCoastCex, sizeof(sCraggyCoastCex));
        *paletteFile = (OpenedFile *)&sCraggyCoastPaletteFile;
        *animFile = (OpenedFile *)&sCraggyCoastAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_SIDE_PATH_TILESET) {
        /* Side Path: EoS dungeon.bin #7. */
        CpuCopy((void *)0x06008000, sSidePathTiles, sizeof(sSidePathTiles));
        CpuCopy(cel, sSidePathChunks, sizeof(sSidePathChunks));
        CpuCopy(cex, sSidePathCex, sizeof(sSidePathCex));
        *paletteFile = (OpenedFile *)&sSidePathPaletteFile;
        *animFile = (OpenedFile *)&sSidePathAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_MT_HORN_TILESET) {
        /* Mt. Horn: EoS dungeon.bin #8. */
        CpuCopy((void *)0x06008000, sMtHornTiles, sizeof(sMtHornTiles));
        CpuCopy(cel, sMtHornChunks, sizeof(sMtHornChunks));
        CpuCopy(cex, sMtHornCex, sizeof(sMtHornCex));
        *paletteFile = (OpenedFile *)&sMtHornPaletteFile;
        *animFile = (OpenedFile *)&sMtHornAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_ROCK_PATH_TILESET) {
        /* Rock Path: EoS dungeon.bin #9. */
        CpuCopy((void *)0x06008000, sRockPathTiles, sizeof(sRockPathTiles));
        CpuCopy(cel, sRockPathChunks, sizeof(sRockPathChunks));
        CpuCopy(cex, sRockPathCex, sizeof(sRockPathCex));
        *paletteFile = (OpenedFile *)&sRockPathPaletteFile;
        *animFile = (OpenedFile *)&sRockPathAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_FOGGY_FOREST_TILESET) {
        /* Foggy Forest: EoS dungeon.bin #10. */
        CpuCopy((void *)0x06008000, sFoggyForestTiles, sizeof(sFoggyForestTiles));
        CpuCopy(cel, sFoggyForestChunks, sizeof(sFoggyForestChunks));
        CpuCopy(cex, sFoggyForestCex, sizeof(sFoggyForestCex));
        *paletteFile = (OpenedFile *)&sFoggyForestPaletteFile;
        *animFile = (OpenedFile *)&sFoggyForestAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_FOREST_PATH_TILESET) {
        /* Forest Path: EoS dungeon.bin #11. */
        CpuCopy((void *)0x06008000, sForestPathTiles, sizeof(sForestPathTiles));
        CpuCopy(cel, sForestPathChunks, sizeof(sForestPathChunks));
        CpuCopy(cex, sForestPathCex, sizeof(sForestPathCex));
        *paletteFile = (OpenedFile *)&sForestPathPaletteFile;
        *animFile = (OpenedFile *)&sForestPathAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_STEAM_CAVE_TILESET) {
        /* Steam Cave and Upper Steam Cave: EoS dungeon.bin #12. */
        CpuCopy((void *)0x06008000, sSteamCaveTiles, sizeof(sSteamCaveTiles));
        CpuCopy(cel, sSteamCaveChunks, sizeof(sSteamCaveChunks));
        CpuCopy(cex, sSteamCaveCex, sizeof(sSteamCaveCex));
        *paletteFile = (OpenedFile *)&sSteamCavePaletteFile;
        *animFile = (OpenedFile *)&sSteamCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_AMP_PLAINS_TILESET) {
        /* Amp Plains: EoS dungeon.bin #14. */
        CpuCopy((void *)0x06008000, sAmpPlainsTiles, sizeof(sAmpPlainsTiles));
        CpuCopy(cel, sAmpPlainsChunks, sizeof(sAmpPlainsChunks));
        CpuCopy(cex, sAmpPlainsCex, sizeof(sAmpPlainsCex));
        *paletteFile = (OpenedFile *)&sAmpPlainsPaletteFile;
        *animFile = (OpenedFile *)&sAmpPlainsAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_FAR_AMP_PLAINS_TILESET) {
        /* Far Amp Plains: EoS dungeon.bin #15. */
        CpuCopy((void *)0x06008000, sFarAmpPlainsTiles, sizeof(sFarAmpPlainsTiles));
        CpuCopy(cel, sFarAmpPlainsChunks, sizeof(sFarAmpPlainsChunks));
        CpuCopy(cex, sFarAmpPlainsCex, sizeof(sFarAmpPlainsCex));
        *paletteFile = (OpenedFile *)&sFarAmpPlainsPaletteFile;
        *animFile = (OpenedFile *)&sFarAmpPlainsAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_QUICKSAND_CAVE_TILESET) {
        /* Quicksand Cave: EoS dungeon.bin #19. */
        CpuCopy((void *)0x06008000, sQuicksandCaveTiles, sizeof(sQuicksandCaveTiles));
        CpuCopy(cel, sQuicksandCaveChunks, sizeof(sQuicksandCaveChunks));
        CpuCopy(cex, sQuicksandCaveCex, sizeof(sQuicksandCaveCex));
        *paletteFile = (OpenedFile *)&sQuicksandCavePaletteFile;
        *animFile = (OpenedFile *)&sQuicksandCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_QUICKSAND_PIT_TILESET) {
        /* Quicksand Pit: EoS dungeon.bin #20. */
        CpuCopy((void *)0x06008000, sQuicksandPitTiles, sizeof(sQuicksandPitTiles));
        CpuCopy(cel, sQuicksandPitChunks, sizeof(sQuicksandPitChunks));
        CpuCopy(cex, sQuicksandPitCex, sizeof(sQuicksandPitCex));
        *paletteFile = (OpenedFile *)&sQuicksandPitPaletteFile;
        *animFile = (OpenedFile *)&sQuicksandPitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRYSTAL_CAVE_TILESET) {
        /* Crystal Cave B1F-B5F: EoS dungeon.bin #22. */
        CpuCopy((void *)0x06008000, sCrystalCaveTiles, sizeof(sCrystalCaveTiles));
        CpuCopy(cel, sCrystalCaveChunks, sizeof(sCrystalCaveChunks));
        CpuCopy(cex, sCrystalCaveCex, sizeof(sCrystalCaveCex));
        *paletteFile = (OpenedFile *)&sCrystalCavePaletteFile;
        *animFile = (OpenedFile *)&sCrystalCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRYSTAL_CAVE_DEEP_TILESET) {
        /* Crystal Cave B6F-B11F: EoS dungeon.bin #23. */
        CpuCopy((void *)0x06008000, sCrystalCaveDeepTiles, sizeof(sCrystalCaveDeepTiles));
        CpuCopy(cel, sCrystalCaveDeepChunks, sizeof(sCrystalCaveDeepChunks));
        CpuCopy(cex, sCrystalCaveDeepCex, sizeof(sCrystalCaveDeepCex));
        *paletteFile = (OpenedFile *)&sCrystalCaveDeepPaletteFile;
        *animFile = (OpenedFile *)&sCrystalCaveDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRYSTAL_CROSSING_TILESET) {
        /* Crystal Crossing: EoS dungeon.bin #24. */
        CpuCopy((void *)0x06008000, sCrystalCrossingTiles, sizeof(sCrystalCrossingTiles));
        CpuCopy(cel, sCrystalCrossingChunks, sizeof(sCrystalCrossingChunks));
        CpuCopy(cex, sCrystalCrossingCex, sizeof(sCrystalCrossingCex));
        *paletteFile = (OpenedFile *)&sCrystalCrossingPaletteFile;
        *animFile = (OpenedFile *)&sCrystalCrossingAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CHASM_CAVE_TILESET) {
        /* Chasm Cave 1F-4F: EoS dungeon.bin #26. */
        CpuCopy((void *)0x06008000, sChasmCaveTiles, sizeof(sChasmCaveTiles));
        CpuCopy(cel, sChasmCaveChunks, sizeof(sChasmCaveChunks));
        CpuCopy(cex, sChasmCaveCex, sizeof(sChasmCaveCex));
        *paletteFile = (OpenedFile *)&sChasmCavePaletteFile;
        *animFile = (OpenedFile *)&sChasmCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CHASM_CAVE_DEEP_TILESET) {
        /* Chasm Cave 5F-8F: EoS dungeon.bin #27. */
        CpuCopy((void *)0x06008000, sChasmCaveDeepTiles, sizeof(sChasmCaveDeepTiles));
        CpuCopy(cel, sChasmCaveDeepChunks, sizeof(sChasmCaveDeepChunks));
        CpuCopy(cex, sChasmCaveDeepCex, sizeof(sChasmCaveDeepCex));
        *paletteFile = (OpenedFile *)&sChasmCaveDeepPaletteFile;
        *animFile = (OpenedFile *)&sChasmCaveDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DARK_HILL_TILESET) {
        /* Dark Hill 1F-6F: EoS dungeon.bin #28. */
        CpuCopy((void *)0x06008000, sDarkHillTiles, sizeof(sDarkHillTiles));
        CpuCopy(cel, sDarkHillChunks, sizeof(sDarkHillChunks));
        CpuCopy(cex, sDarkHillCex, sizeof(sDarkHillCex));
        *paletteFile = (OpenedFile *)&sDarkHillPaletteFile;
        *animFile = (OpenedFile *)&sDarkHillAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DARK_HILL_DEEP_TILESET) {
        /* Dark Hill 7F-15F: EoS dungeon.bin #29. */
        CpuCopy((void *)0x06008000, sDarkHillDeepTiles, sizeof(sDarkHillDeepTiles));
        CpuCopy(cel, sDarkHillDeepChunks, sizeof(sDarkHillDeepChunks));
        CpuCopy(cex, sDarkHillDeepCex, sizeof(sDarkHillDeepCex));
        *paletteFile = (OpenedFile *)&sDarkHillDeepPaletteFile;
        *animFile = (OpenedFile *)&sDarkHillDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_SEALED_RUIN_TILESET) {
        /* Sealed Ruin: EoS dungeon.bin #30. */
        CpuCopy((void *)0x06008000, sSealedRuinTiles, sizeof(sSealedRuinTiles));
        CpuCopy(cel, sSealedRuinChunks, sizeof(sSealedRuinChunks));
        CpuCopy(cex, sSealedRuinCex, sizeof(sSealedRuinCex));
        *paletteFile = (OpenedFile *)&sSealedRuinPaletteFile;
        *animFile = (OpenedFile *)&sSealedRuinAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_SEALED_RUIN_PIT_TILESET) {
        /* Sealed Ruin Pit: EoS dungeon.bin #31. */
        CpuCopy((void *)0x06008000, sSealedRuinPitTiles, sizeof(sSealedRuinPitTiles));
        CpuCopy(cel, sSealedRuinPitChunks, sizeof(sSealedRuinPitChunks));
        CpuCopy(cex, sSealedRuinPitCex, sizeof(sSealedRuinPitCex));
        *paletteFile = (OpenedFile *)&sSealedRuinPitPaletteFile;
        *animFile = (OpenedFile *)&sSealedRuinPitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BRINE_SEA_CAVE_TILESET) {
        /* Brine Cave: EoS dungeon.bin #39. */
        CpuCopy((void *)0x06008000, sBrineSeaCaveTiles, sizeof(sBrineSeaCaveTiles));
        CpuCopy(cel, sBrineSeaCaveChunks, sizeof(sBrineSeaCaveChunks));
        CpuCopy(cex, sBrineSeaCaveCex, sizeof(sBrineSeaCaveCex));
        *paletteFile = (OpenedFile *)&sBrineSeaCavePaletteFile;
        *animFile = (OpenedFile *)&sBrineSeaCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_LOWER_BRINE_TILESET) {
        /* Lower Brine Cave: EoS dungeon.bin #40. */
        CpuCopy((void *)0x06008000, sLowerBrineTsTiles, sizeof(sLowerBrineTsTiles));
        CpuCopy(cel, sLowerBrineTsChunks, sizeof(sLowerBrineTsChunks));
        CpuCopy(cex, sLowerBrineTsCex, sizeof(sLowerBrineTsCex));
        *paletteFile = (OpenedFile *)&sLowerBrineTsPaletteFile;
        *animFile = (OpenedFile *)&sLowerBrineTsAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_HIDDEN_LAND_TILESET) {
        /* The Hidden Land: EoS dungeon.bin #42. */
        CpuCopy((void *)0x06008000, sHiddenLandTiles, sizeof(sHiddenLandTiles));
        CpuCopy(cel, sHiddenLandChunks, sizeof(sHiddenLandChunks));
        CpuCopy(cex, sHiddenLandCex, sizeof(sHiddenLandCex));
        *paletteFile = (OpenedFile *)&sHiddenLandPaletteFile;
        *animFile = (OpenedFile *)&sHiddenLandAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_TEMPORAL_TOWER_TILESET) {
        /* The Temporal Tower: EoS dungeon.bin #43. */
        CpuCopy((void *)0x06008000, sTemporalTowerTiles, sizeof(sTemporalTowerTiles));
        CpuCopy(cel, sTemporalTowerChunks, sizeof(sTemporalTowerChunks));
        CpuCopy(cex, sTemporalTowerCex, sizeof(sTemporalTowerCex));
        *paletteFile = (OpenedFile *)&sTemporalTowerPaletteFile;
        *animFile = (OpenedFile *)&sTemporalTowerAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_TEMPORAL_SUMMIT_TILESET) {
        /* EoS 40's floor: fixed-floor background dungeon_bg8 (the grid
         * tiles move after them, as for the Pit). */
        CpuCopy((void *)0x06008000, sTemporalSummitTiles, sizeof(sTemporalSummitTiles));
        CpuCopy(cel, sTemporalSummitChunks, sizeof(sTemporalSummitChunks));
        CpuCopy(cex, sTemporalSummitEmap, sizeof(sTemporalSummitEmap));
        if (sizeof(sTemporalSummitTiles) > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sizeof(sTemporalSummitTiles) / 0x20);
        *paletteFile = (OpenedFile *)&sTemporalSummitPaletteFile;
        *animFile = (OpenedFile *)&sTemporalSummitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BRINE_CAVE_TILESET) {
        /* Brine Cave B1F-B8F: EoS dungeon.bin #37. */
        CpuCopy((void *)0x06008000, sBrineCaveTiles, sizeof(sBrineCaveTiles));
        CpuCopy(cel, sBrineCaveChunks, sizeof(sBrineCaveChunks));
        CpuCopy(cex, sBrineCaveCex, sizeof(sBrineCaveCex));
        *paletteFile = (OpenedFile *)&sBrineCavePaletteFile;
        *animFile = (OpenedFile *)&sBrineCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BRINE_CAVE_DEEP_TILESET) {
        /* Brine Cave B9F-B20F: EoS dungeon.bin #38. */
        CpuCopy((void *)0x06008000, sBrineCaveDeepTiles, sizeof(sBrineCaveDeepTiles));
        CpuCopy(cel, sBrineCaveDeepChunks, sizeof(sBrineCaveDeepChunks));
        CpuCopy(cex, sBrineCaveDeepCex, sizeof(sBrineCaveDeepCex));
        *paletteFile = (OpenedFile *)&sBrineCaveDeepPaletteFile;
        *animFile = (OpenedFile *)&sBrineCaveDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DUSK_FOREST_TILESET) {
        /* Dusk Forest 1F-4F: EoS dungeon.bin #33. */
        CpuCopy((void *)0x06008000, sDuskForestTiles, sizeof(sDuskForestTiles));
        CpuCopy(cel, sDuskForestChunks, sizeof(sDuskForestChunks));
        CpuCopy(cex, sDuskForestCex, sizeof(sDuskForestCex));
        *paletteFile = (OpenedFile *)&sDuskForestPaletteFile;
        *animFile = (OpenedFile *)&sDuskForestAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DUSK_FOREST_DEEP_TILESET) {
        /* Dusk Forest 5F-8F: EoS dungeon.bin #34. */
        CpuCopy((void *)0x06008000, sDuskForestDeepTiles, sizeof(sDuskForestDeepTiles));
        CpuCopy(cel, sDuskForestDeepChunks, sizeof(sDuskForestDeepChunks));
        CpuCopy(cex, sDuskForestDeepCex, sizeof(sDuskForestDeepCex));
        *paletteFile = (OpenedFile *)&sDuskForestDeepPaletteFile;
        *animFile = (OpenedFile *)&sDuskForestDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DEEP_DUSK_FOREST_TILESET) {
        /* Deep Dusk Forest 1F-6F: EoS dungeon.bin #35. */
        CpuCopy((void *)0x06008000, sDeepDuskForestTiles, sizeof(sDeepDuskForestTiles));
        CpuCopy(cel, sDeepDuskForestChunks, sizeof(sDeepDuskForestChunks));
        CpuCopy(cex, sDeepDuskForestCex, sizeof(sDeepDuskForestCex));
        *paletteFile = (OpenedFile *)&sDeepDuskForestPaletteFile;
        *animFile = (OpenedFile *)&sDeepDuskForestAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DEEP_DUSK_FOREST_DEEP_TILESET) {
        /* Deep Dusk Forest 7F-12F: EoS dungeon.bin #36. */
        CpuCopy((void *)0x06008000, sDeepDuskForestDeepTiles, sizeof(sDeepDuskForestDeepTiles));
        CpuCopy(cel, sDeepDuskForestDeepChunks, sizeof(sDeepDuskForestDeepChunks));
        CpuCopy(cex, sDeepDuskForestDeepCex, sizeof(sDeepDuskForestDeepCex));
        *paletteFile = (OpenedFile *)&sDeepDuskForestDeepPaletteFile;
        *animFile = (OpenedFile *)&sDeepDuskForestDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_NORTHERN_DESERT_TILESET) {
        /* Northern Desert 1F-7F: EoS dungeon.bin #17. */
        CpuCopy((void *)0x06008000, sNorthernDesertTiles, sizeof(sNorthernDesertTiles));
        CpuCopy(cel, sNorthernDesertChunks, sizeof(sNorthernDesertChunks));
        CpuCopy(cex, sNorthernDesertCex, sizeof(sNorthernDesertCex));
        *paletteFile = (OpenedFile *)&sNorthernDesertPaletteFile;
        *animFile = (OpenedFile *)&sNorthernDesertAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_NORTHERN_DESERT_DEEP_TILESET) {
        /* Northern Desert 8F-15F: EoS dungeon.bin #18. */
        CpuCopy((void *)0x06008000, sNorthernDesertDeepTiles, sizeof(sNorthernDesertDeepTiles));
        CpuCopy(cel, sNorthernDesertDeepChunks, sizeof(sNorthernDesertDeepChunks));
        CpuCopy(cex, sNorthernDesertDeepCex, sizeof(sNorthernDesertDeepCex));
        *paletteFile = (OpenedFile *)&sNorthernDesertDeepPaletteFile;
        *animFile = (OpenedFile *)&sNorthernDesertDeepAnimFile;
        return;
    }
    LoadBeachCaveFloorTiles((void *)0x06008000, cel, cex, paletteFile, animFile);
}

/* Pre-drawn backgrounds are 24x24 tiles; Mt. Bristle Peak's room (24x22 at
 * (5,5)) reaches x 28 and y 26. EoS's background repeats its edge there
 * (every 3 columns from x 17, every 2 rows): the chunk for such a tile. */
u8 SkyStory_BackgroundChunk(const u8 *emap, s32 x, s32 y)
{
    if (gDungeon->tileset == SKY_MT_BRISTLE_PEAK_TILESET || gDungeon->tileset == SKY_STEAM_CAVE_PEAK_TILESET
        || gDungeon->tileset == SKY_UNDERGROUND_LAKE_TILESET || gDungeon->tileset == SKY_CRYSTAL_LAKE_TILESET
        || gDungeon->tileset == SKY_TEMPORAL_SUMMIT_TILESET
        || gDungeon->tileset == SKY_BRINE_PIT_TILESET) {
        if (x > 23)
            x = 21 + (x - 21) % 3;
        if (y > 23)
            y = 22 + (y - 22) % 2;
    }
    if (x > 23 || y > 23)
        return 0;
    return emap[y * 24 + x];
}

/* sub_80ADD9C (dungeon-type ground maps): tiles, chunks (0x1194 bytes) and
 * the autotile table (0x930 bytes) of the Beach Cave floors. */
void SkyStory_LoadGroundDungeonTileset(OpenedFile **paletteFile, OpenedFile **animFile, void *tiles, void *cel, u8 *cex)
{
    LoadBeachCaveFloorTiles(tiles, cel, cex, paletteFile, animFile);
}

#endif /* SKY_STORY */
