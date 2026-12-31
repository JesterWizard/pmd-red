/*
 * Explorers of Sky demake (opening chapter): dungeon-side overrides.
 *
 * Tiny Woods plays the part of Beach Cave: renamed (strings.c, ground_place.c),
 * descending floors (B1F, B2F), a cave tileset and Beach Cave's wild Pokémon.
 * On the story run (SCENARIO_MAIN major 2) its last floor is Beach Cave Pit:
 * the Team Meanies boss-room layout with Zubat and Koffing in it, and its own
 * cutscene (CUTSCENE_BEACH_CAVE_PIT, src/dungeon_cutscene_beach_cave.c).
 *
 * Thunderwave Cave plays the part of Drenched Bluff (chapter 2): EoS's six
 * floors (layout, traps, wild Pokémon, floor items) from mappa_s.bin
 * (src/data/sky_drenched_bluff_floors.h), EoS's tileset and music.
 *
 * Mt. Steel plays chapter 3's Mt. Bristle (EoS dungeon 4, nine floors, the
 * run entered through SCRIPT_DUNGEON_MT_STEEL) and Mt. Bristle Peak (EoS
 * dungeon 5: one fixed floor with Drowzee, the run entered through
 * SCRIPT_DUNGEON_3, Red's second Mt. Steel entry), the same way
 * (src/data/sky_mt_bristle_floors.h, src/data/sky_mt_bristle_peak_floors.h);
 * the peak's cutscene is CUTSCENE_MT_BRISTLE_PEAK
 * (src/dungeon_cutscene_mt_bristle.c).
 *
 * Only built when the Makefile selects STORY=sky (defines SKY_STORY).
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "ground_main.h"
#include "sky_story.h"
#include "dungeon_util.h"
#include "constants/dungeon.h"
#include "constants/event_flag.h"
#include "constants/fixed_rooms.h"
#include "constants/item.h"
#include "constants/monster.h"
#include "constants/script_dungeon_id.h"
#include "constants/trap.h"
#include "event_flag.h"
#include "runtime.h"
#include "adventure_info.h"
#include "menu_input.h"
#include "music_util.h"
#include "save.h"
#include "random.h"
#include "pokemon_3.h"
#include "pokemon.h"
#include "moves.h"
#include "items.h"
#include "text_util.h"
#include "structs/str_dungeon.h"
#include "structs/str_file_system.h"

/* EoS: Beach Cave B1F-B4F, then Beach Cave Pit (fixed floor 1) on the story run. */
#define BEACH_CAVE_FLOORS 4
#define BEACH_CAVE_PIT_FLOOR 5

struct SkySpawn {
    s16 species;
    u8 level;
    u16 weight; /* out of 10000; 0 = only used to look up a level */
};

/* EoS mappa_s.bin, Beach Cave B1F-B4F: Shellder L1, Kabuto L1, Corsola L2,
 * Shellos L2, 25% each; Kecleon L48. */
static const struct SkySpawn sBeachCaveSpawns[] = {
    { MONSTER_SHELLDER, 1, 2500 },
    { MONSTER_KABUTO,   1, 2500 },
    { MONSTER_CORSOLA,  2, 2500 },
    { MONSTER_SHELLOS,  2, 2500 },
    { MONSTER_KECLEON, 48,    0 },
    { MONSTER_DECOY,    1,    0 },
};

/* Beach Cave Pit: the bosses' levels come from the floor's spawn table. The
 * table needs nonzero weights (random spawning loops on an all-zero table);
 * enemyDensity is forced to 0 so only the two bosses appear. */
static const struct SkySpawn sBeachCavePitSpawns[] = {
    { MONSTER_ZUBAT,    3, 5000 }, /* EoS fixed-floor bosses: Zubat L3, Koffing L6 */
    { MONSTER_KOFFING,  6, 5000 },
    { MONSTER_KECLEON, 90,    0 },
    { MONSTER_DECOY,    1,    0 },
};

/* EoS floors from BALANCE/mappa_s.bin (tools/make_sky_dungeon_floors.py). */
struct SkyItemWeight {
    ItemId item;
    u16 value; /* cumulative within the item's category, out of 10000 */
};

/* A fixed floor's boss (overlay 10's monster spawn stats). `code` is the Red
 * fixed-room entity code it spawns from (16 + sFixedRoomEntities index). */
struct SkyBoss {
    s16 species;
    u8 code;
    u8 level;
    u16 hp;
    u8 atk, spAtk, def, spDef;
};

struct SkyFloor {
    u8 props[0x1C]; /* EoS floor properties, laid out as Red's FloorProperties */
    const struct SkySpawn *spawns;
    u8 spawnCount;
    u16 traps[NUM_TRAPS]; /* cumulative, out of 10000 */
    s16 categories[NUM_ITEM_CATEGORIES]; /* floor items: cumulative, out of 10000 */
    const struct SkyItemWeight *items; /* ends with { 0, 0 } */
    ItemId guaranteed[2]; /* EoS's "guaranteed" floor items (weight 0xFFFF) */
    /* EoS fixed floor (a boss room), or NULL: */
    const u8 *room; /* Red fixedmap encoding */
    const struct SkyBoss *bosses;
    u8 bossCount;
    const struct SkySpawn *bossSpawns; /* the room's species at the bosses' levels */
    u8 bossSpawnCount;
};

#include "data/sky_brine_cave2_floors.h"
#include "data/sky_mystifying_forest_floors.h"
#include "data/sky_luminous_spring_floors.h"
#include "data/sky_lower_brine_floors.h"
#include "data/sky_brine_pit_floors.h"
#include "data/sky_peak_station_floors.h"
#include "data/sky_peak_summit_floors.h"
#include "data/sky_hidden_land_floors.h"
#include "data/sky_temporal_tower_floors.h"
#include "data/sky_temporal_summit_floors.h"
#include "data/sky_temporal_main_floors.h"
#include "data/sky_temporal_spire_floors.h"
#include "data/sky_temporal_pinnacle_floors.h"
#include "data/sky_drenched_bluff_floors.h"
#include "data/sky_mt_bristle_floors.h"
#include "data/sky_mt_bristle_peak_floors.h"
#include "data/sky_waterfall_cave_floors.h"
#include "data/sky_apple_woods_floors.h"
#include "data/sky_craggy_coast_floors.h"
#include "data/sky_side_path_floors.h"
#include "data/sky_mt_horn_floors.h"
#include "data/sky_rock_path_floors.h"
#include "data/sky_foggy_forest_floors.h"
#include "data/sky_forest_path_floors.h"
#include "data/sky_steam_cave_floors.h"
#include "data/sky_upper_steam_cave_floors.h"
#include "data/sky_steam_cave_peak_floors.h"
#include "data/sky_amp_plains_floors.h"
#include "data/sky_far_amp_plains_floors.h"
#include "data/sky_amp_clearing_floors.h"
#include "data/sky_northern_desert_floors.h"
#include "data/sky_quicksand_cave_floors.h"
#include "data/sky_quicksand_pit_floors.h"
#include "data/sky_underground_lake_floors.h"
#include "data/sky_crystal_cave_floors.h"
#include "data/sky_crystal_crossing_floors.h"
#include "data/sky_crystal_lake_floors.h"
#include "data/sky_chasm_cave_floors.h"
#include "data/sky_dark_hill_floors.h"
#include "data/sky_sealed_ruin_floors.h"
#include "data/sky_sealed_ruin_pit_floors.h"
#include "data/sky_spiritomb_floors.h"
#include "data/sky_brine_cave_floors.h"
#include "data/sky_dusk_forest_floors.h"
#include "data/sky_deep_dusk_forest_floors.h"
#include "data/sky_dojo_maze_floors.h"
#include "data/sky_dojo_extra_floors.h"
#include "data/sky_peak_climb_1_floors.h"
#include "data/sky_peak_climb_2_floors.h"
#include "data/sky_peak_climb_3_floors.h"
#include "data/sky_peak_climb_4_floors.h"
#include "data/sky_peak_climb_5_floors.h"
#include "data/sky_peak_climb_6_floors.h"
#include "data/sky_peak_climb_7_floors.h"
#include "data/sky_peak_climb_8_floors.h"
#include "data/sky_peak_climb_9_floors.h"
#include "data/sky_peak_climb_10_floors.h"
#include "data/sky_blizzard_island_floors.h"
#include "data/sky_crevice_cave_floors.h"
#include "data/sky_lower_crevice_floors.h"
#include "data/sky_crevice_pit_floors.h"
#include "data/sky_surrounded_sea_floors.h"
#include "data/sky_miracle_sea_floors.h"
#include "data/sky_deep_miracle_sea_floors.h"
#include "data/sky_miracle_seabed_floors.h"
#include "data/sky_aegis_ice_floors.h"
#include "data/sky_regice_room_floors.h"
#include "data/sky_aegis_rock_floors.h"
#include "data/sky_regirock_room_floors.h"
#include "data/sky_aegis_steel_floors.h"
#include "data/sky_registeel_room_floors.h"
#include "data/sky_aegis_pit_floors.h"
#include "data/sky_regigigas_room_floors.h"

_Static_assert(sizeof(FloorProperties) == 0x1C, "FloorProperties is EoS's floor layout (0x00-0x1B)");

/* An EoS dungeon played by a Red dungeon slot. */
struct SkyDungeon {
    const struct SkyFloor *floors;
    u8 floorCount;
    u8 tileset;   /* Red tileset id (game logic); src/sky_dungeon_tileset.c draws EoS's */
    u8 fixedRoom; /* Red fixed room an EoS fixed floor replaces (FIXED_ROOM_NONE: none) */
    u8 dataFloor; /* Red floor whose data is loaded under EoS's floors (0: the same floor) */
    u16 music;
    u8 deepTileset; /* from floor deepFrom on, this Red tileset id (0: none) */
    u8 deepFrom;
    u8 eosTileset; /* EoS dojo tileset to draw (0: not a dojo maze) */
};

/* A SkyDungeon's tileset / music: Red's own for the story dungeons; the dojo
 * mazes draw EoS's tileset and play EoS's Marowak Dojo song (the sky build
 * maps Red's Makuhita Dojo song to it). */
#define SKY_TILESET_RED 0xFF
#define SKY_MUSIC_RED 0

