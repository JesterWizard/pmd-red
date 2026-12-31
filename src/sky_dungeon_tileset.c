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
 *
 * The build LZ-packs the generated headers' tiles, chunks and autotile tables
 * (tools/lz_tilesets.py); they unpack as a floor loads.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "sky_story.h"
#include "cpu.h"
#include "structs/rgb.h"
#include "structs/str_dungeon.h"
#include "structs/str_file_system.h"

#include "lz_tilesets/sky_beach_cave_tileset.h"
#include "lz_tilesets/sky_beach_cave_pit_tileset.h"
#include "lz_tilesets/sky_drenched_bluff_tileset.h"
#include "lz_tilesets/sky_mt_bristle_tileset.h"
#include "lz_tilesets/sky_mt_bristle_peak_tileset.h"
#include "lz_tilesets/sky_waterfall_cave_tileset.h"
#include "lz_tilesets/sky_apple_woods_tileset.h"
#include "lz_tilesets/sky_craggy_coast_tileset.h"
#include "lz_tilesets/sky_side_path_tileset.h"
#include "lz_tilesets/sky_mt_horn_tileset.h"
#include "lz_tilesets/sky_rock_path_tileset.h"
#include "lz_tilesets/sky_foggy_forest_tileset.h"
#include "lz_tilesets/sky_forest_path_tileset.h"
#include "lz_tilesets/sky_steam_cave_tileset.h"
#include "lz_tilesets/sky_steam_cave_peak_tileset.h"
#include "lz_tilesets/sky_amp_plains_tileset.h"
#include "lz_tilesets/sky_far_amp_plains_tileset.h"
#include "lz_tilesets/sky_amp_clearing_tileset.h"
#include "lz_tilesets/sky_northern_desert_tileset.h"
#include "lz_tilesets/sky_northern_desert_deep_tileset.h"
#include "lz_tilesets/sky_quicksand_cave_tileset.h"
#include "lz_tilesets/sky_quicksand_pit_tileset.h"
#include "lz_tilesets/sky_underground_lake_tileset.h"
#include "lz_tilesets/sky_crystal_cave_tileset.h"
#include "lz_tilesets/sky_crystal_cave_deep_tileset.h"
#include "lz_tilesets/sky_crystal_crossing_tileset.h"
#include "lz_tilesets/sky_crystal_lake_tileset.h"
#include "lz_tilesets/sky_chasm_cave_tileset.h"
#include "lz_tilesets/sky_chasm_cave_deep_tileset.h"
#include "lz_tilesets/sky_dark_hill_tileset.h"
#include "lz_tilesets/sky_dark_hill_deep_tileset.h"
#include "lz_tilesets/sky_sealed_ruin_tileset.h"
#include "lz_tilesets/sky_sealed_ruin_pit_tileset.h"
#include "lz_tilesets/sky_brine_cave_tileset.h"
#include "lz_tilesets/sky_brine_cave_deep_tileset.h"
#include "lz_tilesets/sky_brine_sea_cave_tileset.h"
#include "lz_tilesets/sky_lower_brine_tileset.h"
#include "lz_tilesets/sky_brine_pit_tileset.h"
#include "lz_tilesets/sky_peak_station_tileset.h"
#include "lz_tilesets/sky_peak_summit_tileset.h"
#include "lz_tilesets/sky_peak_ts11_tileset.h"
#include "lz_tilesets/sky_peak_ts105_tileset.h"
#include "lz_tilesets/sky_peak_ts66_tileset.h"
#include "lz_tilesets/sky_peak_ts106_tileset.h"
#include "lz_tilesets/sky_peak_ts143_tileset.h"
#include "lz_tilesets/sky_peak_ts94_tileset.h"
#include "lz_tilesets/sky_peak_ts32_tileset.h"
#include "lz_tilesets/sky_peak_ts82_tileset.h"
#include "lz_tilesets/sky_sea_ts51_tileset.h"
#include "lz_tilesets/sky_sea_ts52_tileset.h"
#include "lz_tilesets/sky_aegis_ice_tileset.h"
#include "lz_tilesets/sky_aegis_rock_tileset.h"
#include "lz_tilesets/sky_aegis_steel_tileset.h"
#include "lz_tilesets/sky_regigigas_hall_tileset.h"
#include "lz_tilesets/sky_hidden_land_tileset.h"
#include "lz_tilesets/sky_temporal_tower_tileset.h"
#include "lz_tilesets/sky_temporal_summit_tileset.h"
#include "lz_tilesets/sky_temporal_main_tileset.h"
#include "lz_tilesets/sky_temporal_spire_tileset.h"
#include "lz_tilesets/sky_temporal_pinnacle_tileset.h"
#include "lz_tilesets/sky_mystifying_forest_tileset.h"
#include "lz_tilesets/sky_luminous_spring_tileset.h"
#include "lz_tilesets/sky_dusk_forest_tileset.h"
#include "lz_tilesets/sky_dusk_forest_deep_tileset.h"
#include "lz_tilesets/sky_deep_dusk_forest_tileset.h"
#include "lz_tilesets/sky_deep_dusk_forest_deep_tileset.h"
#include "lz_tilesets/sky_dojo_normal_fly_tileset.h"
#include "lz_tilesets/sky_dojo_dark_fire_tileset.h"
#include "lz_tilesets/sky_dojo_rock_water_tileset.h"
#include "lz_tilesets/sky_dojo_grass_tileset.h"
#include "lz_tilesets/sky_dojo_elec_steel_tileset.h"
#include "lz_tilesets/sky_dojo_ice_ground_tileset.h"
#include "lz_tilesets/sky_dojo_fight_psych_tileset.h"
#include "lz_tilesets/sky_dojo_poison_bug_tileset.h"
#include "lz_tilesets/sky_dojo_dragon_tileset.h"
#include "lz_tilesets/sky_dojo_ghost_tileset.h"
#include "lz_tilesets/sky_dojo_explorer_tileset.h"
#include "lz_tilesets/sky_dojo_final_tileset.h"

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
static const OpenedFile sTemporalMainPaletteFile = { NULL, sTemporalMainPalette };
static const OpenedFile sTemporalMainAnimFile = { NULL, sTemporalMainAnim };
static const OpenedFile sTemporalSpirePaletteFile = { NULL, sTemporalSpirePalette };
static const OpenedFile sTemporalSpireAnimFile = { NULL, sTemporalSpireAnim };
static const OpenedFile sTemporalPinnaclePaletteFile = { NULL, sTemporalPinnaclePalette };
static const OpenedFile sTemporalPinnacleAnimFile = { NULL, sTemporalPinnacleAnim };
static const OpenedFile sMystifyingForestPaletteFile = { NULL, sMystifyingForestPalette };
static const OpenedFile sMystifyingForestAnimFile = { NULL, sMystifyingForestAnim };
static const OpenedFile sLuminousSpringPaletteFile = { NULL, sLuminousSpringPalette };
static const OpenedFile sLuminousSpringAnimFile = { NULL, sLuminousSpringAnim };
static const OpenedFile sBrinePitBgPaletteFile = { NULL, sBrinePitBgPalette };
static const OpenedFile sBrinePitBgAnimFile = { NULL, sBrinePitBgAnim };
static const OpenedFile sPeakSummitPaletteFile = { NULL, sPeakSummitPalette };
static const OpenedFile sPeakSummitAnimFile = { NULL, sPeakSummitAnim };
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
DOJO_FILES(sPeakStation);
DOJO_FILES(sPeakTs11);
DOJO_FILES(sPeakTs105);
DOJO_FILES(sPeakTs66);
DOJO_FILES(sPeakTs106);
DOJO_FILES(sPeakTs143);
DOJO_FILES(sPeakTs94);
DOJO_FILES(sPeakTs32);
DOJO_FILES(sPeakTs82);
DOJO_FILES(sSeaTs51);
DOJO_FILES(sSeaTs52);
DOJO_FILES(sAegisIce);
DOJO_FILES(sAegisRock);
DOJO_FILES(sAegisSteel);
DOJO_FILES(sRegigigasHall);
#undef DOJO_FILES