static const struct SkyDungeon sDrenchedBluff = {
    sDrenchedBluffFloors, sDrenchedBluffFloorCount, SKY_DRENCHED_BLUFF_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_DRENCHED_BLUFF, /* EoS mappa music 2 on every floor */
};
static const struct SkyDungeon sMtBristle = {
    sMtBristleFloors, sMtBristleFloorCount, SKY_MT_BRISTLE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_MT_BRISTLE, /* EoS mappa music 3 on every floor */
};
/* Red's Mt. Steel floor 9 (Skarmory's room, tileset 0x40) is loaded under it. */
static const struct SkyDungeon sMtBristlePeak = {
    sMtBristlePeakFloors, sMtBristlePeakFloorCount, SKY_MT_BRISTLE_PEAK_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 9,
    MUS_SKY_IN_THE_DEPTHS_OF_THE_PIT, /* the scene's music; the cutscene starts Boss Battle! */
};

static const struct SkyDungeon sWaterfallCave = {
    sWaterfallCaveFloors, sWaterfallCaveFloorCount, SKY_WATERFALL_CAVE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_WATERFALL_CAVE, /* EoS mappa music 4 on every floor */
};

static const struct SkyDungeon sAppleWoods = {
    sAppleWoodsFloors, sAppleWoodsFloorCount, SKY_APPLE_WOODS_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_APPLE_WOODS, /* EoS mappa music 5 on every floor */
};

static const struct SkyDungeon sCraggyCoast = {
    sCraggyCoastFloors, sCraggyCoastFloorCount, SKY_CRAGGY_COAST_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_CRAGGY_COAST, /* EoS mappa music 6 on every floor */
};

static const struct SkyDungeon sSidePath = {
    sSidePathFloors, sSidePathFloorCount, SKY_SIDE_PATH_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_CAVE_AND_SIDE_PATH, /* EoS mappa music 7 on every floor */
};

static const struct SkyDungeon sMtHorn = {
    sMtHornFloors, sMtHornFloorCount, SKY_MT_HORN_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_MT_HORN, /* EoS mappa music 8 on every floor */
};

static const struct SkyDungeon sRockPath = {
    sRockPathFloors, sRockPathFloorCount, SKY_ROCK_PATH_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_CAVE_AND_SIDE_PATH, /* EoS mappa music 7 on every floor */
};

/* Chapter 8 (documentation/Features/SkyChapter8.md): Foggy Forest on Red's Mt.
 * Blaze, Forest Path on Mt. Blaze Peak. */
static const struct SkyDungeon sFoggyForest = {
    sFoggyForestFloors, sFoggyForestFloorCount, SKY_FOGGY_FOREST_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_FOGGY_FOREST, /* EoS mappa music 9 on every floor */
};

static const struct SkyDungeon sForestPath = {
    sForestPathFloors, sForestPathFloorCount, SKY_FOREST_PATH_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_CAVE_AND_SIDE_PATH, /* EoS mappa music 7 on every floor */
};

/* Chapter 9 (documentation/Features/SkyChapter9.md): Steam Cave on Red's
 * Frosty Forest, Upper Steam Cave on Frosty Grotto (both EoS tileset 12),
 * Steam Cave Peak on Magma Cavern Pit: EoS's fixed floor 3 (Groudon) in Red's
 * Skarmory room, as Mt. Bristle Peak. */
static const struct SkyDungeon sSteamCave = {
    sSteamCaveFloors, sSteamCaveFloorCount, SKY_STEAM_CAVE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_STEAM_CAVE, /* EoS mappa music 10 on every floor */
};

static const struct SkyDungeon sUpperSteamCave = {
    sUpperSteamCaveFloors, sUpperSteamCaveFloorCount, SKY_STEAM_CAVE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_UPPER_STEAM_CAVE, /* EoS mappa music 11 on every floor */
};

static const struct SkyDungeon sSteamCavePeak = {
    sSteamCavePeakFloors, sSteamCavePeakFloorCount, SKY_STEAM_CAVE_PEAK_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE, /* EoS: silence, then the cutscene's Boss Battle! */
};

/* Chapter 10b (documentation/Features/SkyChapter10b.md): Amp Plains on Red's Mt.
 * Freeze (EoS tileset 14), Far Amp Plains on Mt. Freeze Peak (15), Amp
 * Clearing on Sky Tower: EoS's fixed floor 4 (Manectric, eight Electrike) in
 * Red's Skarmory room, as Steam Cave Peak. */
static const struct SkyDungeon sAmpPlains = {
    sAmpPlainsFloors, sAmpPlainsFloorCount, SKY_AMP_PLAINS_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_AMP_PLAINS, /* EoS mappa music 12 on every floor */
};

static const struct SkyDungeon sFarAmpPlains = {
    sFarAmpPlainsFloors, sFarAmpPlainsFloorCount, SKY_FAR_AMP_PLAINS_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_FAR_AMP_PLAINS, /* EoS mappa music 13 on every floor */
};

static const struct SkyDungeon sAmpClearing = {
    sAmpClearingFloors, sAmpClearingFloorCount, SKY_AMP_CLEARING_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE, /* EoS: Far Amp Plains' music stops; the cutscene's Boss Battle! */
};

/* Chapter 11 (documentation/Features/SkyChapter11.md): Northern Desert on Red's
 * Magma Cavern, EoS tileset 17 on 1F-7F and 18 on 8F-15F. */
static const struct SkyDungeon sNorthernDesert = {
    sNorthernDesertFloors, sNorthernDesertFloorCount, SKY_NORTHERN_DESERT_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_NORTHERN_DESERT, /* EoS mappa music 14 on every floor */
    SKY_NORTHERN_DESERT_DEEP_TILESET, 8,
};

/* and its M14 part: Quicksand Cave on Red's Sky Tower Summit (EoS tileset 19),
 * Quicksand Pit on Uproar Forest (20), its depths on Howling Forest: EoS's
 * fixed floor 5 (Mesprit) in Red's Skarmory room, as Steam Cave Peak. */
static const struct SkyDungeon sQuicksandCave = {
    sQuicksandCaveFloors, sQuicksandCaveFloorCount, SKY_QUICKSAND_CAVE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_QUICKSAND_CAVE, /* EoS mappa music 15 on every floor */
};

static const struct SkyDungeon sQuicksandPit = {
    sQuicksandPitFloors, sQuicksandPitFloorCount, SKY_QUICKSAND_PIT_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_QUICKSAND_PIT, /* EoS mappa music 16 on every floor */
};

static const struct SkyDungeon sUndergroundLake = {
    sUndergroundLakeFloors, sUndergroundLakeFloorCount, SKY_UNDERGROUND_LAKE_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE, /* EoS: silence, then the cutscene's Boss Battle! */
};

/* Chapter 12 (documentation/Features/SkyChapter12.md): Crystal Cave on Red's
 * Stormy Sea (EoS tileset 22 on B1F-B5F, 23 from B6F), Crystal Crossing on
 * Silver Trench (24), Crystal Lake on Pitfall Valley: EoS's fixed floor 6
 * (Grovyle) in Red's Skarmory room, as Underground Lake. */
static const struct SkyDungeon sCrystalCave = {
    sCrystalCaveFloors, sCrystalCaveFloorCount, SKY_CRYSTAL_CAVE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_CRYSTAL_CAVE, /* EoS mappa music 17 on every floor */
    SKY_CRYSTAL_CAVE_DEEP_TILESET, 6,
};

static const struct SkyDungeon sCrystalCrossing = {
    sCrystalCrossingFloors, sCrystalCrossingFloorCount, SKY_CRYSTAL_CROSSING_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_CRYSTAL_CROSSING, /* EoS mappa music 18 on every floor */
};

static const struct SkyDungeon sCrystalLake = {
    sCrystalLakeFloors, sCrystalLakeFloorCount, SKY_CRYSTAL_LAKE_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE, /* EoS: silence, then the cutscene's Boss Battle! */
};

/* Chapter 14 (documentation/Features/SkyChapter14.md): Chasm Cave on Red's
 * Fiery Field (tileset 26, 27 from 5F), Dark Hill on Northwind Field (28, 29
 * from 7F), the Sealed Ruin on Solar Cave (30), its pit on Lightning Field
 * (31), EoS's fixed floor 7 (Spiritomb) on Darknight Relic, in Red's Skarmory
 * room. */
static const struct SkyDungeon sChasmCave = {
    sChasmCaveFloors, sChasmCaveFloorCount, SKY_CHASM_CAVE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_CHASM_CAVE, SKY_CHASM_CAVE_DEEP_TILESET, 5,
};

static const struct SkyDungeon sDarkHill = {
    sDarkHillFloors, sDarkHillFloorCount, SKY_DARK_HILL_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_DARK_HILL, SKY_DARK_HILL_DEEP_TILESET, 7,
};

static const struct SkyDungeon sSealedRuin = {
    sSealedRuinFloors, sSealedRuinFloorCount, SKY_SEALED_RUIN_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_SEALED_RUIN,
};

static const struct SkyDungeon sSealedRuinPit = {
    sSealedRuinPitFloors, sSealedRuinPitFloorCount, SKY_SEALED_RUIN_PIT_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_SEALED_RUIN_PIT,
};

static const struct SkyDungeon sSpiritombRoom = {
    sSpiritombRoomFloors, sSpiritombRoomFloorCount, SKY_SEALED_RUIN_PIT_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE, /* EoS: silence, then the cutscene's Boss Battle! */
};

/* Chapter 15 (documentation/Features/SkyChapter15.md): Dusk Forest on Red's
 * Southern Cavern (EoS tileset 33 on 1F-4F, 34 from 5F), Deep Dusk Forest on
 * Wyvern Hill (35 on 1F-6F, 36 from 7F). */
static const struct SkyDungeon sDuskForest = {
    sDuskForestFloors, sDuskForestFloorCount, SKY_DUSK_FOREST_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_DUSK_FOREST, /* EoS mappa music 23 on every floor */
    SKY_DUSK_FOREST_DEEP_TILESET, 5,
};

static const struct SkyDungeon sDeepDuskForest = {
    sDeepDuskForestFloors, sDeepDuskForestFloorCount, SKY_DEEP_DUSK_FOREST_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_DEEP_DUSK_FOREST, /* EoS mappa music 24 on every floor */
    SKY_DEEP_DUSK_FOREST_DEEP_TILESET, 7,
};

/* Chapter 16 (documentation/Features/SkyChapter16.md): Brine Cave on Red's
 * Meteor Cave, both 20 floors (EoS tileset 37 on B1F-B8F, 38 from B9F). */
static const struct SkyDungeon sBrineCave = {
    sBrineCaveFloors, sBrineCaveFloorCount, SKY_BRINE_CAVE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_TREESHROUD_FOREST, /* EoS mappa music 25 on every floor */
    SKY_BRINE_CAVE_DEEP_TILESET, 9,
};

/* Chapter 18 (documentation/Features/SkyChapter18.md): Brine Cave (EoS 35,
 * tileset 39) on Red's Grand Sea, Lower Brine Cave (36, tileset 40) on its
 * Wondrous Sea, Brine Cave Pit (37: its fixed floor, Kabutops) on Murky Cave. */
static const struct SkyDungeon sBrineCave2 = {
    sBrineCave2Floors, sBrineCave2FloorCount, SKY_BRINE_SEA_CAVE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_BRINE_CAVE,
};

static const struct SkyDungeon sLowerBrine = {
    sLowerBrineFloors, sLowerBrineFloorCount, SKY_LOWER_BRINE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_LOWER_BRINE_CAVE,
};

static const struct SkyDungeon sBrinePit = {
    sBrinePitFloors, sBrinePitFloorCount, SKY_BRINE_PIT_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE,
};

/* Sky Peak's two fights (documentation/Features/SkyPeak.md): EoS 121's fixed
 * floor (the 5th Station Clearing's Carnivine, tileset 142) on Red's
 * Waterfall Pond and EoS 122's (the summit's Grimer and Muk, dungeon_bg25)
 * on Red's Oddity Cave. */
static const struct SkyDungeon sPeakStation = {
    sPeakStationFloors, sPeakStationFloorCount, SKY_BEACH_CAVE_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0, MUS_SKY_BOSS_BATTLE, 0, 0,
    SKY_EOS_PEAK_STATION_TILESET,
};

static const struct SkyDungeon sPeakSummit = {
    sPeakSummitFloors, sPeakSummitFloorCount, SKY_PEAK_SUMMIT_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0, MUS_SKY_BOSS_BATTLE,
};

/* Sky Peak's ten climbs (EoS 111..120), all on Red's Unown Relic: the climb
 * scripts name the one in SKY_PEAK_CLIMB_FLAG (src/data/ground/sky/
 * sky_peak_events.h). Music: EoS's mappa songs. */
#define PEAK_CLIMB(n, ts, song) { sPeakClimb##n##Floors, sPeakClimb##n##FloorCount, \
    SKY_BEACH_CAVE_TILESET, FIXED_ROOM_NONE, 0, MUS_SKY_SKY_PEAK_##song, 0, 0, ts }
static const struct SkyDungeon sPeakClimbs[] = {
    PEAK_CLIMB(1, 11, FOREST),
    PEAK_CLIMB(2, 105, FOREST),
    PEAK_CLIMB(3, 66, CAVE),
    PEAK_CLIMB(4, 142, PRAIRIE),
    PEAK_CLIMB(5, 142, PRAIRIE),
    PEAK_CLIMB(6, 106, COAST),
    PEAK_CLIMB(7, 143, SNOWFIELD),
    PEAK_CLIMB(8, 143, SNOWFIELD),
    PEAK_CLIMB(9, 94, FINAL_PASS),
    PEAK_CLIMB(10, 32, FINAL_PASS),
};

static s32 PeakClimb(void)
{
    s32 i;

    for (i = 0; i < (s32)ARRAY_COUNT(sPeakClimbs); i++) {
        if (GetScriptVarArrayValue(NULL, SKY_PEAK_CLIMB_FLAG, i))
            return i;
    }
    return 0;
}

/* The climbs' names (EoS's), in place of the Red slot's; NULL elsewhere. */
/* The ice arc (EoS's S02): Blizzard Island (EoS 46, tileset 88, music 53),
 * Crevice Cave and Lower Crevice Cave (47 / 48, tileset 82; EoS picks their
 * music at random, Quicksand Pit's here), and the pit where Froslass waits
 * (49, fixed floor 12). */
static const struct SkyDungeon sBlizzardIsland = {
    sBlizzardIslandFloors, sBlizzardIslandFloorCount, SKY_TILESET_RED, FIXED_ROOM_NONE, 0,
    MUS_SKY_BLIZZARD_ISLAND, 0, 0, SKY_EOS_DOJO_ICE_GROUND_TILESET,
};
static const struct SkyDungeon sCreviceCave = {
    sCreviceCaveFloors, sCreviceCaveFloorCount, SKY_TILESET_RED, FIXED_ROOM_NONE, 0,
    MUS_SKY_QUICKSAND_PIT, 0, 0, 82,
};
static const struct SkyDungeon sLowerCrevice = {
    sLowerCreviceFloors, sLowerCreviceFloorCount, SKY_TILESET_RED, FIXED_ROOM_NONE, 0,
    MUS_SKY_QUICKSAND_PIT, 0, 0, 82,
};
static const struct SkyDungeon sCrevicePit = {
    sCrevicePitFloors, sCrevicePitFloorCount, SKY_TILESET_RED, FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE, 0, 0, 82,
};

/* The Miracle Sea arc (EoS's S03): the Surrounded Sea (50, tileset 51), the
 * Miracle Sea (51) and Deep Miracle Sea (52, tileset 52), and the seabed where
 * Gyarados waits (53, fixed floor 13). */
static const struct SkyDungeon sSurroundedSea = {
    sSurroundedSeaFloors, sSurroundedSeaFloorCount, SKY_TILESET_RED, FIXED_ROOM_NONE, 0,
    MUS_SKY_BRINE_CAVE, 0, 0, 51,
};
static const struct SkyDungeon sMiracleSea = {
    sMiracleSeaFloors, sMiracleSeaFloorCount, SKY_TILESET_RED, FIXED_ROOM_NONE, 0,
    MUS_SKY_BRINE_CAVE, 0, 0, 52,
};
static const struct SkyDungeon sDeepMiracleSea = {
    sDeepMiracleSeaFloors, sDeepMiracleSeaFloorCount, SKY_TILESET_RED, FIXED_ROOM_NONE, 0,
    MUS_SKY_BRINE_CAVE, 0, 0, 52,
};
static const struct SkyDungeon sMiracleSeabed = {
    sMiracleSeabedFloors, sMiracleSeabedFloorCount, SKY_TILESET_RED, FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE, 0, 0, 52,
};

/* The Aegis Cave arc's (documentation/Features/SkyAegisCave.md). EoS tilesets
 * 126 (ice), 49 (rock, the pit), 127 (steel) and 181 (Regigigas's hall); game
 * logic uses Mt. Bristle's Red tileset (rock, no water). The chambers are EoS's
 * fixed floors 14..17 in Red's Skarmory room. */
#define AEGIS(name, ts, room) \
    { name##Floors, name##FloorCount, SKY_MT_BRISTLE_TILESET, room, 0, \
      MUS_SKY_AEGIS_CAVE, 0, 0, ts }
static const struct SkyDungeon sAegis[] = {
    [SKY_AEGIS_ICE] = AEGIS(sAegisIce, 126, FIXED_ROOM_NONE),
    [SKY_AEGIS_REGICE] = AEGIS(sRegiceRoom, 126, FIXED_ROOM_MT_STEEL_SKARMORY),
    [SKY_AEGIS_ROCK] = AEGIS(sAegisRock, 49, FIXED_ROOM_NONE),
    [SKY_AEGIS_REGIROCK] = AEGIS(sRegirockRoom, 49, FIXED_ROOM_MT_STEEL_SKARMORY),
    [SKY_AEGIS_STEEL] = AEGIS(sAegisSteel, 127, FIXED_ROOM_NONE),
    [SKY_AEGIS_REGISTEEL] = AEGIS(sRegisteelRoom, 127, FIXED_ROOM_MT_STEEL_SKARMORY),
    [SKY_AEGIS_PIT] = AEGIS(sAegisPit, 49, FIXED_ROOM_NONE),
    [SKY_AEGIS_REGIGIGAS] = AEGIS(sRegigigasRoom, 181, FIXED_ROOM_MT_STEEL_SKARMORY),
};
#undef AEGIS

static s32 AegisSelect(void)
{
    s32 i;

    for (i = 0; i < (s32)ARRAY_COUNT(sAegis); i++) {
        if (GetScriptVarArrayValue(NULL, SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + i))
            return i;
    }
    return SKY_AEGIS_ICE;
}

/* EoS's puzzle (scripts s04p0401 / 0801 / 1201): each stone marker takes the
 * Unown Stones that spell its cave's name, from the Treasure Bag. */
#define AEGIS_MAX_STONES 5

bool8 SkyAegis_SubmitStones(s32 door)
{
    static const u16 sStones[3][AEGIS_MAX_STONES] = {
        { ITEM_I_STONE, ITEM_C_STONE, ITEM_E_STONE },                              /* ICE */
        { ITEM_R_STONE, ITEM_O_STONE, ITEM_C_STONE, ITEM_K_STONE },                /* ROCK */
        { ITEM_S_STONE, ITEM_T_STONE, ITEM_E_STONE, ITEM_E_STONE, ITEM_L_STONE },  /* STEEL */
    };
    s32 i, j, need;

    if ((u32)door >= ARRAY_COUNT(sStones))
        return FALSE;
    for (i = 0; i < AEGIS_MAX_STONES && sStones[door][i] != ITEM_NOTHING; i++) {
        need = 0;
        for (j = 0; j < AEGIS_MAX_STONES; j++) {
            if (sStones[door][j] == sStones[door][i])
                need++;
        }
        if (GetItemCountInInventory(sStones[door][i]) < need)
            return FALSE;
    }
    for (i = 0; i < AEGIS_MAX_STONES && sStones[door][i] != ITEM_NOTHING; i++) {
        s32 slot = FindItemInInventory(sStones[door][i]);

        if (slot >= 0)
            ShiftItemsDownFrom(slot);
    }
    FillInventoryGaps();
    SetScriptVarArrayValue(NULL, SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_DOOR_ICE + door, 1);
    return TRUE;
}