#define LOAD_DOJO(prefix) do { \
    LZ77UnCompVram(prefix##Tiles##Lz, (void *)0x06008000); \
    LZ77UnCompVram(prefix##Chunks##Lz, cel); \
    LZ77UnCompVram(prefix##Cex##Lz, cex); \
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
        || file == &sTemporalMainPaletteFile || file == &sTemporalMainAnimFile
        || file == &sTemporalSpirePaletteFile || file == &sTemporalSpireAnimFile
        || file == &sTemporalPinnaclePaletteFile || file == &sTemporalPinnacleAnimFile
        || file == &sMystifyingForestPaletteFile || file == &sMystifyingForestAnimFile
        || file == &sLuminousSpringPaletteFile || file == &sLuminousSpringAnimFile
        || file == &sBrinePitBgPaletteFile || file == &sBrinePitBgAnimFile
        || file == &sPeakSummitPaletteFile || file == &sPeakSummitAnimFile
        || file == &sPeakStationPaletteFile || file == &sPeakStationAnimFile
        || file == &sPeakTs11PaletteFile || file == &sPeakTs11AnimFile
        || file == &sPeakTs105PaletteFile || file == &sPeakTs105AnimFile
        || file == &sPeakTs66PaletteFile || file == &sPeakTs66AnimFile
        || file == &sPeakTs106PaletteFile || file == &sPeakTs106AnimFile
        || file == &sPeakTs143PaletteFile || file == &sPeakTs143AnimFile
        || file == &sPeakTs94PaletteFile || file == &sPeakTs94AnimFile
        || file == &sPeakTs32PaletteFile || file == &sPeakTs32AnimFile
        || file == &sPeakTs82PaletteFile || file == &sPeakTs82AnimFile
        || file == &sAegisIcePaletteFile || file == &sAegisIceAnimFile
        || file == &sAegisRockPaletteFile || file == &sAegisRockAnimFile
        || file == &sAegisSteelPaletteFile || file == &sAegisSteelAnimFile
        || file == &sRegigigasHallPaletteFile || file == &sRegigigasHallAnimFile
        || file == &sSeaTs51PaletteFile || file == &sSeaTs51AnimFile || file == &sSeaTs52PaletteFile || file == &sSeaTs52AnimFile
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
    LZ77UnCompVram(sBeachCaveTilesLz, tiles);
    LZ77UnCompVram(sBeachCaveChunksLz, cel);
    LZ77UnCompVram(sBeachCaveCexLz, cex);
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
        case SKY_EOS_PEAK_STATION_TILESET: LOAD_DOJO(sPeakStation); break;
        case 11: LOAD_DOJO(sPeakTs11); break;
        case 105: LOAD_DOJO(sPeakTs105); break;
        case 66: LOAD_DOJO(sPeakTs66); break;
        case 106: LOAD_DOJO(sPeakTs106); break;
        case 143: LOAD_DOJO(sPeakTs143); break;
        case 94: LOAD_DOJO(sPeakTs94); break;
        case 32: LOAD_DOJO(sPeakTs32); break;
        case 82: LOAD_DOJO(sPeakTs82); break;
        case 51: LOAD_DOJO(sSeaTs51); break;
        case 52: LOAD_DOJO(sSeaTs52); break;
        case 126: LOAD_DOJO(sAegisIce); break;
        case 49: LOAD_DOJO(sAegisRock); break;
        case 127: LOAD_DOJO(sAegisSteel); break;
        case 181:   /* Regigigas's hall: EoS fixed-floor background dungeon_bg11 */
            LZ77UnCompVram(sRegigigasHallTilesLz, (void *)0x06008000);
            LZ77UnCompVram(sRegigigasHallChunksLz, cel);
            LZ77UnCompVram(sRegigigasHallEmapLz, cex);
            if (sRegigigasHallTilesSize > 0x200 * 0x20)
                SkyStory_RelocateGridTiles(sRegigigasHallTilesSize / 0x20);
            *paletteFile = (OpenedFile *)&sRegigigasHallPaletteFile;
            *animFile = (OpenedFile *)&sRegigigasHallAnimFile;
            return;
        default: break;
    }
    if (gDungeon->tileset == SKY_MT_BRISTLE_PEAK_TILESET) {
        /* Mt. Bristle Peak: EoS fixed-floor background dungeon_bg1 (533
         * tiles: the grid tiles move after them, as for the Pit). */
        LZ77UnCompVram(sMtBristlePeakTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sMtBristlePeakChunksLz, cel);
        LZ77UnCompVram(sMtBristlePeakEmapLz, cex);
        if (sMtBristlePeakTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sMtBristlePeakTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sMtBristlePeakPaletteFile;
        *animFile = (OpenedFile *)&sMtBristlePeakAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_STEAM_CAVE_PEAK_TILESET) {
        /* Steam Cave Peak: EoS fixed-floor background dungeon_bg2 (926
         * tiles: the grid tiles move after them). */
        LZ77UnCompVram(sSteamCavePeakTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sSteamCavePeakChunksLz, cel);
        LZ77UnCompVram(sSteamCavePeakEmapLz, cex);
        if (sSteamCavePeakTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sSteamCavePeakTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sSteamCavePeakPaletteFile;
        *animFile = (OpenedFile *)&sSteamCavePeakAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_UNDERGROUND_LAKE_TILESET) {
        /* Underground Lake: EoS fixed-floor background dungeon_bg4 (the grid
         * tiles move after its tiles when they pass 512). */
        LZ77UnCompVram(sUndergroundLakeTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sUndergroundLakeChunksLz, cel);
        LZ77UnCompVram(sUndergroundLakeEmapLz, cex);
        if (sUndergroundLakeTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sUndergroundLakeTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sUndergroundLakePaletteFile;
        *animFile = (OpenedFile *)&sUndergroundLakeAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRYSTAL_LAKE_TILESET) {
        /* Crystal Lake: EoS fixed-floor background dungeon_bg5 (the grid
         * tiles move after its tiles when they pass 512). */
        LZ77UnCompVram(sCrystalLakeTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sCrystalLakeChunksLz, cel);
        LZ77UnCompVram(sCrystalLakeEmapLz, cex);
        if (sCrystalLakeTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sCrystalLakeTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sCrystalLakePaletteFile;
        *animFile = (OpenedFile *)&sCrystalLakeAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_AMP_CLEARING_TILESET) {
        /* Amp Clearing: EoS fixed-floor background dungeon_bg3 (its top-left
         * 24x24 chunks; the grid tiles move after them). */
        LZ77UnCompVram(sAmpClearingTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sAmpClearingChunksLz, cel);
        LZ77UnCompVram(sAmpClearingEmapLz, cex);
        if (sAmpClearingTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sAmpClearingTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sAmpClearingPaletteFile;
        *animFile = (OpenedFile *)&sAmpClearingAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BRINE_PIT_TILESET) {
        /* Brine Cave Pit: EoS fixed-floor background dungeon_bg7. */
        LZ77UnCompVram(sBrinePitBgTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sBrinePitBgChunksLz, cel);
        LZ77UnCompVram(sBrinePitBgEmapLz, cex);
        if (sBrinePitBgTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sBrinePitBgTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sBrinePitBgPaletteFile;
        *animFile = (OpenedFile *)&sBrinePitBgAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BEACH_CAVE_PIT_TILESET) {   /* (==: chapter 19's ids are higher) */
        /* Beach Cave Pit: EoS fixed-floor background (dungeon_bg0) as a
         * pre-drawn 24x24 map, like Red's boss backgrounds. */
        LZ77UnCompVram(sBeachCavePitTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sBeachCavePitChunksLz, cel);
        LZ77UnCompVram(sBeachCavePitEmapLz, cex);
        if (sBeachCavePitTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sBeachCavePitTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sPitPaletteFile;
        *animFile = (OpenedFile *)&sPitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DRENCHED_BLUFF_TILESET) {
        /* Drenched Bluff: EoS dungeon.bin #2 (478 tiles; water colours
         * animated in palettes 10-11 like Beach Cave's). */
        LZ77UnCompVram(sDrenchedBluffTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sDrenchedBluffChunksLz, cel);
        LZ77UnCompVram(sDrenchedBluffCexLz, cex);
        *paletteFile = (OpenedFile *)&sDrenchedBluffPaletteFile;
        *animFile = (OpenedFile *)&sDrenchedBluffAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_MT_BRISTLE_TILESET) {
        /* Mt. Bristle: EoS dungeon.bin #3 (381 tiles). */
        LZ77UnCompVram(sMtBristleTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sMtBristleChunksLz, cel);
        LZ77UnCompVram(sMtBristleCexLz, cex);
        *paletteFile = (OpenedFile *)&sMtBristlePaletteFile;
        *animFile = (OpenedFile *)&sMtBristleAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_WATERFALL_CAVE_TILESET) {
        /* Waterfall Cave: EoS dungeon.bin #4 (377 tiles). */
        LZ77UnCompVram(sWaterfallCaveTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sWaterfallCaveChunksLz, cel);
        LZ77UnCompVram(sWaterfallCaveCexLz, cex);
        *paletteFile = (OpenedFile *)&sWaterfallCavePaletteFile;
        *animFile = (OpenedFile *)&sWaterfallCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_APPLE_WOODS_TILESET) {
        /* Apple Woods: EoS dungeon.bin #5 (466 tiles). */
        LZ77UnCompVram(sAppleWoodsTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sAppleWoodsChunksLz, cel);
        LZ77UnCompVram(sAppleWoodsCexLz, cex);
        *paletteFile = (OpenedFile *)&sAppleWoodsPaletteFile;
        *animFile = (OpenedFile *)&sAppleWoodsAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRAGGY_COAST_TILESET) {
        /* Craggy Coast: EoS dungeon.bin #6. */
        LZ77UnCompVram(sCraggyCoastTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sCraggyCoastChunksLz, cel);
        LZ77UnCompVram(sCraggyCoastCexLz, cex);
        *paletteFile = (OpenedFile *)&sCraggyCoastPaletteFile;
        *animFile = (OpenedFile *)&sCraggyCoastAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_SIDE_PATH_TILESET) {
        /* Side Path: EoS dungeon.bin #7. */
        LZ77UnCompVram(sSidePathTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sSidePathChunksLz, cel);
        LZ77UnCompVram(sSidePathCexLz, cex);
        *paletteFile = (OpenedFile *)&sSidePathPaletteFile;
        *animFile = (OpenedFile *)&sSidePathAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_MT_HORN_TILESET) {
        /* Mt. Horn: EoS dungeon.bin #8. */
        LZ77UnCompVram(sMtHornTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sMtHornChunksLz, cel);
        LZ77UnCompVram(sMtHornCexLz, cex);
        *paletteFile = (OpenedFile *)&sMtHornPaletteFile;
        *animFile = (OpenedFile *)&sMtHornAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_ROCK_PATH_TILESET) {
        /* Rock Path: EoS dungeon.bin #9. */
        LZ77UnCompVram(sRockPathTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sRockPathChunksLz, cel);
        LZ77UnCompVram(sRockPathCexLz, cex);
        *paletteFile = (OpenedFile *)&sRockPathPaletteFile;
        *animFile = (OpenedFile *)&sRockPathAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_FOGGY_FOREST_TILESET) {
        /* Foggy Forest: EoS dungeon.bin #10. */
        LZ77UnCompVram(sFoggyForestTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sFoggyForestChunksLz, cel);
        LZ77UnCompVram(sFoggyForestCexLz, cex);
        *paletteFile = (OpenedFile *)&sFoggyForestPaletteFile;
        *animFile = (OpenedFile *)&sFoggyForestAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_FOREST_PATH_TILESET) {
        /* Forest Path: EoS dungeon.bin #11. */
        LZ77UnCompVram(sForestPathTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sForestPathChunksLz, cel);
        LZ77UnCompVram(sForestPathCexLz, cex);
        *paletteFile = (OpenedFile *)&sForestPathPaletteFile;
        *animFile = (OpenedFile *)&sForestPathAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_STEAM_CAVE_TILESET) {
        /* Steam Cave and Upper Steam Cave: EoS dungeon.bin #12. */
        LZ77UnCompVram(sSteamCaveTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sSteamCaveChunksLz, cel);
        LZ77UnCompVram(sSteamCaveCexLz, cex);
        *paletteFile = (OpenedFile *)&sSteamCavePaletteFile;
        *animFile = (OpenedFile *)&sSteamCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_AMP_PLAINS_TILESET) {
        /* Amp Plains: EoS dungeon.bin #14. */
        LZ77UnCompVram(sAmpPlainsTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sAmpPlainsChunksLz, cel);
        LZ77UnCompVram(sAmpPlainsCexLz, cex);
        *paletteFile = (OpenedFile *)&sAmpPlainsPaletteFile;
        *animFile = (OpenedFile *)&sAmpPlainsAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_FAR_AMP_PLAINS_TILESET) {
        /* Far Amp Plains: EoS dungeon.bin #15. */
        LZ77UnCompVram(sFarAmpPlainsTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sFarAmpPlainsChunksLz, cel);
        LZ77UnCompVram(sFarAmpPlainsCexLz, cex);
        *paletteFile = (OpenedFile *)&sFarAmpPlainsPaletteFile;
        *animFile = (OpenedFile *)&sFarAmpPlainsAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_QUICKSAND_CAVE_TILESET) {
        /* Quicksand Cave: EoS dungeon.bin #19. */
        LZ77UnCompVram(sQuicksandCaveTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sQuicksandCaveChunksLz, cel);
        LZ77UnCompVram(sQuicksandCaveCexLz, cex);
        *paletteFile = (OpenedFile *)&sQuicksandCavePaletteFile;
        *animFile = (OpenedFile *)&sQuicksandCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_QUICKSAND_PIT_TILESET) {
        /* Quicksand Pit: EoS dungeon.bin #20. */
        LZ77UnCompVram(sQuicksandPitTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sQuicksandPitChunksLz, cel);
        LZ77UnCompVram(sQuicksandPitCexLz, cex);
        *paletteFile = (OpenedFile *)&sQuicksandPitPaletteFile;
        *animFile = (OpenedFile *)&sQuicksandPitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRYSTAL_CAVE_TILESET) {
        /* Crystal Cave B1F-B5F: EoS dungeon.bin #22. */
        LZ77UnCompVram(sCrystalCaveTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sCrystalCaveChunksLz, cel);
        LZ77UnCompVram(sCrystalCaveCexLz, cex);
        *paletteFile = (OpenedFile *)&sCrystalCavePaletteFile;
        *animFile = (OpenedFile *)&sCrystalCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRYSTAL_CAVE_DEEP_TILESET) {
        /* Crystal Cave B6F-B11F: EoS dungeon.bin #23. */
        LZ77UnCompVram(sCrystalCaveDeepTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sCrystalCaveDeepChunksLz, cel);
        LZ77UnCompVram(sCrystalCaveDeepCexLz, cex);
        *paletteFile = (OpenedFile *)&sCrystalCaveDeepPaletteFile;
        *animFile = (OpenedFile *)&sCrystalCaveDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CRYSTAL_CROSSING_TILESET) {
        /* Crystal Crossing: EoS dungeon.bin #24. */
        LZ77UnCompVram(sCrystalCrossingTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sCrystalCrossingChunksLz, cel);
        LZ77UnCompVram(sCrystalCrossingCexLz, cex);
        *paletteFile = (OpenedFile *)&sCrystalCrossingPaletteFile;
        *animFile = (OpenedFile *)&sCrystalCrossingAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CHASM_CAVE_TILESET) {
        /* Chasm Cave 1F-4F: EoS dungeon.bin #26. */
        LZ77UnCompVram(sChasmCaveTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sChasmCaveChunksLz, cel);
        LZ77UnCompVram(sChasmCaveCexLz, cex);
        *paletteFile = (OpenedFile *)&sChasmCavePaletteFile;
        *animFile = (OpenedFile *)&sChasmCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_CHASM_CAVE_DEEP_TILESET) {
        /* Chasm Cave 5F-8F: EoS dungeon.bin #27. */
        LZ77UnCompVram(sChasmCaveDeepTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sChasmCaveDeepChunksLz, cel);
        LZ77UnCompVram(sChasmCaveDeepCexLz, cex);
        *paletteFile = (OpenedFile *)&sChasmCaveDeepPaletteFile;
        *animFile = (OpenedFile *)&sChasmCaveDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DARK_HILL_TILESET) {
        /* Dark Hill 1F-6F: EoS dungeon.bin #28. */
        LZ77UnCompVram(sDarkHillTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sDarkHillChunksLz, cel);
        LZ77UnCompVram(sDarkHillCexLz, cex);
        *paletteFile = (OpenedFile *)&sDarkHillPaletteFile;
        *animFile = (OpenedFile *)&sDarkHillAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DARK_HILL_DEEP_TILESET) {
        /* Dark Hill 7F-15F: EoS dungeon.bin #29. */
        LZ77UnCompVram(sDarkHillDeepTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sDarkHillDeepChunksLz, cel);
        LZ77UnCompVram(sDarkHillDeepCexLz, cex);
        *paletteFile = (OpenedFile *)&sDarkHillDeepPaletteFile;
        *animFile = (OpenedFile *)&sDarkHillDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_SEALED_RUIN_TILESET) {
        /* Sealed Ruin: EoS dungeon.bin #30. */
        LZ77UnCompVram(sSealedRuinTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sSealedRuinChunksLz, cel);
        LZ77UnCompVram(sSealedRuinCexLz, cex);
        *paletteFile = (OpenedFile *)&sSealedRuinPaletteFile;
        *animFile = (OpenedFile *)&sSealedRuinAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_SEALED_RUIN_PIT_TILESET) {
        /* Sealed Ruin Pit: EoS dungeon.bin #31. */
        LZ77UnCompVram(sSealedRuinPitTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sSealedRuinPitChunksLz, cel);
        LZ77UnCompVram(sSealedRuinPitCexLz, cex);
        *paletteFile = (OpenedFile *)&sSealedRuinPitPaletteFile;
        *animFile = (OpenedFile *)&sSealedRuinPitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BRINE_SEA_CAVE_TILESET) {
        /* Brine Cave: EoS dungeon.bin #39. */
        LZ77UnCompVram(sBrineSeaCaveTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sBrineSeaCaveChunksLz, cel);
        LZ77UnCompVram(sBrineSeaCaveCexLz, cex);
        *paletteFile = (OpenedFile *)&sBrineSeaCavePaletteFile;
        *animFile = (OpenedFile *)&sBrineSeaCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_LOWER_BRINE_TILESET) {
        /* Lower Brine Cave: EoS dungeon.bin #40. */
        LZ77UnCompVram(sLowerBrineTsTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sLowerBrineTsChunksLz, cel);
        LZ77UnCompVram(sLowerBrineTsCexLz, cex);
        *paletteFile = (OpenedFile *)&sLowerBrineTsPaletteFile;
        *animFile = (OpenedFile *)&sLowerBrineTsAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_HIDDEN_LAND_TILESET) {
        /* The Hidden Land: EoS dungeon.bin #42. */
        LZ77UnCompVram(sHiddenLandTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sHiddenLandChunksLz, cel);
        LZ77UnCompVram(sHiddenLandCexLz, cex);
        *paletteFile = (OpenedFile *)&sHiddenLandPaletteFile;
        *animFile = (OpenedFile *)&sHiddenLandAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_TEMPORAL_TOWER_TILESET) {
        /* The Temporal Tower: EoS dungeon.bin #43. */
        LZ77UnCompVram(sTemporalTowerTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sTemporalTowerChunksLz, cel);
        LZ77UnCompVram(sTemporalTowerCexLz, cex);
        *paletteFile = (OpenedFile *)&sTemporalTowerPaletteFile;
        *animFile = (OpenedFile *)&sTemporalTowerAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_TEMPORAL_SUMMIT_TILESET) {
        /* EoS 40's floor: fixed-floor background dungeon_bg8 (the grid
         * tiles move after them, as for the Pit). */
        LZ77UnCompVram(sTemporalSummitTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sTemporalSummitChunksLz, cel);
        LZ77UnCompVram(sTemporalSummitEmapLz, cex);
        if (sTemporalSummitTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sTemporalSummitTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sTemporalSummitPaletteFile;
        *animFile = (OpenedFile *)&sTemporalSummitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_TEMPORAL_MAIN_TILESET) {
        /* The Temporal Tower (EoS 41): EoS dungeon.bin #45. */
        LZ77UnCompVram(sTemporalMainTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sTemporalMainChunksLz, cel);
        LZ77UnCompVram(sTemporalMainCexLz, cex);
        *paletteFile = (OpenedFile *)&sTemporalMainPaletteFile;
        *animFile = (OpenedFile *)&sTemporalMainAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_TEMPORAL_SPIRE_TILESET) {
        /* The Temporal Spire (EoS 42): EoS dungeon.bin #46. */
        LZ77UnCompVram(sTemporalSpireTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sTemporalSpireChunksLz, cel);
        LZ77UnCompVram(sTemporalSpireCexLz, cex);
        *paletteFile = (OpenedFile *)&sTemporalSpirePaletteFile;
        *animFile = (OpenedFile *)&sTemporalSpireAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_MYSTIFYING_FOREST_TILESET) {
        /* Mystifying Forest (EoS 44): EoS dungeon.bin #48. */
        LZ77UnCompVram(sMystifyingForestTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sMystifyingForestChunksLz, cel);
        LZ77UnCompVram(sMystifyingForestCexLz, cex);
        *paletteFile = (OpenedFile *)&sMystifyingForestPaletteFile;
        *animFile = (OpenedFile *)&sMystifyingForestAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_PEAK_SUMMIT_TILESET) {
        /* the fouled Sky Peak summit: fixed-floor background dungeon_bg25 */
        LZ77UnCompVram(sPeakSummitTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sPeakSummitChunksLz, cel);
        LZ77UnCompVram(sPeakSummitEmapLz, cex);
        if (sPeakSummitTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sPeakSummitTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sPeakSummitPaletteFile;
        *animFile = (OpenedFile *)&sPeakSummitAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_LUMINOUS_SPRING_TILESET) {
        /* Luminous Spring (EoS 45): fixed-floor background dungeon_bg10 (the
         * grid tiles move after them, as for the Summit). */
        LZ77UnCompVram(sLuminousSpringTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sLuminousSpringChunksLz, cel);
        LZ77UnCompVram(sLuminousSpringEmapLz, cex);
        if (sLuminousSpringTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sLuminousSpringTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sLuminousSpringPaletteFile;
        *animFile = (OpenedFile *)&sLuminousSpringAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_TEMPORAL_PINNACLE_TILESET) {
        /* EoS 43's floor: fixed-floor background dungeon_bg9 (the grid
         * tiles move after them, as for the Summit). */
        LZ77UnCompVram(sTemporalPinnacleTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sTemporalPinnacleChunksLz, cel);
        LZ77UnCompVram(sTemporalPinnacleEmapLz, cex);
        if (sTemporalPinnacleTilesSize > 0x200 * 0x20)
            SkyStory_RelocateGridTiles(sTemporalPinnacleTilesSize / 0x20);
        *paletteFile = (OpenedFile *)&sTemporalPinnaclePaletteFile;
        *animFile = (OpenedFile *)&sTemporalPinnacleAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BRINE_CAVE_TILESET) {
        /* Brine Cave B1F-B8F: EoS dungeon.bin #37. */
        LZ77UnCompVram(sBrineCaveTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sBrineCaveChunksLz, cel);
        LZ77UnCompVram(sBrineCaveCexLz, cex);
        *paletteFile = (OpenedFile *)&sBrineCavePaletteFile;
        *animFile = (OpenedFile *)&sBrineCaveAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_BRINE_CAVE_DEEP_TILESET) {
        /* Brine Cave B9F-B20F: EoS dungeon.bin #38. */
        LZ77UnCompVram(sBrineCaveDeepTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sBrineCaveDeepChunksLz, cel);
        LZ77UnCompVram(sBrineCaveDeepCexLz, cex);
        *paletteFile = (OpenedFile *)&sBrineCaveDeepPaletteFile;
        *animFile = (OpenedFile *)&sBrineCaveDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DUSK_FOREST_TILESET) {
        /* Dusk Forest 1F-4F: EoS dungeon.bin #33. */
        LZ77UnCompVram(sDuskForestTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sDuskForestChunksLz, cel);
        LZ77UnCompVram(sDuskForestCexLz, cex);
        *paletteFile = (OpenedFile *)&sDuskForestPaletteFile;
        *animFile = (OpenedFile *)&sDuskForestAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DUSK_FOREST_DEEP_TILESET) {
        /* Dusk Forest 5F-8F: EoS dungeon.bin #34. */
        LZ77UnCompVram(sDuskForestDeepTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sDuskForestDeepChunksLz, cel);
        LZ77UnCompVram(sDuskForestDeepCexLz, cex);
        *paletteFile = (OpenedFile *)&sDuskForestDeepPaletteFile;
        *animFile = (OpenedFile *)&sDuskForestDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DEEP_DUSK_FOREST_TILESET) {
        /* Deep Dusk Forest 1F-6F: EoS dungeon.bin #35. */
        LZ77UnCompVram(sDeepDuskForestTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sDeepDuskForestChunksLz, cel);
        LZ77UnCompVram(sDeepDuskForestCexLz, cex);
        *paletteFile = (OpenedFile *)&sDeepDuskForestPaletteFile;
        *animFile = (OpenedFile *)&sDeepDuskForestAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_DEEP_DUSK_FOREST_DEEP_TILESET) {
        /* Deep Dusk Forest 7F-12F: EoS dungeon.bin #36. */
        LZ77UnCompVram(sDeepDuskForestDeepTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sDeepDuskForestDeepChunksLz, cel);
        LZ77UnCompVram(sDeepDuskForestDeepCexLz, cex);
        *paletteFile = (OpenedFile *)&sDeepDuskForestDeepPaletteFile;
        *animFile = (OpenedFile *)&sDeepDuskForestDeepAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_NORTHERN_DESERT_TILESET) {
        /* Northern Desert 1F-7F: EoS dungeon.bin #17. */
        LZ77UnCompVram(sNorthernDesertTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sNorthernDesertChunksLz, cel);
        LZ77UnCompVram(sNorthernDesertCexLz, cex);
        *paletteFile = (OpenedFile *)&sNorthernDesertPaletteFile;
        *animFile = (OpenedFile *)&sNorthernDesertAnimFile;
        return;
    }
    if (gDungeon->tileset == SKY_NORTHERN_DESERT_DEEP_TILESET) {
        /* Northern Desert 8F-15F: EoS dungeon.bin #18. */
        LZ77UnCompVram(sNorthernDesertDeepTilesLz, (void *)0x06008000);
        LZ77UnCompVram(sNorthernDesertDeepChunksLz, cel);
        LZ77UnCompVram(sNorthernDesertDeepCexLz, cex);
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
        || gDungeon->tileset == SKY_TEMPORAL_SUMMIT_TILESET || gDungeon->tileset == SKY_TEMPORAL_PINNACLE_TILESET
        || gDungeon->tileset == SKY_BRINE_PIT_TILESET || gDungeon->tileset == SKY_PEAK_SUMMIT_TILESET
        || gDungeon->tileset == SKY_LUMINOUS_SPRING_TILESET) {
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