void SkyAegis_Select(s32 dungeon)
{
    s32 i;

    for (i = 0; i <= SKY_AEGIS_REGIGIGAS; i++)
        SetScriptVarArrayValue(NULL, SKY_AEGIS_FLAG, SKY_AEGIS_FLAG_SELECT + i, i == dungeon);
}

static const struct { u16 species; u8 level; } sAegisRegis[] = {
    { MONSTER_REGICE, 46 },     /* the chambers' bosses (EoS's spawn stats) */
    { MONSTER_REGIROCK, 46 },
    { MONSTER_REGISTEEL, 46 },
    { MONSTER_REGIGIGAS, 49 },
};

bool8 SkyAegis_Have(s32 who)
{
    s32 i;

    for (i = 0; i < NUM_MONSTERS; i++) {
        Pokemon *mon = &gRecruitedPokemonRef->pokemon[i];

        if (PokemonExists(mon) && mon->speciesNum == sAegisRegis[who].species)
            return TRUE;
    }
    return FALSE;
}

void SkyAegis_Recruit(s32 who)
{
    DungeonLocation location = { .id = SKY_AEGIS_DUNGEON, .floor = 1 };
    Pokemon mon;
    s32 level;

    CreateLevel1Pokemon(&mon, sAegisRegis[who].species, NULL, ITEM_NOTHING, &location, NULL);
    for (level = 2; level <= sAegisRegis[who].level; level++) {
        LevelData data;

        GetLvlUpEntry(&data, mon.speciesNum, level);
        mon.level = level;
        mon.currExp = data.expRequired;
        mon.pokeHP += data.gainHP;
        mon.offense.att[0] += data.gainAtt[0];
        mon.offense.att[1] += data.gainAtt[1];
        mon.offense.def[0] += data.gainDef[0];
        mon.offense.def[1] += data.gainDef[1];
    }
    TryAddPokemonToRecruited(&mon);
}

static bool8 SeabedOpen(void)
{
    return !ScriptVarScenarioBefore(SCENARIO_MAIN, 29, 49);
}

static bool8 DeepMiracle(void)
{
    return GetScriptVarArrayValue(NULL, SKY_SCENARIO_MAIN_BIT_FLAG, SKY_SEA_FLAG_DEEP) != 0;
}

bool8 SkyStory_IsIceArcDungeon(u8 dungeonId)
{
    return dungeonId == SKY_BLIZZARD_ISLAND_DUNGEON || dungeonId == SKY_CREVICE_CAVE_DUNGEON
        || dungeonId == SKY_LOWER_CREVICE_DUNGEON || dungeonId == SKY_CREVICE_PIT_DUNGEON
        || dungeonId == SKY_SURROUNDED_SEA_DUNGEON || dungeonId == SKY_MIRACLE_SEA_DUNGEON
        || dungeonId == SKY_AEGIS_DUNGEON;
}

const u8 *SkyStory_GetDungeonName(u8 dungeonId)
{
    static const u8 *const sNames[] = {
        _("1st Station Pass"),
        _("2nd Station Pass"),
        _("3rd Station Pass"),
        _("4th Station Pass"),
        _("5th Station Pass"),
        _("6th Station Pass"),
        _("7th Station Pass"),
        _("8th Station Pass"),
        _("9th Station Pass"),
        _("Sky Peak Summit Pass"),
    };

    if (dungeonId == SKY_PEAK_CLIMB_DUNGEON)
        return sNames[PeakClimb()];
    if (dungeonId == SKY_BLIZZARD_ISLAND_DUNGEON)
        return _("Blizzard Island");
    if (dungeonId == SKY_CREVICE_CAVE_DUNGEON)
        return _("Crevice Cave");
    if (dungeonId == SKY_LOWER_CREVICE_DUNGEON)
        return _("Lower Crevice Cave");
    if (dungeonId == SKY_CREVICE_PIT_DUNGEON)
        return _("Crevice Cave Pit");
    if (dungeonId == SKY_SURROUNDED_SEA_DUNGEON)
        return SeabedOpen() ? _("Miracle Seabed") : _("Surrounded Sea");
    if (dungeonId == SKY_MIRACLE_SEA_DUNGEON)
        return DeepMiracle() ? _("Deep Miracle Sea") : _("Miracle Sea");
    if (dungeonId == SKY_AEGIS_DUNGEON) {
        static const u8 *const sAegisNames[] = {
            [SKY_AEGIS_ICE] = _("Ice Aegis Cave"),
            [SKY_AEGIS_REGICE] = _("Regice Chamber"),
            [SKY_AEGIS_ROCK] = _("Rock Aegis Cave"),
            [SKY_AEGIS_REGIROCK] = _("Regirock Chamber"),
            [SKY_AEGIS_STEEL] = _("Steel Aegis Cave"),
            [SKY_AEGIS_REGISTEEL] = _("Registeel Chamber"),
            [SKY_AEGIS_PIT] = _("Aegis Cave Pit"),
            [SKY_AEGIS_REGIGIGAS] = _("Regigigas Chamber"),
        };

        return sAegisNames[AegisSelect()];
    }
    return NULL;
}

/* Chapter 19 (documentation/Features/SkyChapter19.md): the Hidden Land
 * (EoS 38, tileset 42, mappa music 28) on Red's Far-Off Sea, the Temporal
 * Tower (EoS 39, tileset 43, mappa music 29) on Red's Joyous Tower. */
static const struct SkyDungeon sHiddenLand = {
    sHiddenLandFloors, sHiddenLandFloorCount, SKY_HIDDEN_LAND_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_HIDDEN_LAND,
};

static const struct SkyDungeon sTemporalTower = {
    sTemporalTowerFloors, sTemporalTowerFloorCount, SKY_TEMPORAL_TOWER_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_TEMPORAL_TOWER,
};

/* EoS 40 (the Old Ruins floor at the summit: Dusknoir and six Sableye,
 * dungeon_bg8) on Red's Western Cave. */
static const struct SkyDungeon sTemporalSummit = {
    sTemporalSummitFloors, sTemporalSummitFloorCount, SKY_TEMPORAL_SUMMIT_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_TEMPORAL_TOWER,
};

/* Chapter 20 (documentation/Features/SkyChapter20.md): the Temporal Tower
 * (EoS 41, tileset 45) on Red's Buried Relic, the Temporal Spire (EoS 42,
 * tileset 46) on Red's Northern Range, and EoS 43's summit floor (Dialga,
 * dungeon_bg9) on Red's Marvelous Sea. */
static const struct SkyDungeon sTemporalMain = {
    sTemporalMainFloors, sTemporalMainFloorCount, SKY_TEMPORAL_MAIN_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_TEMPORAL_TOWER,
};

static const struct SkyDungeon sTemporalSpire = {
    sTemporalSpireFloors, sTemporalSpireFloorCount, SKY_TEMPORAL_SPIRE_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_TEMPORAL_SPIRE,
};

static const struct SkyDungeon sTemporalPinnacle = {
    sTemporalPinnacleFloors, sTemporalPinnacleFloorCount, SKY_TEMPORAL_PINNACLE_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_TEMPORAL_PINNACLE,
};

/* The graduation exam (documentation/Features/SkyGraduation.md): Mystifying
 * Forest (EoS 44, tileset 48) on Red's Desert Region and Luminous Spring (45:
 * fixed floor 11, the guild as "the Grand Master of All Things Bad" and its
 * minions; dungeon_bg10) on Red's Fantasy Strait. */
static const struct SkyDungeon sMystifyingForest = {
    sMystifyingForestFloors, sMystifyingForestFloorCount, SKY_MYSTIFYING_FOREST_TILESET, FIXED_ROOM_NONE, 0,
    MUS_SKY_MYSTIFYING_FOREST, /* EoS mappa music 32 on every floor */
};

static const struct SkyDungeon sLuminousSpring = {
    sLuminousSpringFloors, sLuminousSpringFloorCount, SKY_LUMINOUS_SPRING_TILESET,
    FIXED_ROOM_MT_STEEL_SKARMORY, 0,
    MUS_SKY_BOSS_BATTLE,
};

/* Marowak Dojo's training mazes (DEC-150): EoS's ten mazes (dungeons 180-189,
 * mappa_s.bin floor list 0x35, 5 floors each: their species at levels 1, 10,
 * 20, 25 and 35, Oran Berries, Poké and Escape Orbs) under Red's 17 mazes,
 * each by its type. Red's 5-floor run (gRuntimeConfig.pmd2_training_grounds)
 * stays; EoS's dungeon.bin tileset and Marowak Dojo song are drawn.
 * mappa floor list 0x35 continues with the Explorer Maze (offset 50, one
 * floor, fixed room 110) and the Final Maze (offset 51, 48 floors). */
#define SKY_MAZE(name, eosTileset) \
    { name##Floors, name##FloorCount, SKY_TILESET_RED, FIXED_ROOM_NONE, 0, MUS_MAKUHITA_DOJO, 0, 0, eosTileset }
static const struct SkyDungeon sDojoMazes[] = {
    SKY_MAZE(sNormalFlyMaze, SKY_EOS_DOJO_NORMAL_FLY_TILESET),
    SKY_MAZE(sDarkFireMaze, SKY_EOS_DOJO_DARK_FIRE_TILESET),
    SKY_MAZE(sRockWaterMaze, SKY_EOS_DOJO_ROCK_WATER_TILESET),
    SKY_MAZE(sGrassMaze, SKY_EOS_DOJO_GRASS_TILESET),
    SKY_MAZE(sElecSteelMaze, SKY_EOS_DOJO_ELEC_STEEL_TILESET),
    SKY_MAZE(sIceGroundMaze, SKY_EOS_DOJO_ICE_GROUND_TILESET),
    SKY_MAZE(sFightPsychMaze, SKY_EOS_DOJO_FIGHT_PSYCH_TILESET),
    SKY_MAZE(sPoisonBugMaze, SKY_EOS_DOJO_POISON_BUG_TILESET),
    SKY_MAZE(sDragonMaze, SKY_EOS_DOJO_DRAGON_TILESET),
    SKY_MAZE(sGhostMaze, SKY_EOS_DOJO_GHOST_TILESET),
};

/* EoS's Explorer Maze (one fixed floor with the received team's room) and
 * Final Maze (48 floors, water and lava). */
static const struct SkyDungeon sExplorerMaze = {
    sExplorerMazeFloors, sExplorerMazeFloorCount, SKY_BEACH_CAVE_TILESET,
    FIXED_ROOM_RESCUE_TEAM_MAZE_BOSS, 0, MUS_MAKUHITA_DOJO, 0, 0,
    SKY_EOS_DOJO_EXPLORER_TILESET,
};
static const struct SkyDungeon sFinalMaze = {
    sFinalMazeFloors, sFinalMazeFloorCount, SKY_STEAM_CAVE_TILESET,
    FIXED_ROOM_NONE, 0, MUS_MAKUHITA_DOJO, 0, 0,
    SKY_EOS_DOJO_FINAL_TILESET,
};

/* Red's maze (DUNGEON_NORMAL_MAZE_2 .. DUNGEON_STEEL_MAZE) -> EoS's maze of its type. */
static const u8 sDojoMazeOfRedMaze[DUNGEON_STEEL_MAZE - DUNGEON_NORMAL_MAZE_2 + 1] = {
    0, /* Normal -> Normal/Fly */
    1, /* Fire -> Dark/Fire */
    2, /* Water -> Rock/Water */
    3, /* Grass */
    4, /* Electric -> Elec/Steel */
    5, /* Ice -> Ice/Ground */
    6, /* Fighting -> Fight/Psych */
    5, /* Ground -> Ice/Ground */
    0, /* Flying -> Normal/Fly */
    6, /* Psychic -> Fight/Psych */
    7, /* Poison -> Poison/Bug */
    7, /* Bug -> Poison/Bug */
    2, /* Rock -> Rock/Water */
    9, /* Ghost */
    8, /* Dragon */
    1, /* Dark -> Dark/Fire */
    4, /* Steel -> Elec/Steel */
};

bool8 SkyStory_IsBeachCave(u8 dungeonId)
{
    return dungeonId == DUNGEON_TINY_WOODS;
}

bool8 SkyStory_IsDrenchedBluff(u8 dungeonId)
{
    return dungeonId == DUNGEON_THUNDERWAVE_CAVE;
}

bool8 SkyStory_IsMtBristle(u8 dungeonId)
{
    return dungeonId == DUNGEON_MT_STEEL;
}

/* The run entered through SCRIPT_DUNGEON_3 (ground_main sets DUNGEON_ENTER
 * to the script dungeon before the dungeon starts) is the peak. */
bool8 SkyStory_IsWaterfallCave(u8 dungeonId)
{
    return dungeonId == DUNGEON_SINISTER_WOODS;
}

bool8 SkyStory_IsAppleWoods(u8 dungeonId)
{
    return dungeonId == DUNGEON_SILENT_CHASM;
}

bool8 SkyStory_IsChapter7Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_MT_THUNDER || dungeonId == DUNGEON_MT_THUNDER_PEAK
        || dungeonId == DUNGEON_GREAT_CANYON || dungeonId == DUNGEON_LAPIS_CAVE;
}

bool8 SkyStory_IsChapter8Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_MT_BLAZE || dungeonId == DUNGEON_MT_BLAZE_PEAK;
}

bool8 SkyStory_IsChapter9Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_FROSTY_FOREST || dungeonId == DUNGEON_FROSTY_GROTTO
        || dungeonId == DUNGEON_MAGMA_CAVERN_PIT;
}

bool8 SkyStory_IsSteamCavePeak(u8 dungeonId)
{
    return dungeonId == DUNGEON_MAGMA_CAVERN_PIT;
}

bool8 SkyStory_IsChapter10bDungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_MT_FREEZE || dungeonId == DUNGEON_MT_FREEZE_PEAK
        || dungeonId == DUNGEON_SKY_TOWER;
}

bool8 SkyStory_IsAmpClearing(u8 dungeonId)
{
    return dungeonId == DUNGEON_SKY_TOWER;
}

bool8 SkyStory_IsChapter11Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_MAGMA_CAVERN || dungeonId == DUNGEON_SKY_TOWER_SUMMIT
        || dungeonId == DUNGEON_UPROAR_FOREST || dungeonId == DUNGEON_HOWLING_FOREST;
}

bool8 SkyStory_IsUndergroundLake(u8 dungeonId)
{
    return dungeonId == DUNGEON_HOWLING_FOREST;
}

bool8 SkyStory_IsChapter12Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_STORMY_SEA || dungeonId == DUNGEON_SILVER_TRENCH
        || dungeonId == DUNGEON_PITFALL_VALLEY;
}

bool8 SkyStory_IsChapter14Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_FIERY_FIELD || dungeonId == DUNGEON_NORTHWIND_FIELD
        || dungeonId == DUNGEON_SOLAR_CAVE || dungeonId == DUNGEON_LIGHTNING_FIELD
        || dungeonId == DUNGEON_DARKNIGHT_RELIC;
}

bool8 SkyStory_IsPeakFight(u8 dungeonId)
{
    return dungeonId == DUNGEON_WATERFALL_POND || dungeonId == DUNGEON_ODDITY_CAVE;
}

bool8 SkyStory_IsBrinePit(u8 dungeonId)
{
    return dungeonId == DUNGEON_MURKY_CAVE;
}

bool8 SkyStory_IsChapter18Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_GRAND_SEA || dungeonId == DUNGEON_REMAINS_ISLAND
        || dungeonId == DUNGEON_MURKY_CAVE;
}

bool8 SkyStory_IsSpiritombRoom(u8 dungeonId)
{
    return dungeonId == DUNGEON_DARKNIGHT_RELIC;
}

bool8 SkyStory_IsChapter15Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_SOUTHERN_CAVERN || dungeonId == DUNGEON_WYVERN_HILL;
}

bool8 SkyStory_IsChapter16Dungeon(u8 dungeonId)
{
    return dungeonId == DUNGEON_METEOR_CAVE;   /* Brine Cave */
}

bool8 SkyStory_IsCrystalLake(u8 dungeonId)
{
    return dungeonId == DUNGEON_PITFALL_VALLEY;
}

/* EoS's own direction (its dungeon restrictions): Drenched Bluff, Craggy
 * Coast, Side Path and Rock Path go down like Beach Cave and Waterfall Cave;
 * Mt. Bristle, Apple Woods, Mt. Horn, Foggy Forest and Forest Path go up. */
bool8 SkyStory_GoesUp(u8 dungeonId)
{
    return SkyStory_IsMtBristle(dungeonId) || SkyStory_IsAppleWoods(dungeonId)
        || dungeonId == DUNGEON_GREAT_CANYON || SkyStory_IsChapter8Dungeon(dungeonId)
        || SkyStory_IsChapter9Dungeon(dungeonId) || dungeonId == DUNGEON_MT_FREEZE
        || dungeonId == DUNGEON_MT_FREEZE_PEAK
        || dungeonId == DUNGEON_MAGMA_CAVERN   /* Northern Desert; the Quicksand dungeons go down */
        || dungeonId == DUNGEON_NORTHWIND_FIELD   /* Dark Hill; chapter 14's others go down */
        || dungeonId == SKY_BLIZZARD_ISLAND_DUNGEON   /* the island goes up, the crevices down */
        || SkyStory_IsChapter15Dungeon(dungeonId);   /* both forests: 1F, 2F, ... */
}

s32 SkyStory_SpriteUnits(s32 species, s32 bodySize)
{
    s32 units = bodySize;

    if (species == MONSTER_DUSKNOIR)
        units = 3;   /* up to 36 tiles: his tail below his body */
    else if (species == MONSTER_MESPRIT || species == MONSTER_AZELF)
        units = 2;   /* up to 20 tiles */
    else if (species == MONSTER_SABLEYE)
        units = 2;   /* up to 32 tiles: Fury Swipes in the stockade (m17a0302) */
    return units > bodySize ? units : bodySize;
}

bool8 SkyStory_IsMtBristlePeakRun(void)
{
    return (s16)GetScriptVarValue(NULL, DUNGEON_ENTER) == SCRIPT_DUNGEON_3;
}

static const struct SkyDungeon *EosDungeon(u8 dungeonId)
{
    if (SkyStory_IsDrenchedBluff(dungeonId))
        return &sDrenchedBluff;
    if (SkyStory_IsMtBristle(dungeonId))
        return SkyStory_IsMtBristlePeakRun() ? &sMtBristlePeak : &sMtBristle;
    if (SkyStory_IsWaterfallCave(dungeonId))
        return &sWaterfallCave;
    if (SkyStory_IsAppleWoods(dungeonId))
        return &sAppleWoods;
    if (dungeonId == DUNGEON_MT_THUNDER)
        return &sCraggyCoast;
    if (dungeonId == DUNGEON_MT_THUNDER_PEAK)
        return &sSidePath;
    if (dungeonId == DUNGEON_GREAT_CANYON)
        return &sMtHorn;
    if (dungeonId == DUNGEON_LAPIS_CAVE)
        return &sRockPath;
    if (dungeonId == DUNGEON_MT_BLAZE)
        return &sFoggyForest;
    if (dungeonId == DUNGEON_MT_BLAZE_PEAK)
        return &sForestPath;
    if (dungeonId == DUNGEON_FROSTY_FOREST)
        return &sSteamCave;
    if (dungeonId == DUNGEON_FROSTY_GROTTO)
        return &sUpperSteamCave;
    if (dungeonId == DUNGEON_MAGMA_CAVERN_PIT)
        return &sSteamCavePeak;
    if (dungeonId == DUNGEON_MT_FREEZE)
        return &sAmpPlains;
    if (dungeonId == DUNGEON_MT_FREEZE_PEAK)
        return &sFarAmpPlains;
    if (dungeonId == DUNGEON_SKY_TOWER)
        return &sAmpClearing;
    if (dungeonId == DUNGEON_MAGMA_CAVERN)
        return &sNorthernDesert;
    if (dungeonId == DUNGEON_SKY_TOWER_SUMMIT)
        return &sQuicksandCave;
    if (dungeonId == DUNGEON_UPROAR_FOREST)
        return &sQuicksandPit;
    if (dungeonId == DUNGEON_HOWLING_FOREST)
        return &sUndergroundLake;
    if (dungeonId == DUNGEON_STORMY_SEA)
        return &sCrystalCave;
    if (dungeonId == DUNGEON_SILVER_TRENCH)
        return &sCrystalCrossing;
    if (dungeonId == DUNGEON_PITFALL_VALLEY)
        return &sCrystalLake;
    if (dungeonId == DUNGEON_FIERY_FIELD)
        return &sChasmCave;
    if (dungeonId == DUNGEON_NORTHWIND_FIELD)
        return &sDarkHill;
    if (dungeonId == DUNGEON_SOLAR_CAVE)
        return &sSealedRuin;
    if (dungeonId == DUNGEON_LIGHTNING_FIELD)
        return &sSealedRuinPit;
    if (dungeonId == DUNGEON_DARKNIGHT_RELIC)
        return &sSpiritombRoom;
    if (dungeonId == DUNGEON_GRAND_SEA)
        return &sBrineCave2;
    if (dungeonId == DUNGEON_REMAINS_ISLAND)
        return &sLowerBrine;
    if (dungeonId == DUNGEON_MURKY_CAVE)
        return &sBrinePit;
    if (dungeonId == SKY_PEAK_CLIMB_DUNGEON)
        return &sPeakClimbs[PeakClimb()];
    if (dungeonId == DUNGEON_WATERFALL_POND)
        return &sPeakStation;
    if (dungeonId == SKY_BLIZZARD_ISLAND_DUNGEON)
        return &sBlizzardIsland;
    if (dungeonId == SKY_CREVICE_CAVE_DUNGEON)
        return &sCreviceCave;
    if (dungeonId == SKY_LOWER_CREVICE_DUNGEON)
        return &sLowerCrevice;
    if (dungeonId == SKY_CREVICE_PIT_DUNGEON)
        return &sCrevicePit;
    if (dungeonId == SKY_SURROUNDED_SEA_DUNGEON)
        return SeabedOpen() ? &sMiracleSeabed : &sSurroundedSea;
    if (dungeonId == SKY_MIRACLE_SEA_DUNGEON)
        return DeepMiracle() ? &sDeepMiracleSea : &sMiracleSea;
    if (dungeonId == SKY_AEGIS_DUNGEON)
        return &sAegis[AegisSelect()];
    if (dungeonId == DUNGEON_ODDITY_CAVE)
        return &sPeakSummit;
    if (dungeonId == DUNGEON_FAR_OFF_SEA)
        return &sHiddenLand;
    if (dungeonId == DUNGEON_JOYOUS_TOWER)
        return &sTemporalTower;
    if (dungeonId == DUNGEON_WESTERN_CAVE)
        return &sTemporalSummit;
    if (dungeonId == DUNGEON_BURIED_RELIC)
        return &sTemporalMain;
    if (dungeonId == DUNGEON_NORTHERN_RANGE)
        return &sTemporalSpire;
    if (dungeonId == DUNGEON_MARVELOUS_SEA)
        return &sTemporalPinnacle;
    if (dungeonId == DUNGEON_DESERT_REGION)
        return &sMystifyingForest;
    if (dungeonId == DUNGEON_FANTASY_STRAIT)
        return &sLuminousSpring;
    if (dungeonId == DUNGEON_METEOR_CAVE)
        return &sBrineCave;
    if (dungeonId == DUNGEON_SOUTHERN_CAVERN)
        return &sDuskForest;
    if (dungeonId == DUNGEON_WYVERN_HILL)
        return &sDeepDuskForest;
    if (dungeonId == DUNGEON_RESCUE_TEAM_2)   /* EoS Explorer Maze */
        return &sExplorerMaze;
    if (dungeonId == DUNGEON_RESCUE_TEAM_MAZE)   /* EoS Final Maze */
        return &sFinalMaze;
    if (dungeonId >= DUNGEON_NORMAL_MAZE_2 && dungeonId <= DUNGEON_STEEL_MAZE
        && gRuntimeConfig.pmd2_training_grounds)   /* EoS's 5 floors; Red's 3 + boss otherwise */
        return &sDojoMazes[sDojoMazeOfRedMaze[dungeonId - DUNGEON_NORMAL_MAZE_2]];
    return NULL;
}

/* The ice arc's and the Miracle Sea arc's boss rooms (Froslass, Gyarados):
 * the words before them are the ground scenes'. */
bool8 SkyStory_IsArcPit(u8 dungeonId)
{
    const struct SkyDungeon *d = EosDungeon(dungeonId);

    return d == &sCrevicePit || d == &sMiracleSeabed
        || (dungeonId == SKY_AEGIS_DUNGEON && d->fixedRoom != FIXED_ROOM_NONE);
}

u8 SkyStory_GetDungeonEosTileset(u8 dungeonId)
{
    const struct SkyDungeon *d = EosDungeon(dungeonId);

    return d != NULL ? d->eosTileset : 0;
}

s32 SkyStory_GetEosFloorCount(u8 dungeonId)
{
    const struct SkyDungeon *d = EosDungeon(dungeonId);

    /* GetDungeonFloorCount convention: playable floors + 1 (0: not an EoS dungeon). */
    return d != NULL ? d->floorCount + 1 : 0;
}

/* The EoS floor the dungeon is on, or NULL. */
static const struct SkyFloor *EosFloor(void)
{
    const struct SkyDungeon *d = EosDungeon(gDungeon->unk644.dungeonLocation.id);
    s32 floor = gDungeon->unk644.dungeonLocation.floor;

    if (d == NULL)
        return NULL;
    if (floor < 1)
        floor = 1;
    if (floor > d->floorCount)
        floor = d->floorCount;
    return &d->floors[floor - 1];
}

/* EoS's next guaranteed floor items (SkyStory_TakeGuaranteedItem). */
static EWRAM_DATA ItemId sSkyGuaranteedItems[2] = {0};

bool8 SkyStory_IsBeachCaveStoryRun(void)
{
    u32 main, sub;

    GetScriptVarScenario(SCENARIO_MAIN, &main, &sub);
    return main == 2;
}

/* The dungeons the guild's boards take jobs for, as far as the story has come
 * (EoS dungeon_mode(n) = DMODE_REQUEST / DMODE_OPEN_AND_REQUEST), of those the
 * crossroads can send the team back to: each from the scenario after which its
 * list shows it as a plain run (g5_cross_exploration). */
static const struct {
    u8 dungeon, main, sub;   /* jobs once SCENARIO_MAIN is past (main, sub) */
} sJobDungeons[] = {
    { DUNGEON_TINY_WOODS, 0, 0 },          /* Beach Cave */
    { DUNGEON_THUNDERWAVE_CAVE, 0, 0 },    /* Drenched Bluff */
    { DUNGEON_MT_STEEL, 4, 6 },            /* Mt. Bristle */
    { DUNGEON_SINISTER_WOODS, 6, 6 },      /* Waterfall Cave */
    { DUNGEON_SILENT_CHASM, 8, 2 },        /* Apple Woods */
    { DUNGEON_MT_FREEZE, 13, 9 },          /* Amp Plains */
    { DUNGEON_MAGMA_CAVERN, 14, 5 },       /* Northern Desert */
    { DUNGEON_SKY_TOWER_SUMMIT, 15, 3 },   /* Quicksand Cave */
    { DUNGEON_STORMY_SEA, 16, 1 },         /* Crystal Cave */
    /* the expedition's dungeons, once the team is back at the guild (EoS marks
     * them as they are cleared); the crossroads' "Farther places" */
    { DUNGEON_MT_THUNDER, 13, 0 },         /* Craggy Coast */
    { DUNGEON_GREAT_CANYON, 13, 0 },       /* Mt. Horn */
    { DUNGEON_MT_BLAZE, 13, 0 },           /* Foggy Forest */
    { DUNGEON_FROSTY_FOREST, 13, 0 },      /* Steam Cave */
    { DUNGEON_FROSTY_GROTTO, 13, 0 },      /* Upper Steam Cave */
    { DUNGEON_MT_FREEZE_PEAK, 13, 9 },     /* Far Amp Plains */
    { DUNGEON_UPROAR_FOREST, 15, 3 },      /* Quicksand Pit */
    { DUNGEON_SILVER_TRENCH, 16, 3 },      /* Crystal Crossing */
};

s32 SkyStory_JobDungeons(u8 *out)
{
    u32 main, sub;
    s32 i, n = 0;

    GetScriptVarScenario(SCENARIO_MAIN, &main, &sub);
    for (i = 0; i < (s32)ARRAY_COUNT(sJobDungeons); i++) {
        if (main > sJobDungeons[i].main || (main == sJobDungeons[i].main && sub > sJobDungeons[i].sub))
            out[n++] = sJobDungeons[i].dungeon;
    }
    return n;
}

static void LoadSpawns(const struct SkySpawn *spawns, s32 count)
{
    s32 i;
    s32 total = 0;

    for (i = 0; i < count && i < MONSTER_SPAWNS_ARR_COUNT - 1; i++) {
        SpawnPokemonData *dst = &gDungeon->fileMonsterSpawns[i];
        SetSpeciesLevelToExtract(dst, spawns[i].level, spawns[i].species);
        if (spawns[i].weight != 0) {
            total += spawns[i].weight;
            dst->randNum[0] = total;
            dst->randNum[1] = total;
        }
        else {
            dst->randNum[0] = 0;
            dst->randNum[1] = 0;
        }
    }
    for (; i < MONSTER_SPAWNS_ARR_COUNT; i++)
        SetSpeciesToExtract(&gDungeon->fileMonsterSpawns[i], 0);
}

/* An EoS floor: the floor layout, traps and wild Pokémon. EoS's floor
 * properties are Red's FloorProperties byte for byte; the tileset is the
 * sky one, Red's music byte stays (SkyStory_GetDungeonBgm picks the song)
 * and the money cap is rescaled (EoS: byte x 5 Poké, Red: byte x 40). A
 * fixed floor plays in the Red fixed room it replaces (SkyStory_PatchFixedMap)
 * with only its bosses, as Beach Cave Pit. */
static void ApplyEosFloor(const struct SkyDungeon *d, const struct SkyFloor *fl)
{
    FloorProperties *fp = &gDungeon->floorProperties;
    u8 *dst = (u8 *)fp;
    u8 music = fp->bgMusic;
    u8 tileset = fp->tileset;
    s32 i;

    for (i = 0; i < (s32)sizeof(FloorProperties); i++)
        dst[i] = fl->props[i];
    if (d->tileset != SKY_TILESET_RED)
        fp->tileset = d->tileset;
    else
        fp->tileset = tileset;
    if (d->deepTileset != 0 && fl - d->floors + 1 >= d->deepFrom)
        fp->tileset = d->deepTileset;
    fp->bgMusic = music;
    fp->fixedRoomNumber = FIXED_ROOM_NONE;
    fp->moneyUpperBound = (fl->props[0x17] * 5 + 39) / 40; /* 0x17: moneyUpperBound */
    for (i = 0; i < NUM_TRAPS; i++)
        gDungeon->trapSpawnChances[i] = fl->traps[i];
    if (fl->room != NULL && d->fixedRoom != FIXED_ROOM_NONE) {
        fp->fixedRoomNumber = d->fixedRoom;
        fp->enemyDensity = 0;
        fp->kecleonShopChance = 0;
        fp->monsterHouseChance = 0;
        LoadSpawns(fl->bossSpawns, fl->bossSpawnCount);
    }
    else {
        LoadSpawns(fl->spawns, fl->spawnCount);
    }
}

/* A guest of the story: with the team for one dungeon, not recruited, not
 * saved, gone when it ends (Red's client slot, 0x55AA). NULL stats: the
 * partner's level and stats. Nothing happens without a free team slot. */
struct SkyGuest {
    s16 species;
    u8 level;
    s16 hp;
    u8 atk, spAtk, def, spDef;
    u16 moves[MAX_MON_MOVES];
};

static void AddGuest(const Pokemon *partner, u8 dungeonId, const struct SkyGuest *g)
{
    Pokemon guest;
    s32 i, slot = -1, bodySize = GetBodySize(g->species);

    for (i = 0; i < MAX_TEAM_MEMBERS; i++) {
        DungeonMon *mon = &gRecruitedPokemonRef->dungeonTeam[i];

        if (DungeonMonExists(mon))
            bodySize += GetBodySize(mon->speciesNum);
        else if (slot < 0)
            slot = i;
    }
    if (slot < 0 || bodySize > 6)
        return;

    guest = *partner;
    guest.speciesNum = g->species;
    guest.isTeamLeader = FALSE;
    guest.dungeonLocation.id = dungeonId;   /* not "partner" or "client" */
    guest.dungeonLocation.floor = 0;
    if (g->level != 0) {
        guest.level = g->level;
        guest.pokeHP = g->hp;
        guest.offense.att[0] = g->atk;
        guest.offense.att[1] = g->spAtk;
        guest.offense.def[0] = g->def;
        guest.offense.def[1] = g->spDef;
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
        InitPokemonMove(&guest.moves[i], g->moves[i]);
    BoundedCopyStringtoBuffer(guest.name, GetMonSpecies(g->species), POKEMON_NAME_LENGTH);

    PokemonToDungeonMon(&gRecruitedPokemonRef->dungeonTeam[slot], &guest, UNK_RECRUITED_POKEMON_ID_55AA);
    gRecruitedPokemonRef->dungeonTeam[slot].flags = POKEMON_FLAG_EXISTS | POKEMON_FLAG_ON_TEAM;
    gRecruitedPokemonRef->dungeonTeam[slot].unkC = slot;
    ZeroOutItem(&gRecruitedPokemonRef->dungeonTeam[slot].itemSlot);
}

/* EoS chapter 19: Grovyle goes with the team through the Hidden Land, the
 * Hidden Highland and into the summit fight. Sky Peak: Team Frontier fights
 * beside the team (EoS fixed floors 28 / 29's allies, with their EoS stats;
 * as many as the team has room for). Called once, as a new run sets up the
 * team. */
void SkyStory_AddGuestMember(u8 dungeonId)
{
    static const struct SkyGuest sGrovyle = {
        MONSTER_GROVYLE, 0, 0, 0, 0, 0, 0, {MOVE_LEAF_BLADE, MOVE_QUICK_ATTACK, MOVE_FURY_CUTTER, MOVE_DETECT},
    };
    static const struct SkyGuest sFrontier[] = {
        { MONSTER_MAWILE, 30, 200, 120, 120, 120, 120, {MOVE_BITE, MOVE_CRUNCH, MOVE_VICEGRIP, MOVE_FAKE_TEARS} },
        { MONSTER_MACHOKE, 55, 200, 65, 60, 50, 50, {MOVE_KARATE_CHOP, MOVE_CROSS_CHOP, MOVE_SEISMIC_TOSS, MOVE_REVENGE} },
        { MONSTER_BRELOOM, 55, 200, 65, 60, 50, 50, {MOVE_MACH_PUNCH, MOVE_SKY_UPPERCUT, MOVE_MEGA_DRAIN, MOVE_STUN_SPORE} },
    };
    Pokemon *partner = GetPartnerMon();
    s32 i;

    if (partner == NULL)
        return;
    if (dungeonId == DUNGEON_FAR_OFF_SEA || dungeonId == DUNGEON_JOYOUS_TOWER
        || dungeonId == DUNGEON_WESTERN_CAVE) {
        AddGuest(partner, dungeonId, &sGrovyle);
    }
    else if (SkyStory_IsPeakFight(dungeonId)) {
        for (i = 0; i < ARRAY_COUNT(sFrontier); i++)
            AddGuest(partner, dungeonId, &sFrontier[i]);
    }
}

void SkyStory_ApplyFloorItemOverrides(void)
{
    const struct SkyFloor *fl = EosFloor();
    const struct SkyItemWeight *it;
    ItemSpawns *dst;
    s32 i;

    if (fl == NULL)
        return;
    dst = &gDungeon->itemSpawns[ITEM_SPAWN_NORMAL];
    for (i = 0; i < NUM_ITEM_CATEGORIES; i++)
        dst->categoryValues[i] = fl->categories[i];
    for (i = 0; i < NUMBER_OF_SPAWN_ITEM_IDS; i++)
        dst->itemValues[i] = 0;
    for (it = fl->items; it->value != 0; it++) {
        if (it->item < NUMBER_OF_SPAWN_ITEM_IDS)
            dst->itemValues[it->item] = it->value;
    }
    sSkyGuaranteedItems[0] = fl->guaranteed[0];
    sSkyGuaranteedItems[1] = fl->guaranteed[1];
}

/* The floor list's ids past the spawn tables (the lookalikes): their
 * cumulative weights follow the rest of their category's, so they answer a
 * roll no other item of the category took. */
ItemId SkyStory_GetExtraFloorItem(s32 category, s32 rand)
{
    const struct SkyFloor *fl = EosFloor();
    const struct SkyItemWeight *it;

    if (fl == NULL)
        return ITEM_NOTHING;
    for (it = fl->items; it->value != 0; it++) {
        if (it->item >= NUMBER_OF_SPAWN_ITEM_IDS && GetItemCategory(it->item) == category && it->value >= rand)
            return it->item;
    }
    return ITEM_NOTHING;
}

ItemId SkyStory_TakeGuaranteedItem(ItemId itemId)
{
    s32 i;

    if (EosDungeon(gDungeon->unk644.dungeonLocation.id) == NULL)
        return itemId;
    for (i = 0; i < 2; i++) {
        if (sSkyGuaranteedItems[i] != ITEM_NOTHING) {
            itemId = sSkyGuaranteedItems[i];
            sSkyGuaranteedItems[i] = ITEM_NOTHING;
            break;
        }
    }
    return itemId;
}

void SkyStory_ApplyFloorOverrides(void)
{
    const struct SkyDungeon *d = EosDungeon(gDungeon->unk644.dungeonLocation.id);
    u8 floor;

    if (d != NULL) {
        ApplyEosFloor(d, EosFloor());
        return;
    }
    if (!SkyStory_IsBeachCave(gDungeon->unk644.dungeonLocation.id))
        return;

    floor = gDungeon->unk644.dungeonLocation.floor;
    gDungeon->floorProperties.tileset = SKY_BEACH_CAVE_TILESET;

    if (floor >= BEACH_CAVE_PIT_FLOOR && SkyStory_IsBeachCaveStoryRun()) {
        /* Beach Cave Pit */
        gDungeon->floorProperties.fixedRoomNumber = FIXED_ROOM_SINISTER_WOODS_TEAM_MEANIES;
        gDungeon->floorProperties.tileset = SKY_BEACH_CAVE_PIT_TILESET;
        gDungeon->floorProperties.enemyDensity = 0;
        gDungeon->floorProperties.kecleonShopChance = 0;
        gDungeon->floorProperties.monsterHouseChance = 0;
        LoadSpawns(sBeachCavePitSpawns, ARRAY_COUNT(sBeachCavePitSpawns));
    }
    else {
        LoadSpawns(sBeachCaveSpawns, ARRAY_COUNT(sBeachCaveSpawns));
    }
}

s32 SkyStory_GetDungeonBgm(s32 defaultSong)
{
    const struct SkyDungeon *d = EosDungeon(gDungeon->unk644.dungeonLocation.id);

    if (d != NULL)
        return d->music != SKY_MUSIC_RED ? d->music : defaultSong;
    if (!SkyStory_IsBeachCave(gDungeon->unk644.dungeonLocation.id))
        return defaultSong;
    if (gDungeon->floorProperties.fixedRoomNumber == FIXED_ROOM_SINISTER_WOODS_TEAM_MEANIES)
        return MUS_SKY_IN_THE_DEPTHS_OF_THE_PIT;
    return MUS_SKY_BEACH_CAVE;
}

s32 SkyStory_GetBeachCaveFloorCount(void)
{
    /* GetDungeonFloorCount convention: playable floors + 1. */
    return (SkyStory_IsBeachCaveStoryRun() ? BEACH_CAVE_PIT_FLOOR : BEACH_CAVE_FLOORS) + 1;
}

/* Tiny Woods only has floor data for 3 floors: floors 4+ read floor 3's.
 * Thunderwave Cave has 5: Drenched Bluff B6F reads B5F's. Mt. Steel has 9,
 * the last Skarmory's room: Mt. Bristle 9F reads 8F's, the peak run reads
 * floor 9 (then all are replaced by EoS's floor, SkyStory_ApplyFloorOverrides). */
u8 SkyStory_RemapDataFloor(u8 dungeonId, u8 floor)
{
    if (dungeonId == DUNGEON_RESCUE_TEAM_2 || dungeonId == DUNGEON_RESCUE_TEAM_MAZE)
        return (floor - 1) % 3 + 1;   /* Red's 3-floor maze data under EoS's floors */
    if (SkyStory_IsBeachCave(dungeonId) && floor > 3)
        return 3;
    if (SkyStory_IsDrenchedBluff(dungeonId) && floor > 5)
        return 5;
    if (SkyStory_IsMtBristle(dungeonId)) {
        const struct SkyDungeon *d = EosDungeon(dungeonId);
        if (d->dataFloor != 0)
            return d->dataFloor;
        if (floor > 8)
            return 8;
    }
    return floor;
}

/*
 * Beach Cave Pit: the EoS fixed floor (BALANCE/fixed.bin #1, 14x15) in Red's
 * fixedmap encoding (header w, h, flags; then nibble RLE, 0x0E = literal).
 * 60 room floor, 2 wall, 4 player spawn, 18 Zubat (Gengar slot), 19 Koffing
 * (Ekans slot), 22 leader, 23 partner, 24-27 other team members (as in the
 * Team Meanies room; a room without tile 4 fails generation).
 * tools/make_sky_dungeon_floors.py EOS.nds 2 sBeachCavePit --boss-codes 18,19
 * writes the same bytes.
 *   ##.....#######
 *   ##.K.Z.#######
 *   #.......######
 *   #..P.L..######
 *   ##.....#######   (then the room narrows to 5 wide down to row 10)
 */
static const u8 sBeachCavePitRoom[] = {
    0x0e, 0x0f, 0x00, 0x21, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x3c,
    0x0e, 0x3c, 0x28, 0x0e, 0x3c, 0x0e, 0x13, 0x0e, 0x3c, 0x0e, 0x12, 0x0e,
    0x3c, 0x27, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x3c,
    0x0e, 0x3c, 0x0e, 0x3c, 0x26, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x17, 0x0e,
    0x3c, 0x0e, 0x16, 0x0e, 0x3c, 0x0e, 0x3c, 0x27, 0x0e, 0x3c, 0x0e, 0x3c,
    0x0e, 0x18, 0x0e, 0x3c, 0x0e, 0x3c, 0x27, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e,
    0x3c, 0x0e, 0x19, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x3c, 0x27, 0x0e, 0x3c,
    0x0e, 0x3c, 0x40, 0x0e, 0x3c, 0x0e, 0x3c, 0x28, 0x0e, 0x3c, 0x0e, 0x3c,
    0x0e, 0x1a, 0x0e, 0x3c, 0x0e, 0x3c, 0x28, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e,
    0x1b, 0x0e, 0x3c, 0x0e, 0x3c, 0x28, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x3c,
    0x0e, 0x3c, 0x0e, 0x3c, 0x28, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e, 0x3c, 0x0e,
    0x3c, 0x0e, 0x3c, 0x2f, 0x2f, 0x2f, 0x2e,
};

#define FIXEDMAP_ENTRIES 141
static EWRAM_DATA const void *sFixedMapTable[FIXEDMAP_ENTRIES] = {0};

/* Called after the dungeon opens "fixedmap": in Beach Cave, the Team Meanies
 * room number points at the EoS Beach Cave Pit layout instead; in an EoS
 * dungeon with a fixed floor, the Red room it replaces points at EoS's. */
void SkyStory_PatchFixedMap(OpenedFile *file)
{
    s32 i;
    const void *const *src;
    const struct SkyDungeon *d;
    const struct SkyFloor *fl;

    if (file == NULL)
        return;
    d = EosDungeon(gDungeon->unk644.dungeonLocation.id);
    fl = EosFloor();
    if (!SkyStory_IsBeachCave(gDungeon->unk644.dungeonLocation.id)
        && (d == NULL || d->fixedRoom == FIXED_ROOM_NONE || fl->room == NULL))
        return;
    src = file->data;
    for (i = 0; i < FIXEDMAP_ENTRIES; i++)
        sFixedMapTable[i] = src[i];
    if (d != NULL)
        sFixedMapTable[d->fixedRoom] = fl->room;
    else
        sFixedMapTable[FIXED_ROOM_SINISTER_WOODS_TEAM_MEANIES] = sBeachCavePitRoom;
    file->data = sFixedMapTable;
}

/* The EoS fixed floor the dungeon is on, or NULL. */
static const struct SkyFloor *EosFixedFloor(void)
{
    const struct SkyDungeon *d = EosDungeon(gDungeon->unk644.dungeonLocation.id);
    const struct SkyFloor *fl;

    if (d == NULL || d->fixedRoom == FIXED_ROOM_NONE)
        return NULL;
    fl = EosFloor();
    if (fl->room == NULL || gDungeon->floorProperties.fixedRoomNumber != d->fixedRoom)
        return NULL;
    return fl;
}

s16 SkyStory_RemapFixedRoomSpecies(s16 species, u32 code)
{
    const struct SkyFloor *fl = EosFixedFloor();

    if (fl != NULL) {
        s32 i;
        /* the Red room's entity codes are the slots EoS's bosses play */
        for (i = 0; i < fl->bossCount; i++) {
            if (fl->bosses[i].code == code)
                return fl->bosses[i].species;
        }
        return species;
    }
    if (!SkyStory_IsBeachCave(gDungeon->unk644.dungeonLocation.id))
        return species;
    if (gDungeon->floorProperties.fixedRoomNumber != FIXED_ROOM_SINISTER_WOODS_TEAM_MEANIES)
        return species;

    switch (species) {
        case MONSTER_GENGAR:
            return MONSTER_ZUBAT;
        case MONSTER_EKANS:
            return MONSTER_KOFFING;
        case MONSTER_MEDICHAM:
            return MONSTER_NONE; /* only two thieves */
    }
    return species;
}

EWRAM_INIT u8 gSkyBossExp = FALSE; /* EoS: defeated bosses grant no EXP */

/* EoS gives fixed-floor bosses their own stats (overlay 10's monster spawn
 * stats table; entries 1 and 2 for Beach Cave Pit's Zubat and Koffing, the
 * generated boss tables for the EoS dungeons): level, HP, Attack / Sp. Atk,
 * Defense / Sp. Def. */
void SkyStory_ApplyFixedRoomBossStats(Entity *entity)
{
    const struct SkyFloor *fl;
    EntityInfo *info;
    s32 i;

    if (entity == NULL)
        return;
    info = GetEntInfo(entity);
    fl = EosFixedFloor();
    if (fl != NULL) {
        for (i = 0; i < fl->bossCount; i++) {
            const struct SkyBoss *b = &fl->bosses[i];
            if (b->species != info->id)
                continue;
            info->level = b->level;
            info->HP = info->maxHPStat = b->hp;
            info->bossFlag = TRUE; /* a boss: no EXP (gSkyBossExp), as in EoS */
            info->atk[0] = b->atk;
            info->atk[1] = b->spAtk;
            info->def[0] = b->def;
            info->def[1] = b->spDef;
            return;
        }
        return;
    }
    if (!SkyStory_IsBeachCave(gDungeon->unk644.dungeonLocation.id))
        return;
    if (gDungeon->floorProperties.fixedRoomNumber != FIXED_ROOM_SINISTER_WOODS_TEAM_MEANIES)
        return;
    {
        s32 hp, atk, def;
        switch (info->id) {
            case MONSTER_ZUBAT:   info->level = 3; hp = 15; atk = 15; def = 11; break;
            case MONSTER_KOFFING: info->level = 6; hp = 27; atk = 20; def = 8;  break;
            default: return;
        }
        info->HP = info->maxHPStat = hp;
        info->bossFlag = TRUE; /* a boss: no EXP (gSkyBossExp), as in EoS */
        info->atk[0] = info->atk[1] = atk;
        info->def[0] = info->def[1] = def;
    }
}

#endif /* SKY_STORY */

#ifdef SKY_STORY
/* Demo end (chapter 1): SKY_SAVE_GAME writes the adventure like Red's
 * between-mode save (src/main_loops.c QuickSave_Async); returns TRUE when it
 * was written. SKY_DEMO_TO_TITLE resets to the boot / title screens. */
bool8 SkyStory_SaveGame(void)
{
    s32 status;
    s32 unused = 0;
    DungeonLocation dl = { .id = DUNGEON_OUT_ON_RESCUE, .floor = 0 };

    /* A save only shows up as "Continue" with an id (set by the quiz; the
     * DEBUG_BOOT_EVENT hook skips it). */
    if (sub_8011C34() == -1)
        sub_8011C40(Rand32Bit());
    SetDungeonLocationInfo(&dl);
    /* sub_80140DC stops the sound driver (m4aSoundVSyncOff) for the flash
     * write and only starts a fade of the sound effects, which then never
     * runs: the "Save" menu sound's PSG square (SE 302 on channel 1, no
     * envelope) went on sounding at 1.5 kHz until the save was written, about
     * 4 seconds. Stopping the effects first turns the PSG channels off. */
    StopSound(STOP_SOUND_EFFECT);
    sub_80140DC();
    /* As Red's save (PrepareSavePakWrite / FinishWriteSavePak): the map's
     * collision buffer is let go for the write and rebuilt after it. The save's
     * image takes 24 KB of the heap; on a big map (Foggy Forest's end, the
     * demo's end) only 16 KB were free while the collision held 35 KB. */
    sub_80993D8();
    status = WriteSavetoPak(&unused, 1);
    if (status == SAVE_COMPLETED)
        status = sub_80121E0(0xF1206);
    sub_80993E4();
    sub_8014114();
    return status == SAVE_COMPLETED;
}

void SkyStory_DemoToTitle(void)
{
    REG_IME = 0;
    DmaStop(0);
    DmaStop(1);
    DmaStop(2);
    DmaStop(3);
    SoftReset(RESET_ALL);
}
#endif
